// Group selection: moving, rotating and undo

namespace GOTHIC_ENGINE {

    struct GroupMoveEntry {
        zCVob* vob;
        zCVob* parent;
        zVEC3 position;
        zMAT4 transform;
        bool selected, collDyn, collStat;
        int childCount;
        std::vector<zVEC3> moverKeys;
        std::vector<zCQuat> moverRotations;
    };
    struct GroupMoveOperation {
        zCWorld* world = nullptr;
        std::vector<GroupMoveEntry> entries;
        zVEC3 delta = zVEC3(0, 0, 0);
        zVEC3 pivot = zVEC3(0, 0, 0);
        SpacerSelection::Rotation rotation;
        bool rotationMode = false;
        bool HasChanges() const { return delta.Length_Sqr() > 0 || !rotation.IsIdentity(); }
    };
    static GroupMoveOperation activeGroupMove;
    static std::vector<GroupMoveOperation> groupMoveUndo;
    static bool groupKeyboardMoving = false;

    static int CountGroupChildren(zCVob* vob) {
        int count = 0;
        if (vob->globalVobTreeNode)
            for (auto node = vob->globalVobTreeNode->GetFirstChild(); node; node = node->GetNextChild())
                if (node->GetData()) ++count;
        return count;
    }

    static bool ValidateGroupMove(const GroupMoveOperation& operation) {
        if (!ogame || !ogame->GetWorld() || operation.world != ogame->GetWorld()) return false;
        zCArray<zCVob*> list;
        operation.world->SearchVobListByBaseClass(zCVob::classDef, list, 0);
        std::unordered_set<zCVob*> live;
        for (int i = 0; i < list.GetNumInList(); ++i) live.insert(list[i]);
        for (const auto& entry : operation.entries) {
            if (!live.count(entry.vob) || entry.vob->GetParentVob() != entry.parent
                || CountGroupChildren(entry.vob) != entry.childCount) return false;
            auto mover = entry.vob->CastTo<zCMover>();
            if (mover && mover->keyframeList.GetNumInList() != (int)entry.moverKeys.size()) return false;
        }
        return !operation.entries.empty();
    }

    static bool CaptureGroupMove(GroupMoveOperation& operation) {
        if (!ogame || !ogame->GetWorld() || !Selector.GetCount()) return false;
        operation = GroupMoveOperation();
        operation.world = ogame->GetWorld();
        std::unordered_set<zCVob*> selected, visited;
        for (uint i = 0; i < theApp.SelectedVobs.GetNum(); ++i)
            selected.insert(theApp.SelectedVobs[i]);
        // Traverse selected roots in hierarchy order, including ALL their descendants.
        for (auto root : selected) {
            bool ancestorSelected = false;
            for (auto parent = root->GetParentVob(); parent; parent = parent->GetParentVob())
                if (selected.count(parent)) { ancestorSelected = true; break; }
            if (ancestorSelected) continue;
            std::vector<zCVob*> pending(1, root);
            while (!pending.empty()) {
                auto vob = pending.back();
                pending.pop_back();
                if (!visited.insert(vob).second) continue;
                GroupMoveEntry entry;
                entry.vob = vob;
                entry.parent = vob->GetParentVob();
                entry.position = vob->GetPositionWorld();
                entry.transform = vob->trafoObjToWorld;
                entry.selected = selected.count(vob) != 0;
                entry.collDyn = vob->collDetectionDynamic;
                entry.collStat = vob->collDetectionStatic;
                entry.childCount = CountGroupChildren(vob);
                if (auto mover = vob->CastTo<zCMover>())
                    for (int i = 0; i < mover->keyframeList.GetNumInList(); ++i) {
                        entry.moverKeys.push_back(mover->keyframeList[i].pos);
                        entry.moverRotations.push_back(mover->keyframeList[i].quat);
                    }
                operation.entries.push_back(entry);
                if (vob->globalVobTreeNode)
                    for (auto node = vob->globalVobTreeNode->GetFirstChild(); node; node = node->GetNextChild())
                        if (node->GetData()) pending.push_back(node->GetData());
            }
        }
        double x = 0, y = 0, z = 0;
        int selectedCount = 0;
        for (const auto& entry : operation.entries) if (entry.selected) {
            x += entry.position[VX]; y += entry.position[VY]; z += entry.position[VZ];
            ++selectedCount;
        }
        if (selectedCount)
            operation.pivot = zVEC3((float)(x/selectedCount), (float)(y/selectedCount), (float)(z/selectedCount));
        return !operation.entries.empty();
    }

