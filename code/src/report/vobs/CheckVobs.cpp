// Error report, vobs: order of the checks, nesting, names

namespace GOTHIC_ENGINE {

	void ErrorReport::AddVobEntry(ErrorReportType type, ErrorReportProblemType problem, zCVob* vob, zSTRING name)
	{
		auto entry = new ErrorReportEntry();

		entry->SetErrorType(type);
		entry->SetProblemType(problem);
		entry->SetObject((uint)vob);
		entry->SetVobName(name);
		entry->SetMaterialName("");
		entry->SetTextureName("");

		AddEntry(entry);
	}

	void ErrorReport::CheckVobs(int autoFix)
	{
		zCArray<zCVob*> activeVobList;

		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, activeVobList, 0);

		int count = activeVobList.GetNumInList();

		ErrorReportNames names;

		if (autoFix)
		{
			cmd << endl << "<===== AUTO FIX MOD ACTIVATED =====>" << endl;
		}

		for (int i = 0; i < count; i++)
		{
			zCVob* vob = activeVobList.GetSafe(i);

			if (!vob) continue;

			CheckVobNesting(vob);

			if (IsSpacerVob(vob)) continue;

			// false: the other checks are not for this vob
			if (!CheckVobKind(vob, autoFix)) continue;

			CheckVobVisual(vob, autoFix);
			CheckVobTarget(vob);

			if (!CheckMob(vob)) continue;

			CheckVobSound(vob);
			CheckMobBed(vob);
			CheckVobName(vob);
			CheckTriggerFields(vob);
			CheckWaypoint(vob, names);
			CheckMobContainer(vob, names);
		}

		CheckZones();
		CheckLights(autoFix);
		CheckStartWaypoint();

		if (autoFix)
		{
			cmd << endl << "<AUTO FIX MOD END>" << endl;
			print.PrintRed(GetLang("REPORT_ALL_CONSOLE").ToChar());
		}
	}

	void ErrorReport::CheckVobNesting(zCVob* vob)
	{
		// Nesting depth: count the vob ancestors above this vob (walk up
		// the tree, stop at the world root node which carries no vob data).
		// Flag deep nesting (>= 5 levels). LevelCompo and Spacer vobs are
		// exempt (the LevelCompo is a legitimate container).
		if (!IsSpacerVob(vob) && !vob->CastTo<zCVobLevelCompo>())
		{
			int nestingDepth = 0;
			zCTree<zCVob>* parentNode = vob->globalVobTreeNode ? vob->globalVobTreeNode->GetParent() : 0;

			while (parentNode && parentNode->GetData())
			{
				nestingDepth++;
				parentNode = parentNode->GetParent();
			}

			if (nestingDepth >= 5)
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_VOB_NESTING_DEPTH, vob, GetVobNameSafe(vob));
			}
		}
	}

	void ErrorReport::CheckVobName(zCVob* vob)
	{
		if (vob->GetVobName().Length() > 0)
		{
			if (vob->GetVobName().Contains(' ') && !vob->GetVobName().Contains("SPELLFX"))
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_NAME_SPACE, vob, vob->GetVobName());
			}
			else
			{
				Stack_PushString(vob->GetVobName());

				static auto callFunc = (intFuncPointer)GetProcAddress(theApp.module, "Utils_IsOnlyLatin");

				if (callFunc() == FALSE)
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_BAD_NAME_SYMBOLS, vob, vob->GetVobName());
				}
			}
		}
	}
}
