// See GroupMove.h

namespace GOTHIC_ENGINE {

	// A turn is kept as three rows, so that a vector is turned by three products
	static zVEC3 Turned(const zVEC3* turn, const zVEC3& v)
	{
		return zVEC3(turn[0].Dot(v), turn[1].Dot(v), turn[2].Dot(v));
	}

	static void TurnAxes(const zVEC3* turn, zMAT4& trafo)
	{
		trafo.SetRightVector(Turned(turn, trafo.GetRightVector()));
		trafo.SetUpVector(Turned(turn, trafo.GetUpVector()));
		trafo.SetAtVector(Turned(turn, trafo.GetAtVector()));
	}

	static bool HasSameAxes(const zMAT4& a, const zMAT4& b)
	{
		for (int r = 0; r < 3; r++)
		{
			if (memcmp(&a.v[r][0], &b.v[r][0], 3 * sizeof(float))) return false;
		}

		return true;
	}

	// The turn which leads from one place to another. The axes are made exactly perpendicular, or a group would become skewed
	static void GetTurn(const zMAT4& from, const zMAT4& to, zVEC3* turn)
	{
		const zVEC3 f[3] = { from.GetRightVector(), from.GetUpVector(), from.GetAtVector() };
		const zVEC3 t[3] = { to.GetRightVector(), to.GetUpVector(), to.GetAtVector() };

		for (int r = 0; r < 3; r++)
		{
			turn[r] = f[0] * t[0][r] + f[1] * t[1][r] + f[2] * t[2][r];
		}

		turn[0].Normalize();
		turn[1] = (turn[1] - turn[0] * turn[0].Dot(turn[1])).Normalize();
		turn[2] = turn[0].Cross(turn[1]);
	}

	zMAT4 GroupMove::GetPivot()
	{
		zMAT4 pivot = theApp.GetSelectedVob()->trafoObjToWorld;

		if (vobGroup.IsActive())
		{
			const std::vector<zCVob*> roots = vobGroup.GetRoots();
			zVEC3 middle(0.0f, 0.0f, 0.0f);

			for (zCVob* vob : roots) middle += vob->GetPositionWorld() * (1.0f / roots.size());

			pivot.SetTranslation(middle);
		}

		return pivot;
	}

	void GroupMove::Begin()
	{
		isGroup = vobGroup.IsActive();
		start = GetPivot();
		parts.clear();

		for (zCVob* vob : isGroup ? vobGroup.GetRoots() : std::vector<zCVob*>(1, theApp.GetSelectedVob()))
		{
			Part part;
			VobSize size;

			part.vob = KeptVob(vob);
			part.trafo = vob->trafoObjToWorld;
			part.turns = !size.Read(vob) || !size.TurnsByQuarters(vob);

			if (zCMover* mover = vob->CastTo<zCMover>())
			{
				for (int i = 0; i < mover->keyframeList.GetNumInList(); i++) part.keys.push_back(mover->keyframeList[i]);
			}

			parts.push_back(part);
		}
	}

	void GroupMove::ApplyKeys(const Part& part, const zVEC3* turn, const zVEC3& from, const zVEC3& to)
	{
		zCMover* const mover = part.vob.Get()->CastTo<zCMover>();

		if (!mover || mover->keyframeList.GetNumInList() != (int)part.keys.size()) return;

		for (size_t i = 0; i < part.keys.size(); i++)
		{
			zCMover::zTMov_Keyframe& key = mover->keyframeList[i];
			zMAT4 axes;

			key = part.keys[i];
			if (!turn) continue;

			key.pos = to + Turned(turn, key.pos - from);
			key.quat.QuatToMatrix4(axes);
			TurnAxes(turn, axes);
			key.quat.Matrix4ToQuat(axes);
		}
	}

	void GroupMove::Apply(const zMAT4& pivot) const
	{
		if (!isGroup)
		{
			if (!parts.empty()) HandleVobTrafo(parts[0].vob.Get(), pivot);
			return;
		}

		const bool returns = !memcmp(&pivot, &start, sizeof pivot);
		const bool turns = !HasSameAxes(pivot, start);
		const zVEC3 from = start.GetTranslation(), to = pivot.GetTranslation();
		zVEC3 turn[3] = { zVEC3(1.0f, 0.0f, 0.0f), zVEC3(0.0f, 1.0f, 0.0f), zVEC3(0.0f, 0.0f, 1.0f) };

		if (turns) GetTurn(start, pivot, turn);

		for (const Part& part : parts)
		{
			if (!part.vob.IsInWorld()) continue;

			zMAT4 trafo = part.trafo;
			const zVEC3 place = trafo.GetTranslation();

			if (turns && part.turns) TurnAxes(turn, trafo);
			if (!returns) trafo.SetTranslation(turns ? to + Turned(turn, place - from) : place + (to - from));

			HandleVobTrafo(part.vob.Get(), trafo);
			ApplyKeys(part, returns ? NULL : turn, from, to);
		}

		// the window of the properties shows the active vob
		matrixUpdate.OnUpdateMatrix(theApp.GetSelectedVob());
	}

	void GroupMove::PutInLine(int axis, zCVob* leader) const
	{
		const zVEC3 same[3] = { zVEC3(1.0f, 0.0f, 0.0f), zVEC3(0.0f, 1.0f, 0.0f), zVEC3(0.0f, 0.0f, 1.0f) };
		const float line = leader->GetPositionWorld()[axis];

		for (const Part& part : parts)
		{
			zCVob* const vob = part.vob.Get();

			if (vob == leader || vob->HasChildrenRec(leader)) continue; // the leader stays where it is

			zMAT4 trafo = part.trafo;
			const zVEC3 from = trafo.GetTranslation();
			zVEC3 to = from;

			to[axis] = line;
			trafo.SetTranslation(to);
			HandleVobTrafo(vob, trafo);
			ApplyKeys(part, same, from, to);
		}

		matrixUpdate.OnUpdateMatrix(leader);
	}

	bool GroupMove::Has(zCVob* vob) const
	{
		for (; vob; vob = vob->GetParentVob())
		{
			for (const Part& part : parts)
			{
				if (part.vob.Get() == vob) return true;
			}
		}

		return false;
	}

	float GroupMove::GetBottom() const
	{
		float bottom = -FLT_MAX;

		for (const Part& part : parts)
		{
			zCVob* const vob = part.vob.Get();

			bottom = max(bottom, start.GetTranslation()[VY] - vob->GetPositionWorld()[VY] + BottomOffset(vob));
		}

		return bottom;
	}

	void MoveWithKeys()
	{
		if (!vobGroup.IsActive())
		{
			VobMoving();
			return;
		}

		// the keys know only the active vob. What they do with it is done with the group
		zCVob* const vob = theApp.GetSelectedVob();
		const zMAT4 before = vob->trafoObjToWorld;
		GroupMove move;

		move.Begin();
		VobMoving();

		const zMAT4 after = vob->trafoObjToWorld;

		if (!memcmp(&before, &after, sizeof before)) return;

		zMAT4 pivot = after;
		pivot.SetTranslation(move.GetStart().GetTranslation() + after.GetTranslation() - before.GetTranslation());

		HandleVobTrafo(vob, before); // it may be a child of another member
		move.Apply(pivot);
	}
}