    struct GroupCollisionScope {
        const std::vector<GroupMoveEntry>& entries;
        explicit GroupCollisionScope(const std::vector<GroupMoveEntry>& value) : entries(value) {
            for (const auto& entry : entries) {
                entry.vob->SetCollDetDyn(FALSE);
                entry.vob->SetCollDetStat(FALSE);
            }
        }
        ~GroupCollisionScope() {
            for (const auto& entry : entries) {
                entry.vob->SetCollDetDyn(entry.collDyn);
                entry.vob->SetCollDetStat(entry.collStat);
            }
        }
    };

    static void RotateGroupBasis(zMAT4& matrix, const SpacerSelection::Rotation& rotation) {
        matrix.SetRightVector(rotation.Apply(matrix.GetRightVector()));
        matrix.SetUpVector(rotation.Apply(matrix.GetUpVector()));
        matrix.SetAtVector(rotation.Apply(matrix.GetAtVector()));
    }

    static void ApplyGroupMove(const GroupMoveOperation& operation, const zVEC3& delta,
        const SpacerSelection::Rotation& rotation = SpacerSelection::Rotation()) {
        GroupCollisionScope collisions(operation.entries);
        SpacerSelection::ApplyTransform(operation.entries, delta, rotation, operation.pivot,
            [&](const GroupMoveEntry& entry, const zVEC3& target) {
                zMAT4 transform = entry.transform;
                if (entry.selected && !rotation.IsIdentity()) RotateGroupBasis(transform, rotation);
                transform.SetTranslation(target);
                entry.vob->SetTrafoObjToWorld(transform);
                if (auto mover = entry.vob->CastTo<zCMover>())
                    for (int i = 0; i < (int)entry.moverKeys.size(); ++i) {
                        auto& key = mover->keyframeList[i];
                        key.pos = entry.moverKeys[i];
                        key.quat = entry.moverRotations[i];
                        if (entry.selected) {
                            key.pos = operation.pivot + rotation.Apply(key.pos - operation.pivot) + delta;
                            if (!rotation.IsIdentity()) {
                                zMAT4 keyMatrix;
                                key.quat.QuatToMatrix4(keyMatrix);
                                RotateGroupBasis(keyMatrix, rotation);
                                key.quat.Matrix4ToQuat(keyMatrix);
                            }
                        }
                    }
            });
        // Update dependent data after every world transform has reached its final position.
        std::unordered_set<zCCSCamera*> cameras;
        for (const auto& entry : operation.entries) {
            if (auto wp = entry.vob->CastTo<zCVobWaypoint>()) {
                if (operation.world->GetWayNet()) {
                    auto point = operation.world->GetWayNet()->SearchWaypoint(wp);
                    if (point) point->UpdatePositionWorld();
                }
            }
            if (auto key = entry.vob->CastTo<zCCamTrj_KeyFrame>())
                if (key->cscam) cameras.insert(key->cscam);
            UpdatePfxBbox(entry.vob);
        }
        for (auto camera : cameras) camera->Refresh();
        theApp.SetChangesWereMade(true);
    }

    int MultiSelect::Translate(float x, float y, float z, bool continuous) {
        return Transform(x, y, z, false, continuous);
    }

    int MultiSelect::Rotate(float x, float y, float z, bool continuous) {
        return Transform(x, y, z, true, continuous);
    }

