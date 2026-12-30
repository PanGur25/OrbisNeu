// See VobBranch.h

namespace GOTHIC_ENGINE {

	void VobBranch::Remember()
	{
		members.clear();
		ways.clear();
		waterDepth = 0;
		underWater = 0;

		if (!root.IsInWorld()) return;

		RememberBranch(root.Get()->globalVobTreeNode);

		if (zCVobWaypoint* point = dynamic_cast<zCVobWaypoint*>(root.Get())) RememberWays(point);
	}

	void VobBranch::RememberBranch(zCTree<zCVob>* node)
	{
		zCVob* vob = node->GetData();

		if (!vob) return;

		// the engine makes these itself when their parent comes into the world
		if (vob != root.Get() && IsTemporaryVob(vob)) return;

		Member member;
		member.vob = KeptVob(vob);
		member.parent = KeptVob(vob->GetParentVob());
		member.trafo = vob->trafoObjToWorld;
		member.box = vob->bbox3D;
		members.push_back(member);

		// the first child of the list is the one which was added last
		std::vector<zCTree<zCVob>*> children;

		for (zCTree<zCVob>* child = node->GetFirstChild(); child; child = child->GetNextChild()) children.push_back(child);
		for (size_t i = children.size(); i-- > 0;) RememberBranch(children[i]);
	}

	void VobBranch::RememberWays(zCVobWaypoint* vob)
	{
		zCWayNet* waynet = ogame->GetWorld()->GetWayNet();
		zCWaypoint* point = waynet ? waynet->SearchWaypoint(vob) : NULL;

		if (!point) return;

		waterDepth = point->waterDepth;
		underWater = point->underWater;

		for (zCList<zCWay>* way = point->wayList.GetNextInList(); way; way = way->GetNextInList())
		{
			zCWaypoint* goal = way->GetData()->GetGoalWaypoint(point);

			if (goal && goal->GetVob()) ways.push_back(KeptVob(goal->GetVob()));
		}
	}

	bool VobBranch::Remove()
	{
		if (!root.IsInWorld()) return false;

		Remember();
		vobRemover.RemoveVob(root.Get());

		return true;
	}

	bool VobBranch::Return()
	{
		if (members.empty() || root.IsInWorld()) return false;

		zCWorld* world = ogame->GetWorld();
		zCVob* const vob = root.Get();

		vobCreator.selectNextVob = false;
		vob->drawBBox3D = false;

		if (zCVobWaypoint* point = dynamic_cast<zCVobWaypoint*>(vob))
		{
			world->AddVob(point);
			ReturnWaypoint(point);
			return true;
		}

		// The engine adds the children before their parent, the tree of the window needs the parent first
		const auto wasBlocked = vobCreator.nextInsertBlocked;

		vobCreator.nextInsertBlocked = true;
		const bool added = AddMembers();
		vobCreator.nextInsertBlocked = wasBlocked;

		if (added) ShowInTree(vob->globalVobTreeNode);

		return added;
	}

	bool VobBranch::AddMembers() const
	{
		zCWorld* world = ogame->GetWorld();
		zCVob* const vob = root.Get();

		for (const Member& member : members)
		{
			if (member.vob.IsInWorld() && member.vob.Get()->GetParentVob() == member.parent.Get()) continue; // came with its parent

			if (member.parent.IsInWorld()) world->AddVobAsChild(member.vob.Get(), member.parent.Get()->globalVobTreeNode);
			else if (member.vob.Get() == vob && !member.parent.Get()) world->AddVob(vob);
			else if (member.vob.Get() == vob) return false;
		}

		for (const Member& member : members)
		{
			if (!member.vob.IsInWorld()) continue;

			SetExactTrafo(member.vob.Get(), member.trafo);
			member.vob.Get()->bbox3D = member.box;
		}

		return true;
	}

	void VobBranch::ShowInTree(zCTree<zCVob>* node)
	{
		if (!node || !node->GetData()) return;

		vobCreator.OnCreateVob(node->GetData(), false);

		for (zCTree<zCVob>* child = node->GetFirstChild(); child; child = child->GetNextChild()) ShowInTree(child);
	}

	void VobBranch::ReturnWaypoint(zCVobWaypoint* vob) const
	{
		zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

		if (!waynet) return;

		zCWaypoint* point = zfactory->CreateWaypoint();

		point->Init(vob);
		point->waterDepth = waterDepth;
		point->underWater = underWater;
		waynet->InsertWaypoint(point);

		for (const KeptVob& way : ways)
		{
			if (!way.IsInWorld()) continue;

			zCWaypoint* goal = waynet->SearchWaypoint(static_cast<zCVobWaypoint*>(way.Get()));

			if (goal && goal != point && !waynet->HasWay(point, goal)) waynet->CreateWay(point, goal);
		}
	}
}
