// See History.h

namespace GOTHIC_ENGINE {

	History history;

	static const size_t MAX_STEPS = 200;

	bool History::IsRecording() const
	{
		return !working && !theApp.g_bIsPlayingGame && !theApp.isExit && worldFiles.treeIsReady && ogame && ogame->GetWorld();
	}

	void History::Loop()
	{
		frame++;

		if (!IsRecording()) return;

		watch.Loop(frame);

		if (watch.GetVob() != theApp.GetSelectedVob())
		{
			TakeEdit();
			watch.Start(theApp.GetSelectedVob());
		}
		else if (watch.IsFinished()) TakeEdit();
	}

	// Ctrl+Z in a field belongs to its text
	static bool IsTyping()
	{
		char name[128] = "";

		GetClassNameA(GetFocus(), name, sizeof name);
		CharUpperA(name);

		return strstr(name, "EDIT") != NULL;
	}

	void History::ReadKeys()
	{
		const SpacerWorkMode mode = picking.GetPickMode();

		if (!theApp.IsAWorldLoaded() || Grab.IsActive() || gizmo.IsCaptured() || theApp.camMan.cameraRun
			|| mode != SWM_VOBS && mode != SWM_MULTISELECT || IsTyping()) return;

		if (keys.KeyPressed("UNDO", true)) Undo();
		else if (keys.KeyPressed("REDO", true)) Redo();
	}

	void History::TakeEdit()
	{
		HistoryAction* action = watch.Take();

		if (!action) return;

		// a created vob comes back as it was at the last moment, so there is nothing to record
		const bool isJoined = joined.Get() == action->GetVob();
		joined = KeptVob();

		if (isJoined) delete action;
		else Add(action, watch.GetChangeFrame());
	}

	void History::Push(HistoryAction* action)
	{
		TakeEdit(); // it was before
		Add(action, frame);
	}

	void History::Add(HistoryAction* action, int actionFrame)
	{
		Free(undone);

		if (done.empty() || done.back().frame != actionFrame)
		{
			if (done.size() == MAX_STEPS)
			{
				Free(done.front());
				done.erase(done.begin());
			}

			Step step;
			step.frame = actionFrame;
			done.push_back(step);
		}

		done.back().actions.push_back(action);
	}

	// The cameras of cutscenes are not recorded: their keys know each other, the engine rebuilds them itself
	static bool IsOfCamera(zCVob* vob)
	{
		return dynamic_cast<zCCSCamera*>(vob) || dynamic_cast<zCCamTrj_KeyFrame*>(vob);
	}

	void History::OnCreate(zCVob* vob)
	{
		if (!IsRecording() || IsTemporaryVob(vob) || IsOfCamera(vob)) return;

		// a child comes and goes together with its parent
		if (!done.empty() && done.back().frame == frame)
		{
			for (HistoryAction* action : done.back().actions)
			{
				if (!dynamic_cast<CreateAction*>(action)) continue;

				for (zCVob* parent = vob->GetParentVob(); parent; parent = parent->GetParentVob())
				{
					if (parent == action->GetVob()) return;
				}
			}
		}

		Push(new CreateAction(vob));
	}

	void History::OnRemove(zCVob* vob)
	{
		if (!IsRecording()) return;

		TakeEdit();

		if (watch.GetVob() == vob) watch.Stop();
		if (!IsOfCamera(vob) && !IsTemporaryVob(vob)) Push(new RemoveAction(vob));
	}

	void History::OnParentChange(zCVob* vob, zCVob* oldParent)
	{
		if (IsRecording() && oldParent && vob->GetParentVob() != oldParent) Push(new ParentAction(vob, oldParent));
	}

	void History::OnWorldChange()
	{
		if (IsRecording()) watch.MarkChanged(frame);
	}

	void History::BeforeEdit(zCVob* vob)
	{
		if (!IsRecording()) return;

		if (watch.GetVob() != vob)
		{
			TakeEdit();
			watch.Start(vob);
		}

		watch.MarkChanged(frame);
	}

	bool History::Go(std::vector<Step>& to, std::vector<Step>& from, bool forward)
	{
		if (!IsRecording()) return false;

		Selector.EndTranslation();
		TakeEdit();

		if (from.empty())
		{
			print.PrintRed(GetLang(forward ? "HISTORY_NO_REDO" : "HISTORY_NO_UNDO"));
			return false;
		}

		Step step = from.back();
		from.pop_back();

		const size_t count = step.actions.size();
		bool good = true;

		working = true;
		watch.Stop();
		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

		for (size_t i = 0; i < count; i++)
		{
			HistoryAction* action = step.actions[forward ? i : count - 1 - i];

			good = (forward ? action->Redo() : action->Undo()) && good;
		}

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
		worldChanges.Set(true);

		if (good)
		{
			ShowResult(step, forward);
			to.push_back(step);
		}
		else
		{
			print.PrintRed(GetLang("HISTORY_FAILED"));
			Free(step);
		}

		working = false;
		return good;
	}

	void History::ShowResult(const Step& step, bool forward)
	{
		HistoryAction* const last = forward ? step.actions.back() : step.actions.front();
		zCVob* const vob = last->GetVob();
		const bool inWorld = vob && vob->GetHomeWorld() == ogame->GetWorld();

		if (inWorld && picking.GetPickMode() == SWM_VOBS)
		{
			auto selectNode = (onSelectNode)GetProcAddress(theApp.module, "SelectNode");

			theApp.SetSelectedVob(vob, "History");
			selectNode((uint32)vob);
			vobProperties.SelectObject(vob);

			if (GetSelectedTool() == TM_BBOXEDIT) bboxEditor.PrepareBboxVobs(theApp.GetSelectedVob());
		}

		CString text = CString(GetLang(forward ? "HISTORY_REDONE" : "HISTORY_UNDONE")) + " " + CString(GetLang(last->GetName()));

		if (vob && !vob->GetVobName().IsEmpty()) text += CString(", ") + vob->GetVobName().ToChar();
		if (step.actions.size() > 1) text += CString(" (") + CString((int)step.actions.size()) + ")";

		print.PrintGreen(zSTRING(text));
	}

	void History::Free(Step& step)
	{
		for (HistoryAction* action : step.actions) delete action;

		step.actions.clear();
	}

	void History::Free(std::vector<Step>& steps)
	{
		for (Step& step : steps) Free(step);

		steps.clear();
	}

	void History::Clear()
	{
		watch.Stop();
		joined = KeptVob();
		Free(done);
		Free(undone);
	}
}