    int MultiSelect::Transform(float x, float y, float z, bool rotationMode, bool continuous) {
        if (rotationMode ? !SpacerSelection::ValidAngles(x,y,z) : !SpacerSelection::ValidOffset(x,y,z)) return -3;
        if (!ogame || !ogame->GetWorld() || theApp.isExit || theApp.g_bIsPlayingGame
            || theApp.camMan.cameraRun || theApp.GetPickMode() != SWM_MULTISELECT) return -1;
        if (x == 0 && y == 0 && z == 0) return 0;
        if (!continuous || (!activeGroupMove.entries.empty() && activeGroupMove.rotationMode != rotationMode))
            EndTranslation();
        if (activeGroupMove.entries.empty()) {
            if (!CaptureGroupMove(activeGroupMove)) return 0;
            activeGroupMove.rotationMode = rotationMode;
            if (theApp.options.GetIntVal("checkBoxBlockComplexVob"))
                for (const auto& entry : activeGroupMove.entries)
                    if (entry.selected && entry.childCount) {
                        activeGroupMove = GroupMoveOperation();
                        return -2;
                    }
        }
        if (!ValidateGroupMove(activeGroupMove)) {
            activeGroupMove = GroupMoveOperation();
            groupMoveUndo.clear();
            return -1;
        }
        zVEC3 next = activeGroupMove.delta;
        auto rotation = activeGroupMove.rotation;
        if (rotationMode) rotation = SpacerSelection::Rotation::Degrees(x,y,z) * rotation;
        else next += zVEC3(x,y,z);
        if (!SpacerSelection::ValidOffset(next[VX], next[VY], next[VZ])) return -3;
        for (const auto& entry : activeGroupMove.entries) {
            auto target = entry.selected
                ? activeGroupMove.pivot + rotation.Apply(entry.position-activeGroupMove.pivot) + next : entry.position;
            if (!std::isfinite(target[VX]) || !std::isfinite(target[VY]) || !std::isfinite(target[VZ]))
                return -3;
        }
        ApplyGroupMove(activeGroupMove, next, rotation);
        activeGroupMove.delta = next;
        activeGroupMove.rotation = rotation;
        int count = (int)theApp.SelectedVobs.GetNum();
        if (!continuous) EndTranslation();
        return count;
    }

    void MultiSelect::EndTranslation() {
        if (!activeGroupMove.entries.empty()) {
            if (activeGroupMove.HasChanges() && ValidateGroupMove(activeGroupMove)) {
                if (groupMoveUndo.size() == 32) groupMoveUndo.erase(groupMoveUndo.begin());
                groupMoveUndo.push_back(std::move(activeGroupMove));
            }
            activeGroupMove = GroupMoveOperation();
        }
        groupKeyboardMoving = false;
    }

    bool MultiSelect::CanUndoTranslation() {
        return !groupMoveUndo.empty() || activeGroupMove.HasChanges();
    }

    int MultiSelect::UndoTranslation() {
        if (!ogame || !ogame->GetWorld() || theApp.isExit || theApp.g_bIsPlayingGame
            || theApp.camMan.cameraRun || theApp.GetPickMode() != SWM_MULTISELECT) return -1;
        EndTranslation();
        if (groupMoveUndo.empty()) return 0;
        if (!ValidateGroupMove(groupMoveUndo.back())) {
            groupMoveUndo.clear();
            return -1;
        }
        ApplyGroupMove(groupMoveUndo.back(), zVEC3(0, 0, 0));
        groupMoveUndo.pop_back();
        return 1;
    }

    void MultiSelect::InvalidateUndo() {
        EndTranslation();
        groupMoveUndo.clear();
    }

    void MultiSelect::ForgetVob(zCVob* vob) {
        // Invalidate before the object can be destroyed or its address reused.
        activeGroupMove = GroupMoveOperation();
        groupMoveUndo.clear();
        groupKeyboardMoving = false;
        theApp.SelectedVobs ^= vob;
    }
}
