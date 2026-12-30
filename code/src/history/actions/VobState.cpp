// See VobState.h

namespace GOTHIC_ENGINE {

	void VobState::Read(zCVob* vob)
	{
		trafo = vob->trafoObjToWorld;
		ownBox = HasOwnBox(vob);
		box = vob->GetBBox3DWorld();
		name = vob->GetVobName();
		visual = vob->GetVisual() ? vob->GetVisual()->GetVisualName() : "";

		zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);
		zSTRING buffer;

		arch->SetStringEOL(zSTRING("\n"));
		arch->WriteObject(vob);
		arch->GetBufferString(buffer);
		arch->Close();
		zRELEASE(arch);

		text = buffer.ToChar();
		plain = WithoutPlace(text);
		keys.clear();
		children.clear();

		// the level has the whole world under it and never moves
		if (!dynamic_cast<zCVobLevelCompo*>(vob)) ReadChildren(vob->globalVobTreeNode);

		if (zCMover* mover = vob->CastTo<zCMover>())
		{
			for (int i = 0; i < mover->keyframeList.GetNumInList(); i++) keys.push_back(mover->keyframeList[i]);
		}
	}

	void VobState::ReadChildren(zCTree<zCVob>* node)
	{
		if (!node) return;

		for (zCTree<zCVob>* child = node->GetFirstChild(); child; child = child->GetNextChild())
		{
			zCVob* vob = child->GetData();

			if (!vob || IsTemporaryVob(vob)) continue;

			ChildPlace place;
			place.vob = KeptVob(vob);
			place.trafo = vob->trafoObjToWorld;
			place.box = vob->bbox3D;
			children.push_back(place);

			ReadChildren(child);
		}
	}

	std::string VobState::WithoutPlace(const std::string& text)
	{
		static const char* placeLines[] = { "trafoOSToWSRot", "trafoOSToWSPos", "bbox3DWS" };
		std::string result;

		// the header has the time in it
		const size_t begin = text.find("[%");

		for (size_t start = begin == std::string::npos ? 0 : begin; start < text.size();)
		{
			size_t end = text.find('\n', start);
			if (end == std::string::npos) end = text.size() - 1;

			const std::string line = text.substr(start, end + 1 - start);
			const size_t first = line.find_first_not_of(" \t");
			bool isPlace = false;

			for (const char* word : placeLines)
			{
				isPlace = isPlace || first != std::string::npos && !line.compare(first, strlen(word), word);
			}

			if (!isPlace) result += line;
			start = end + 1;
		}

		return result;
	}

	bool VobState::IsPlaceOf(zCVob* vob) const
	{
		return !memcmp(&trafo, &vob->trafoObjToWorld, sizeof trafo) && (!ownBox || IsSameBox(box, vob->GetBBox3DWorld()));
	}

	bool VobState::IsSamePlace(const VobState& other) const
	{
		return !memcmp(&trafo, &other.trafo, sizeof trafo) && (!ownBox || !other.ownBox || IsSameBox(box, other.box));
	}

	bool VobState::IsSameContent(const VobState& other) const
	{
		if (plain != other.plain || keys.size() != other.keys.size()) return false;

		for (size_t i = 0; i < keys.size(); i++)
		{
			if (memcmp(&keys[i].pos, &other.keys[i].pos, sizeof(zVEC3)) || memcmp(&keys[i].quat, &other.keys[i].quat, sizeof(zCQuat)))
				return false;
		}

		return true;
	}

	void VobState::Restore(zCVob* vob) const
	{
		VobState now;
		now.Read(vob);

		// first the place, together with the children: the text sets it only for the vob itself
		if (memcmp(&trafo, &now.trafo, sizeof trafo)) HandleVobTrafo(vob, trafo);

		if (plain != now.plain) vobProperties.ReadText(vob, text.c_str(), name, visual, TRUE);

		if (!now.IsSameContent(*this))
		{
			if (zCMover* mover = vob->CastTo<zCMover>()) RestoreKeys(mover);
		}

		// the numbers of the text are rounded
		if (memcmp(&trafo, &vob->trafoObjToWorld, sizeof trafo)) SetExactTrafo(vob, trafo);

		if (ownBox && !IsSameBox(box, vob->GetBBox3DWorld()))
		{
			vob->SetBBox3DWorld(box);
			SetExactTrafo(vob, trafo); // the world finds the vob by its box
		}

		// a place typed in the properties leaves the children behind, a dragged vob takes them with it
		for (const ChildPlace& place : children)
		{
			zCVob* child = place.vob.Get();

			if (!place.vob.IsInWorld() || !memcmp(&place.trafo, &child->trafoObjToWorld, sizeof trafo)) continue;

			SetExactTrafo(child, place.trafo);
			child->bbox3D = place.box;
		}
	}

	void VobState::RestoreKeys(zCMover* mover) const
	{
		mover->keyframeList.DeleteList();

		for (const zCMover::zTMov_Keyframe& key : keys) mover->keyframeList.InsertEnd(key);

		const int last = max((int)keys.size() - 1, 0);

		if (mover->actKeyframe > last)
		{
			mover->actKeyframe = last;
			mover->actKeyframeF = (float)last;
		}

		if (mover->nextKeyframe > last) mover->nextKeyframe = last;
	}
}
