// Group selection: the group itself

namespace GOTHIC_ENGINE {

	MultiSelect::MultiSelect() {
		BoundsView = Null;
		Locked = False;
		TraceRayEnabled = False;
        AwaitingViewportInput = false;
        IgnoreActivationClick = false;
	}



	void MultiSelect::DrawBounds() {
		if (!BoundsView) {
			BoundsView = new zCView();
			BoundsView->InsertBack("Select");
			BoundsView->SetAlphaBlendFunc(zRND_ALPHA_FUNC_ADD);
			BoundsView->SetTransparency(50);
		}

		zVEC2 v1 = PickBegin;
		zVEC2 v2 = picking.GetMousePosVirt();

		Bounds[VA] = zVEC2(min(v1[VX], v2[VX]), min(v1[VY], v2[VY]));
		Bounds[VB] = zVEC2(max(v1[VX], v2[VX]), max(v1[VY], v2[VY]));
		zVEC2 size = Bounds[VB] - Bounds[VA];

		BoundsView->SetPos(Bounds[VA][VX], Bounds[VA][VY]);
		BoundsView->SetSize(size[VX], size[VY]);
	}



	void MultiSelect::CancelPick() {
		if (Locked && BoundsView)
			screen->RemoveItem(BoundsView);
		Locked = False;
	}

    bool MultiSelect::ViewportInputReady() {
        if (!theApp.GameFocused() || theApp.camMan.cameraRun || InputBlocked()) {
            AwaitingViewportInput = true;
            return false;
        }
        bool left = zMouseKeyPressed(Left);
        if (AwaitingViewportInput) {
            AwaitingViewportInput = false;
            IgnoreActivationClick = left;
        }
        if (IgnoreActivationClick) {
            // Consume the whole focus-acquisition gesture, including mouse-up.
            // It must not become a zero-area rectangle that clears the group.
            if (!left) IgnoreActivationClick = false;
            return false;
        }
        return true;
    }

    void MultiSelect::DoPick() {
        if (!ViewportInputReady()) {
            CancelPick();
            DrawDx11();
            return;
        }

		if (keys.KeyPressed("VOB_DISABLE_SELECT", true))
		{
			ClearSelection();
			return;

		}

		if (keys.KeyPressed("VOB_DELETE", true))
		{
			RemoveSelected();
			return;

		}

		if (!Locked && zMouseKeyPressed(Left) && !zinput->GetMouseButtonPressedRight()) {
			PickBegin = picking.GetMousePosVirt();
			Locked = True;
			DrawBounds();
			screen->InsertItem(BoundsView);

		}
		else if (Locked && !zMouseKeyPressed(Left)) {
			TraceRayEnabled = zKeyPressed(KEY_LSHIFT);
			PickEnd = picking.GetMousePosVirt();
            DrawBounds(); // Include the final mouse position, even after a fast drag.

			Locked = False;
			screen->RemoveItem(BoundsView);

            // A click without a rectangle must not discard a group, even if the
            // engine reports the activation mouse state a frame after focus.
            if (Bounds[VB][VX] > Bounds[VA][VX] && Bounds[VB][VY] > Bounds[VA][VY])
                PickBounds();
				
		}

		if (Locked)
			DrawBounds();


		DrawDx11();
	}

	void MultiSelect::PickSingle(zCVob* vob) {
		if (zKeyPressed(KEY_LSHIFT))
			return AddToSelection(vob);

		if (zKeyPressed(KEY_LALT))
			return RemoveFromSelection(vob);

		ClearSelection();
		AddToSelection(vob);
	}

