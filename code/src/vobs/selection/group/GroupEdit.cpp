// See GroupEdit.h

namespace GOTHIC_ENGINE {

	GroupEdit groupEdit;

	// The tree of the interface is renewed once, not after every vob
	struct TreeUpdate
	{
		TreeUpdate() { theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE); }
		~TreeUpdate() { theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE); }
	};

	static bool CanBeCopied(zCVob* vob)
	{
		return !dynamic_cast<zCVobLevelCompo*>(vob) && !dynamic_cast<zCCSCamera*>(vob) && !dynamic_cast<zCCamTrj_KeyFrame*>(vob);
	}

	void GroupEdit::Remove()
	{
		static auto confirm = (intFuncPointer)GetProcAddress(theApp.module, "Export_ConfirmGroupDelete");

		Stack_PushInt((int)vobGroup.GetMembers().size());

		if (!confirm()) return;

		std::vector<KeptVob> roots;

		for (zCVob* vob : vobGroup.GetRoots()) roots.push_back(KeptVob(vob));

		history.MarkAsGroup();
		vobRemover.groupVobRemoval = true;
		vobRemover.groupVobRemovalCount = (int)roots.size();
		{
			TreeUpdate tree;

			theApp.SetSelectedVob(NULL, "GroupEdit");

			for (const KeptVob& vob : roots) vobRemover.RemoveVob(vob.Get(), false);
		}
		vobRemover.groupVobRemoval = false;
		(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
	}

	// The ways between the points are repeated between their copies
	void GroupEdit::CopyWays(const std::vector<zCVob*>& vobs, const std::vector<zCVob*>& copies)
	{
		zCWayNet* const waynet = ogame->GetWorld()->GetWayNet();
		std::vector<std::pair<zCWaypoint*, zCWaypoint*>> points;

		for (size_t i = 0; waynet && i < vobs.size(); i++)
		{
			zCVobWaypoint* const from = vobs[i]->CastTo<zCVobWaypoint>();
			zCVobWaypoint* const to = copies[i]->CastTo<zCVobWaypoint>();

			if (from && to) points.push_back(std::make_pair(waynet->SearchWaypoint(from), waynet->SearchWaypoint(to)));
		}

		for (size_t i = 0; i < points.size(); i++)
		{
			for (size_t k = i + 1; k < points.size(); k++)
			{
				if (!points[i].first || !points[k].first || !points[i].second || !points[k].second) continue;
				if (waynet->HasWay(points[i].first, points[k].first)) waynet->CreateWay(points[i].second, points[k].second);
			}
		}
	}

	std::vector<zCVob*> GroupEdit::CopyInPlace(const std::vector<zCVob*>& vobs, zCVob* parent, bool sameParent)
	{
		std::vector<zCVob*> sources, copies;

		vobHierarchy.copyInGroup = true;
		history.MarkAsGroup();
		{
			TreeUpdate tree;

			for (zCVob* vob : vobs)
			{
				zCVob* const copy = CanBeCopied(vob) ? CopyVobInPlace(vob, sameParent ? vob->GetParentVob() : parent) : NULL;

				if (!copy) continue;

				sources.push_back(vob);
				copies.push_back(copy);
			}

			CopyWays(sources, copies);
		}
		vobHierarchy.copyInGroup = false;

		if (copies.empty()) print.PrintRed(GetLang("MSG_VOB_CANT_BE_COPIED"));

		return copies;
	}

	bool GroupEdit::Duplicate()
	{
		vobGroup.ShowBoxes(false);
		theApp.GetSelectedVob()->SetDrawBBox3D(FALSE);

		const std::vector<zCVob*> copies = CopyInPlace(vobGroup.GetRoots(), NULL, true);

		if (copies.empty()) return false;

		worldChanges.Set(true);
		vobGroup.Select(copies);
		history.JoinNextEdit(copies); // the copies and their first move are one step
		print.PrintGreen(GetLang("VOB_DUPLICATED"));

		return true;
	}

	void GroupEdit::Copy(bool cut)
	{
		copied.clear();
		isCut = cut;

		for (zCVob* vob : vobGroup.GetRoots()) copied.push_back(KeptVob(vob));

		// for the rest of the editor the last one is what has been copied
		vobHierarchy.vobToCopy = copied.back().Get();
		vobHierarchy.isVobParentChange = cut;
		print.PrintRed(GetLang(cut ? "VOB_CUT_OK" : "VOB_COPY_OK"));
	}

	bool GroupEdit::HasCopied() const
	{
		return !copied.empty() && copied.back().Get() == vobHierarchy.vobToCopy && isCut == vobHierarchy.isVobParentChange;
	}

	std::vector<zCVob*> GroupEdit::GetCopied() const
	{
		std::vector<zCVob*> vobs;

		for (const KeptVob& vob : copied)
		{
			if (vob.IsInWorld()) vobs.push_back(vob.Get());
		}

		return vobs;
	}

	void GroupEdit::Paste()
	{
		// a group is no parent: the copies then go where vobs without a parent are
		zCVob* const parent = vobGroup.IsActive() ? NULL : theApp.GetSelectedVob();

		if (isCut) PasteCut(parent);
		else PasteCopies(vobHierarchy.globalParent ? vobHierarchy.globalParent : parent);
	}

	void GroupEdit::PasteCopies(zCVob* parent)
	{
		const std::vector<zCVob*> vobs = GetCopied();

		for (zCVob* vob : vobs)
		{
			if (parent && (parent->IsPFX() || vob == parent || vob->HasChildrenRec(parent)))
			{
				print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));
				return;
			}
		}

		const std::vector<zCVob*> copies = CopyInPlace(vobs, parent, false);

		if (copies.empty()) return;

		vobGroup.Select(copies);
		MoveToCamera(theApp.options.GetIntVal("vobInsertItemLevel") != 0);
		history.JoinNextEdit(copies);
		print.PrintGreen(GetLang("UNION_VOB_INSERTED"));
	}

	void GroupEdit::PasteCut(zCVob* parent)
	{
		const std::vector<zCVob*> vobs = GetCopied();

		for (zCVob* vob : vobs)
		{
			if (!CanChangeVobParent(vob, parent)) return; // it says why. All of them or none
		}

		history.MarkAsGroup();
		{
			TreeUpdate tree;

			for (zCVob* vob : vobs) HandleParentChange(vob, parent, false, false);
		}

		copied.clear();
		vobHierarchy.vobToCopy = NULL;
		vobGroup.Select(vobs);
		print.PrintRed(GetLang("PARENT_CHANGE_OK"));
	}

	// In front of the camera, as far as the group is big
	void GroupEdit::MoveToCamera(bool keepHeight)
	{
		const float NEAREST = 250.0f;
		zCVob* const camera = ogame->GetCamera()->connectedVob;
		GroupMove move;

		move.Begin();

		zMAT4 pivot = move.GetStart();
		const zVEC3 middle = pivot.GetTranslation();
		float radius = 0.0f;

		for (zCVob* vob : vobGroup.GetMembers()) radius = max(radius, (vob->GetPositionWorld() - middle).Length());

		zVEC3 place = camera->GetPositionWorld() + camera->GetAtVectorWorld() * (NEAREST + radius);

		if (keepHeight) place[VY] = middle[VY];

		pivot.SetTranslation(place);
		move.Apply(pivot);
	}

	void GroupEdit::PutNearCamera()
	{
		MoveToCamera(false);
		print.PrintRed(GetLang("VOB_NEAR_CAMERA"));
	}

	void GroupEdit::PutOnFloor(bool ignoreBox)
	{
		for (zCVob* vob : vobGroup.GetRoots()) SetOnFloor_impl(vob, ignoreBox);

		print.PrintRed(GetLang(ignoreBox ? "TOOL_FLOOR_IGNORE_BBOX" : "TOOL_FLOOR"));
	}

	void GroupEdit::AlignToGround()
	{
		bool good = false;

		for (zCVob* vob : vobGroup.GetRoots()) good = AlignVobToGround(vob) || good;

		if (good) print.PrintGreen(GetLang("VOB_ALIGNED_TO_GROUND"));
		else print.PrintRed(GetLang("VOB_ALIGN_TO_GROUND_FAILED"));
	}
}
