// See GroupActions.h

namespace GOTHIC_ENGINE {

	static std::vector<zCVob*> GetSelection()
	{
		std::vector<zCVob*> vobs = vobGroup.GetMembers();

		if (vobs.empty() && theApp.GetSelectedVob()) vobs.push_back(theApp.GetSelectedVob());

		return vobs;
	}

	// An item is known by its instance, any other vob by its model, and what has no model by its class
	static std::string GetLook(zCVob* vob)
	{
		zCVisual* const visual = vob->GetVisual();
		const zSTRING name = vob->CastTo<oCItem>() ? vob->GetObjectName() : visual ? visual->GetVisualName() : "";

		return std::string(vob->_GetClassDef()->className.ToChar()) + "|" + (name.ToChar() ? name.ToChar() : "");
	}

	static void SelectSame(const std::vector<zCVob*>& vobs)
	{
		std::set<std::string> looks;
		std::vector<zCVob*> same;
		zCArray<zCVob*> all;

		for (zCVob* vob : vobs) looks.insert(GetLook(vob));

		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, all, NULL);

		for (int i = 0; i < all.GetNumInList(); i++)
		{
			if (IsForGroup(all[i]) && !vobHiding.IsHidden(all[i]) && looks.count(GetLook(all[i]))) same.push_back(all[i]);
		}

		if (same.size() > vobs.size()) vobGroup.Select(same, theApp.GetSelectedVob());
		else print.PrintRed(GetLang("GROUP_NO_SAME"));
	}

	static void AddChildren(zCVob* vob, std::vector<zCVob*>& vobs, std::unordered_set<zCVob*>& known)
	{
		if (!vob->globalVobTreeNode) return;

		for (zCTree<zCVob>* child = vob->globalVobTreeNode->GetFirstChild(); child; child = child->GetNextChild())
		{
			zCVob* const data = child->GetData();

			if (!data) continue;
			if (IsForGroup(data) && known.insert(data).second) vobs.push_back(data);

			AddChildren(data, vobs, known);
		}
	}

	static void SelectChildren(const std::vector<zCVob*>& vobs)
	{
		std::vector<zCVob*> after = vobs;
		std::unordered_set<zCVob*> known(vobs.begin(), vobs.end());

		for (zCVob* vob : vobs) AddChildren(vob, after, known);

		if (after.size() > vobs.size()) vobGroup.Select(after, theApp.GetSelectedVob());
		else print.PrintRed(GetLang("GROUP_NO_CHILDREN"));
	}

	static void Hide(const std::vector<zCVob*>& vobs)
	{
		vobGroup.Select(std::vector<zCVob*>()); // what is not seen must not be moved by accident
		vobHiding.Hide(vobs);
		print.PrintGreen(zSTRING(CString(GetLang("GROUP_HIDDEN")) + ": " + CString((int)vobs.size())));
	}

	static void Align(int axis)
	{
		zCVob* const active = theApp.GetSelectedVob();

		if (!vobGroup.IsActive())
		{
			print.PrintRed(GetLang("GROUP_NEEDED"));
			return;
		}

		if (CheckIfVobBlocked(active)) return;

		GroupMove move;

		move.Begin();
		move.PutInLine(axis, active);
		print.PrintGreen(GetLang("GROUP_ALIGNED"));
	}

	void DoGroupAction(GroupAction action)
	{
		if (!ogame || !ogame->GetWorld() || !theApp.IsAWorldLoaded() || theApp.g_bIsPlayingGame || Grab.IsActive() || selectBox.IsDrawn()
			|| picking.GetPickMode() != SWM_VOBS || GetSelectedTool() == TM_BBOXEDIT) return;

		if (action == GROUP_SHOW)
		{
			print.PrintGreen(zSTRING(CString(GetLang("GROUP_SHOWN")) + ": " + CString(vobHiding.ShowAll())));
			return;
		}

		const std::vector<zCVob*> vobs = GetSelection();

		if (vobs.empty())
		{
			print.PrintRed(GetLang("GROUP_NOTHING"));
			return;
		}

		switch (action)
		{
		case GROUP_SAME: SelectSame(vobs); break;
		case GROUP_CHILDREN: SelectChildren(vobs); break;
		case GROUP_HIDE: Hide(vobs); break;
		case GROUP_ALIGN_X:
		case GROUP_ALIGN_Y:
		case GROUP_ALIGN_Z: Align(HumanAxes::ToEngine(action - GROUP_ALIGN_X)); break;
		}
	}

	void GroupKeys()
	{
		static const char* names[GROUP_ACTIONS] = { "GROUP_SAME", "GROUP_CHILDREN", "GROUP_HIDE", "GROUP_SHOW",
			"GROUP_ALIGN_X", "GROUP_ALIGN_Y", "GROUP_ALIGN_Z" };

		if (picking.IsInputBlocked()) return;

		for (int i = 0; i < GROUP_ACTIONS; i++)
		{
			if (!keys.KeyPressed(names[i], true)) continue;

			DoGroupAction((GroupAction)i);
			return;
		}
	}
}