    bool MultiSelect::MatchesFilter(zCVob* vob) {
        if (!vob || !ogame || !ogame->GetWorld()) return false;
        bool editable = vob->GetHomeWorld() == ogame->GetWorld()
            && vob->globalVobTreeNode && !vob->dontWriteIntoArchive
            && vob != ogame->GetCameraVob() && !IsSpacerVob(vob)
            && !vob->CastTo<zCVobLevelCompo>();
        bool moverAncestor = false;
        for (auto parent = vob->GetParentVob(); parent; parent = parent->GetParentVob())
            if (parent->CastTo<zCMover>()) { moverAncestor = true; break; }
        SpacerSelection::Kind kind = { editable, vob->CastTo<oCItem>() != nullptr,
            vob->CastTo<zCMover>() != nullptr, moverAncestor,
            vob->CastTo<zCVobWaypoint>() != nullptr, vob->CastTo<zCVobSpot>() != nullptr };
        kind.mob = vob->CastTo<oCMOB>() != nullptr;
        kind.dynamicCollision = vob->GetCollDetDyn() != 0;
        kind.interactiveMob = vob->CastTo<oCMobInter>() != nullptr;
        kind.light = vob->CastTo<zCVobLight>() != nullptr;
        kind.sound = vob->CastTo<zCVobSound>() != nullptr;
        auto visual = vob->GetVisual();
        kind.pfx = visual && visual->CastTo<zCParticleFX>();
        kind.decal = visual && visual->CastTo<zCDecal>();
        kind.invisible = !visual || !vob->GetShowVisual();
        kind.trigger = vob->CastTo<zCTrigger>() != nullptr;
        kind.zone = vob->CastTo<zCZone>() != nullptr;
        kind.musicZone = vob->CastTo<oCZoneMusic>() != nullptr;
        // Exact-type check against the class registry (same idiom as ErrorReport_Vobs.cpp):
        // filter 22 matches the zCVob base class only; filter 23 adds the whole oCMOB subtree.
        kind.exactZCVob = vob->_GetClassDef() == zCVob::classDef;
        kind.zcvobOrMob = kind.exactZCVob || kind.mob;
        return SpacerSelection::Matches(theApp.options.GetIntVal("multiSelectionFilter"), kind);
    }

    void MultiSelect::SetFilter(int filter) {
        if (filter < 0 || filter >= SpacerSelection::FilterCount) return;
        EndTranslation();
        CancelPick();
        theApp.options.SetIntVal("multiSelectionFilter", filter);
        GetCount(); // Also prune existing selection against the new filter.
    }

    void MultiSelect::SetTransformMode(int mode) {
        if (mode < 0 || mode > 1) return;
        EndTranslation();
        CancelPick();
        theApp.options.SetIntVal("multiSelectionTransformMode", mode);
    }

