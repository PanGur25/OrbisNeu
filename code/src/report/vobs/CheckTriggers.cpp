// Error report, vobs: triggers and their targets

namespace GOTHIC_ENGINE {

	void ErrorReport::CheckVobTarget(zCVob* vob)
	{
		if (vob->CastTo<zCTrigger>() || vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>())
		{
			if (vob->GetVobName().IsEmpty())
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_EMPTY_NAME, vob, vob->_GetClassDef()->className);
			}
		}

		if (vob->_GetClassDef() == oCZoneMusic::classDef
			|| vob->_GetClassDef() == zCVobSound::classDef
			|| vob->_GetClassDef() == zCZoneZFog::classDef)
		{
			if (vob->bbox3D.GetMinExtent() < 1)
			{
				AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_BBOX_AREA_WRONG_SIZE, vob, "");
			}
		}

		if (auto zTriggerBase = vob->CastTo<zCTriggerBase>())
		{
			auto triggerTarget = zTriggerBase->triggerTarget;

			if (triggerTarget.Length() > 0)
			{
				if (!FindVobByName(triggerTarget))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_BAD_TRIGGER, vob, triggerTarget);
				}
			}
		}
	}

	void ErrorReport::CheckTriggerFields(zCVob* vob)
	{
		if (auto pTrigScript = vob->CastTo<oCTriggerScript>())
		{
			auto funcName = pTrigScript->scriptFunc;

			if (funcName.Length() > 0 && parser->GetIndex(funcName) == -1)
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_TRIGGER_SCRIPT_FUNC, vob, funcName);
			}
		}

		if (auto pTriggerLevelChange = vob->CastTo<oCTriggerChangeLevel>())
		{
			if (pTriggerLevelChange->levelName.Contains(" "))
			{
				AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CHANGELEVEL_SPACE, vob, vob->GetVobName());
			}
		}
	}
}
