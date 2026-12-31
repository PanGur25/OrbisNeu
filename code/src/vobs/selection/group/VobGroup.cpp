// See VobGroup.h

namespace GOTHIC_ENGINE {

	VobGroup vobGroup;

	bool VobGroup::Has(zCVob* vob) const
	{
		for (const KeptVob& member : members)
		{
			if (member.Get() == vob) return true;
		}

		return false;
	}

	std::vector<zCVob*> VobGroup::GetMembers() const
	{
		std::vector<zCVob*> vobs;

		for (const KeptVob& member : members) vobs.push_back(member.Get());

		return vobs;
	}

	std::vector<zCVob*> VobGroup::GetRoots() const
	{
		const std::vector<zCVob*> all = GetMembers();
		const std::unordered_set<zCVob*> known(all.begin(), all.end());
		std::vector<zCVob*> roots;

		for (zCVob* vob : all)
		{
			zCVob* parent = vob->GetParentVob();

			while (parent && !known.count(parent)) parent = parent->GetParentVob();

			if (!parent) roots.push_back(vob);
		}

		return roots;
	}

	void VobGroup::Select(const std::vector<zCVob*>& vobs, zCVob* active)
	{
		if (!active && !vobs.empty()) active = vobs.back();

		changing = true;

		if (theApp.GetSelectedVob() != active)
		{
			picking.ApplyPickSelection(active);

			if (active) ((onSelectNode)GetProcAddress(theApp.module, "SelectNode"))((uint32)active);
			else (callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
		}

		changing = false;
		members.clear();
		version++;

		if (vobs.size() < 2) return;

		for (zCVob* vob : vobs) members.push_back(KeptVob(vob));

		print.PrintGreen(zSTRING(CString(GetLang("GROUP_SELECTED")) + ": " + CString((int)members.size())));
	}

	void VobGroup::Toggle(zCVob* vob)
	{
		zCVob* const active = theApp.GetSelectedVob();
		std::vector<zCVob*> vobs = GetMembers();

		if (vobs.empty() && active) vobs.push_back(active);

		const auto known = std::find(vobs.begin(), vobs.end(), vob);

		if (known == vobs.end())
		{
			vobs.push_back(vob);
			Select(vobs, vob);
			return;
		}

		vobs.erase(known);
		Select(vobs, vob == active ? NULL : active);
	}

	void VobGroup::Clear()
	{
		if (members.empty()) return;

		members.clear();
		version++;
	}

	void VobGroup::OnSelect(zCVob* vob)
	{
		// the interface often selects the same vob once more
		if (!changing && vob != lastActive) Clear();

		lastActive = vob;
	}

	void VobGroup::Loop()
	{
		if (members.empty()) return;

		std::vector<zCVob*> left;

		for (const KeptVob& member : members)
		{
			if (member.IsInWorld()) left.push_back(member.Get());
		}

		if (left.size() == members.size()) return;

		if (Has(theApp.GetSelectedVob()) && left.size() > 1) Select(left, theApp.GetSelectedVob());
		else Clear();
	}

	void VobGroup::ShowBoxes(bool show) const
	{
		for (const KeptVob& member : members)
		{
			if (member.Get() != theApp.pickedVob) member.Get()->SetDrawBBox3D(show);
		}
	}
}