    int MultiSelect::GetCount() {
        if (!ogame || !ogame->GetWorld()) {
            theApp.SelectedVobs.Clear();
            return 0;
        }
        if (!theApp.SelectedVobs.GetNum()) return 0;
        zCArray<zCVob*> live;
        ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, live, 0);
        std::unordered_set<zCVob*> members;
        for (int i = 0; i < live.GetNumInList(); ++i) members.insert(live[i]);
        for (int i = (int)theApp.SelectedVobs.GetNum() - 1; i >= 0; --i) {
            auto vob = theApp.SelectedVobs[i];
            if (!members.count(vob)) theApp.SelectedVobs ^= vob;
            else if (!MatchesFilter(vob)) RemoveFromSelection(vob);
        }
        return (int)theApp.SelectedVobs.GetNum();
    }

    int MultiSelect::ChangeSelection(zCVob* vob, int action) {
        // List clicks are intentional editor input even while the viewport has no focus.
        if (!ogame || !ogame->GetWorld() || theApp.isExit || theApp.g_bIsPlayingGame
            || theApp.camMan.cameraRun || picking.GetPickMode() != SWM_MULTISELECT
            || action < 0 || action > 2) return -1;
        zCArray<zCVob*> live;
        ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, live, 0);
        // Validate addresses from the interface before dereferencing them.
        if (!vob || !live.IsInList(vob) || (action != 2 && !MatchesFilter(vob))) return -1;
        EndTranslation();
        CancelPick();
        GetCount();
        if (action == 0) ClearSelection();
        if (action == 2) RemoveFromSelection(vob);
        else AddToSelection(vob);
        // The list callback can run between render frames; do not depend on the
        // loop having observed the tool window's focus before the next click.
        AwaitingViewportInput = true;
        return GetCount();
    }

    void MultiSelect::PickBounds() {
        EndTranslation();
        bool add = zKeyPressed(KEY_LSHIFT);
        bool sub = zKeyPressed(KEY_LALT);
        bool through = theApp.options.GetIntVal("multiSelectionThroughWalls") != 0
            || zKeyPressed(KEY_LCONTROL);
        if (!add && !sub) ClearSelection();
        if (!ogame || !ogame->GetWorld() || !ogame->GetCameraVob()) return;

        zCWorld* world = ogame->GetWorld();
        zCVob* camera = ogame->GetCameraVob();
        zCArray<zCVob*> candidates;
        world->SearchVobListByBaseClass(zCVob::classDef, candidates, 0);
        zVEC3 cameraPosition = camera->GetPositionWorld();
        for (int i = 0; i < candidates.GetNumInList(); ++i) {
            auto vob = candidates[i];
            // Subtraction also works for objects outside the current filter.
            if (!sub && !MatchesFilter(vob)) continue;
            if (sub && !theApp.SelectedVobs.HasEqual(vob)) continue;
            zVEC3 position = vob->GetPositionWorld();
            zVEC3 direction = position - cameraPosition;
            if (direction.Dot(camera->GetAtVectorWorld()) <= 0) continue;
            int x, y;
            GetProjection(x, y, position);
            if (x < Bounds[VA][VX] || x >= Bounds[VB][VX]
                || y < Bounds[VA][VY] || y >= Bounds[VB][VY]) continue;
            if (!through && world->TraceRayNearestHit(cameraPosition, direction, (zCVob*)nullptr,
                zTRACERAY_STAT_POLY | zTRACERAY_VOB_IGNORE)) continue;
            if (sub) RemoveFromSelection(vob);
            else AddToSelection(vob);
        }
    }

	void MultiSelect::AddToSelection(zCVob* vob) {
		if (!MatchesFilter(vob))
			return;

		vob->SetDrawBBox3D(True);
		theApp.SelectedVobs |= vob;
	}

	void MultiSelect::RemoveFromSelection(zCVob* vob) {
		if (!vob)
			return;

		vob->SetDrawBBox3D(False);
		theApp.SelectedVobs ^= vob;
	}

    void MultiSelect::RemoveSelected() {
        EndTranslation();
        int count = GetCount();
        if (count == 0)
            return;

        // The managed UI confirms the mass removal; declining keeps the selection intact.
        // The count travels on the Interchange stack (the handler reads and pops it); the
        // answer comes back as the return value.
        static auto confirmRemoval = (intFuncPointer)GetProcAddress(theApp.module, "Export_ConfirmGroupDelete");
        if (confirmRemoval) {
            Stack_PushInt(count);
            int confirmed = confirmRemoval();
            if (!confirmed)
                return;
        }

        std::vector<zCVob*> selected;
        for (uint i = 0; i < theApp.SelectedVobs.GetNum(); ++i) {
            auto vob = theApp.SelectedVobs[i];
            vob->AddRef();
            selected.push_back(vob);
        }
        // Detailed OnRemoveVob logging stays on for groups under 10 vobs.
        vobRemover.groupVobRemoval = true;
        vobRemover.groupVobRemovalCount = count;
        theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

        // nested selection protection: a selected vob whose subtree was already
        // removed with an ancestor must not go through the removal path again
        // (double OnRemoveVob events, RemoveVobSubtree on a detached node).
        // Pointer values are compared only, no dereference.
        std::vector<uint> processed;

        for (auto vob : selected) {
            bool isProcessed = false;
            for (size_t p = 0; p < processed.size(); ++p) {
                if (processed[p] == (uint)vob) { isProcessed = true; break; }
            }
            if (isProcessed) {
                vob->Release();
                continue;
            }

            // mark the whole subtree as processed before removal (the AddRef
            // above keeps every selected vob alive, the tree is still intact)
            processed.push_back((uint)vob);
            if (vob->globalVobTreeNode) {
                std::vector<zCTree<zCVob>*> nodes;
                nodes.push_back(vob->globalVobTreeNode);
                for (size_t n = 0; n < nodes.size(); ++n) {
                    for (zCTree<zCVob>* c = nodes[n]->GetFirstChild(); c; c = c->GetNextChild()) {
                        if (c->GetData()) processed.push_back((uint)c->GetData());
                        nodes.push_back(c);
                    }
                }
            }

            if (ogame && vob->GetHomeWorld() == ogame->GetWorld())
                vobRemover.RemoveVob(vob);
            vob->Release();
        }
        theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
        vobRemover.groupVobRemoval = false;
        theApp.SelectedVobs.Clear();
    }

	void MultiSelect::ClearSelection() 
	{
		EndTranslation();
		CancelPick();

		for (uint i = 0; i < theApp.SelectedVobs.GetNum(); i++)
			theApp.SelectedVobs[i]->SetDrawBBox3D(False);

		theApp.SelectedVobs.Clear();
	}

	// fixme add later
	void MultiSelect::SaveSelected()
	{
		for (uint i = 0; i < theApp.SelectedVobs.GetNum(); i++)
		{
			
		}
	}

	int MultiSelect::ReparentSelected(zCVob* newParent)
	{
		if (picking.GetPickMode() != SWM_MULTISELECT || theApp.SelectedVobs.GetNum() == 0
			|| !ogame || !ogame->GetWorld())
			return 0;

		CancelPick();
		zCWorld* world = ogame->GetWorld();
		zCArray<zCVob*> worldVobs;
		world->SearchVobListByBaseClass(zCVob::classDef, worldVobs, 0);

		// Check membership before dereferencing pointers received from the interface.
		if (!newParent || !worldVobs.IsInList(newParent) || newParent == ogame->GetCameraVob()
			|| newParent->dontWriteIntoArchive || !newParent->globalVobTreeNode)
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));
			return 0;
		}

		zCArray<zCVob*> vobsToReparent;
		for (uint i = 0; i < theApp.SelectedVobs.GetNum(); i++)
		{
			zCVob* vob = theApp.SelectedVobs[i];
			if (!vob || !worldVobs.IsInList(vob))
			{
				print.PrintRed(GetLang("MULTISELECT_INVALID_SELECTION"));
				return 0;
			}

			if (vob == newParent || vob->GetParentVob() == newParent)
				continue;

			if (vob == ogame->GetCameraVob() || vob->dontWriteIntoArchive || !vob->globalVobTreeNode)
			{
				print.PrintRed(GetLang("CANT_APPLY_PARENT"));
				return 0;
			}

			// Validate the whole batch before changing the hierarchy.
			if (!CanChangeVobParent(vob, newParent))
				return 0;
			vobsToReparent.InsertEnd(vob);
		}

		if (vobsToReparent.GetNumInList() == 0)
			return 0;

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);
		for (int i = 0; i < vobsToReparent.GetNumInList(); i++)
			HandleParentChange(vobsToReparent[i], newParent, false);
		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

		// The single-object helper hides boxes while changing parent.
		for (uint i = 0; i < theApp.SelectedVobs.GetNum(); i++)
			theApp.SelectedVobs[i]->SetDrawBBox3D(True);

		print.PrintRed(GetLang("PARENT_CHANGE_OK"));
		return vobsToReparent.GetNumInList();
	}

	void MultiSelect::DrawDx11()
	{
		if (!dx11View.IsActive())
		{
			return;
		}


		//print.PrintRed("draw: " + Z (int)theApp.SelectedVobs.GetNum());

		for (uint i = 0; i < theApp.SelectedVobs.GetNum(); i++)
		{
			dx11View.RenderBbox(theApp.SelectedVobs[i]);
		}
	}

    void MultiSelect::Reset() {
        InvalidateUndo();
        ClearSelection();
        AwaitingViewportInput = false;
        IgnoreActivationClick = false;
    }

    void MultiSelect::ManageKeys() {
        if (!ViewportInputReady()) {
            EndTranslation();
            CancelPick();
            DrawDx11();
            return;
        }
        if (keys.KeyPressed("VOB_TRANSLATE", true)) {
            SetTransformMode(0);
            return;
        }
        if (keys.KeyPressed("VOB_ROTATE", true)) {
            SetTransformMode(1);
            return;
        }
        if (keys.KeyPressed("MULTI_UNDO", true)) {
            UndoTranslation();
            return;
        }
        if (keys.KeyPressed("MULTI_PARENT_CUT", true) && vobHierarchy.globalParent) {
            EndTranslation();
            vobHierarchy.vobToCopy = vobHierarchy.globalParent;
            vobHierarchy.isVobParentChange = true;
            return;
        }
        if (keys.KeyPressed("VOB_INSERT", true) && vobHierarchy.globalParent && vobHierarchy.isVobParentChange) {
            InvalidateUndo();
            ReparentSelected(vobHierarchy.globalParent);
            vobHierarchy.isVobParentChange = false;
            return;
        }
        DoPick();
        if (Locked || zinput->GetMouseButtonPressedRight()) {
            EndTranslation();
            return;
        }
        if (theApp.options.GetIntVal("multiSelectionTransformMode") == 1) {
            zVEC3 angles(0,0,0);
            if (keys.KeyPressed("VOB_ROT_FORWARD", false, true)) angles[VX] -= 1;
            if (keys.KeyPressed("VOB_ROT_BACK", false, true)) angles[VX] += 1;
            if (keys.KeyPressed("VOB_ROT_LEFT", false, true)) angles[VZ] += 1;
            if (keys.KeyPressed("VOB_ROT_RIGHT", false, true)) angles[VZ] -= 1;
            if (keys.KeyPressed("VOB_ROT_VERT_LEFT", false, true)) angles[VY] -= 1;
            if (keys.KeyPressed("VOB_ROT_VERT_RIGHT", false, true)) angles[VY] += 1;
            if (angles.Length_Sqr() > 0) {
                float speed = (float)theApp.options.GetIntVal("vobRotSpeed") / 1000.0f;
                if (keys.KeyPressed("VOB_SPEED_X10", false, true)) speed *= 3;
                if (keys.KeyPressed("VOB_SPEED_MINUS_10", false, true)) speed /= 10;
                angles = angles * (speed * ztimer->frameTimeFloat);
                int result = Rotate(angles[VX], angles[VY], angles[VZ], true);
                groupKeyboardMoving = result > 0;
                if (result == -2) print.PrintRed(GetLang("VOB_CHANGE_POS_BLOCKED"));
            } else if (groupKeyboardMoving) EndTranslation();
            return;
        }
        zVEC3 delta(0, 0, 0);
        auto camera = ogame->GetCameraVob();
        if (camera) {
            zVEC3 forward = camera->GetAtVectorWorld();
            forward[VY] = 0;
            if (forward.Length_Sqr() < 0.000001f) {
                zVEC3 right = camera->GetRightVectorWorld();
                right[VY] = 0;
                forward = zVEC3(0, 1, 0).Cross(right);
            }
            if (forward.Length_Sqr() > 0.000001f) forward.Normalize();
            zVEC3 left = forward.Cross(zVEC3(0, 1, 0));
            if (keys.KeyPressed("VOB_TRANS_FORWARD", false, true)) delta += forward;
            if (keys.KeyPressed("VOB_TRANS_BACKWARD", false, true)) delta -= forward;
            if (keys.KeyPressed("VOB_TRANS_LEFT", false, true)) delta += left;
            if (keys.KeyPressed("VOB_TRANS_RIGHT", false, true)) delta -= left;
            if (keys.KeyPressed("VOB_TRANS_UP", false, true)) delta[VY] += 1;
            if (keys.KeyPressed("VOB_TRANS_DOWN", false, true)) delta[VY] -= 1;
        }
        if (delta.Length_Sqr() > 0) {
            // Preserve group shape: one size-independent speed for every selected object.
            delta.Normalize();
            float speed = (float)theApp.options.GetIntVal("vobTransSpeed") / 100000.0f;
            if (keys.KeyPressed("VOB_SPEED_X10", false, true)) speed *= 10;
            if (keys.KeyPressed("VOB_SPEED_MINUS_10", false, true)) speed /= 10;
            int result = Translate(delta[VX] * speed * ztimer->frameTimeFloat,
                delta[VY] * speed * ztimer->frameTimeFloat,
                delta[VZ] * speed * ztimer->frameTimeFloat, true);
            groupKeyboardMoving = result > 0;
            if (result == -2) print.PrintRed(GetLang("VOB_CHANGE_POS_BLOCKED"));
        }
        else if (groupKeyboardMoving) EndTranslation();

    }
}
