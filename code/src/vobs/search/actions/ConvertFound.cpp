// Actions with the found vobs: convert them to another class

namespace GOTHIC_ENGINE {

	int SpacerApp::SearchConvertFound(int radius, int selectedCount)
	{
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;
		Array<uint> arr; // already processed

		bool debug = false; // debug output to console
		bool timing = false; // timing output to console (diagnosing slow conversion)

		theApp.SetSelectedVob(NULL);

		convertDbgCount = 0;

		if (debug)
			cmd << "[CONVERT] SearchFillVobClass: Convert branch, resultFound="
				<< resultFound.GetNum() << " selectedCount=" << selectedCount
				<< " cur_vob_convert=" << (int)search.cur_vob_convert << endl;

		// report the found count to the UI BEFORE the conversion starts:
		// the "vobs to process" message must precede the conversion edits
		if (search.cur_vob_convert)
		{
			static auto callCountFunc = (callVoidFunc)GetProcAddress(theApp.module, "OnConvertVobsCount");

			if (callCountFunc)
			{
				Stack_PushInt(theApp.search.lastFoundCount);
				callCountFunc();
			}
		}

		DWORD tLoop = GetTickCount();

		// Suspend tree updates for the whole batch: per-vob OnVobRemove
		// forced a full TreeView repaint (~200 ms each) plus a dictionary
		// rebuild; the removal batch defers all UI work to one refresh at
		// the end (same pattern as the ReplaceVobTree branch below).
		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

		// conversion in progress: the UI suppresses user action log messages
		// (parent change / vob inserted / vob removed) while this flag is set
		static auto convertModeFunc = (callVoidFunc)GetProcAddress(theApp.module, "OnConvertMode");

		if (convertModeFunc)
		{
			Stack_PushInt(1);
			convertModeFunc();
		}

		for (int i = 0; i < resultFound.GetNum(); i++)
		{
			zCVob* vob = resultFound[i];

			if (debug)
				cmd << "[CONVERT] loop i=" << i << " vob=" << (int)vob << endl;

			if (vob && arr.SearchEqual((uint)vob) == Invalid)
			{
				// forbidden for conversion (zCZone and subclasses, waypoints,
				// spots, lights, ...): such vobs are never converted;
				// log the skip with vob name + class so the player sees why
				if (IsConvertForbiddenClass(vob->_GetClassDef()))
				{
					PrintInfoWinMessage(GetLang("CONVERT_SKIP_FORBIDDEN_VOBS") + GetVobNameSafe(vob).ToChar());
					continue;
				}

				if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
				{
					continue;
				}

				//cmd << "Replace vob: " << GetVobName(vob) << endl;

				DWORD tVob = GetTickCount();

				if (SearchHandleConvert(resultFound[i]))
				{
					resultCount += 1;
				}

				if (timing)
					cmd << "[CONVERT] loop i=" << i << " vobMs=" << (GetTickCount() - tVob) << endl;

				arr.Insert((uint)vob);
			}
		}

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

		if (convertModeFunc)
		{
			Stack_PushInt(0);
			convertModeFunc();
		}

		if (timing)
			cmd << "[CONVERT] SearchFillVobClass: Convert done, resultCount=" << resultCount
				<< " totalMs=" << (GetTickCount() - tLoop) << endl;

		if (debug)
			cmd << "[CONVERT] SearchFillVobClass: Convert done, resultCount=" << resultCount << endl;

		return resultCount;
	}
}
