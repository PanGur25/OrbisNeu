// See VobHiding.h

namespace GOTHIC_ENGINE {

	VobHiding vobHiding;

	void VobHiding::Add(zCVob* vob)
	{
		if (known.insert(vob).second)
		{
			Entry entry;
			entry.vob = KeptVob(vob);
			entry.shown = true;
			hidden.push_back(entry);
		}

		if (!vob->globalVobTreeNode) return;

		for (zCTree<zCVob>* child = vob->globalVobTreeNode->GetFirstChild(); child; child = child->GetNextChild())
		{
			if (child->GetData()) Add(child->GetData());
		}
	}

	void VobHiding::Hide(const std::vector<zCVob*>& vobs)
	{
		const Pause pause;

		for (zCVob* vob : vobs) Add(vob);
	}

	int VobHiding::ShowAll()
	{
		const int count = (int)hidden.size();

		Clear();
		return count;
	}

	void VobHiding::Clear()
	{
		Apply(false);
		hidden.clear();
		known.clear();
	}

	void VobHiding::AddTo(zCArray<zCVob*>& ignored) const
	{
		for (const Entry& entry : hidden) ignored.InsertEnd(entry.vob.Get());
	}

	void VobHiding::Apply(bool hide)
	{
		if (applied == hide) return;

		applied = hide;

		for (Entry& entry : hidden)
		{
			zCVob* const vob = entry.vob.Get();

			if (hide)
			{
				entry.shown = vob->GetShowVisual() != FALSE;
				vob->SetShowVisual(FALSE);
			}
			else vob->SetShowVisual(entry.shown);
		}
	}

	void VobHiding::Loop()
	{
		if (hidden.empty()) return;

		const Pause pause;

		for (size_t i = hidden.size(); i-- > 0;)
		{
			if (hidden[i].vob.IsInWorld()) continue;

			known.erase(hidden[i].vob.Get());
			hidden.erase(hidden.begin() + i);
		}
	}

	VobHiding::Pause::Pause() : wasApplied(vobHiding.applied)
	{
		vobHiding.Apply(false);
	}

	VobHiding::Pause::~Pause()
	{
		vobHiding.Apply(wasApplied);
	}
}
