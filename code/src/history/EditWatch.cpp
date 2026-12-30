// See History.h

namespace GOTHIC_ENGINE {

	void EditWatch::Start(zCVob* newVob)
	{
		Stop();

		if (!newVob || !newVob->GetHomeWorld()) return;

		vob = newVob;
		vob->AddRef();
		before.Read(vob);
		lastTrafo = vob->trafoObjToWorld;
		lastBox = vob->GetBBox3DWorld();
	}

	void EditWatch::Stop()
	{
		if (vob) vob->Release();

		vob = NULL;
		before = VobState(); // it keeps the children alive
		changed = false;
	}

	void EditWatch::MarkChanged(int frame)
	{
		if (!vob) return;

		if (!changed) changeFrame = frame;

		changed = true;
		quietSince = GetTickCount();
	}

	void EditWatch::Loop(int frame)
	{
		if (!vob || !vob->GetHomeWorld()) return;

		const zTBBox3D box = vob->GetBBox3DWorld();
		const bool moves = memcmp(&lastTrafo, &vob->trafoObjToWorld, sizeof lastTrafo)
			|| memcmp(&lastBox, &box, sizeof box) && VobState::HasOwnBox(vob);

		lastTrafo = vob->trafoObjToWorld;
		lastBox = box;

		if (moves || !changed && !before.IsPlaceOf(vob)) MarkChanged(frame);
	}

	bool EditWatch::IsFinished() const
	{
		const DWORD PAUSE = 300;

		return changed && !Grab.IsActive() && !gizmo.IsCaptured() && GetTickCount() - quietSince >= PAUSE;
	}

	HistoryAction* EditWatch::Take()
	{
		if (!changed) return NULL;

		changed = false;

		if (!vob->GetHomeWorld()) return NULL;

		VobState now;
		now.Read(vob);

		if (now.IsSame(before)) return NULL;

		HistoryAction* action = new EditAction(vob, before, now);
		before = now;

		return action;
	}
}
