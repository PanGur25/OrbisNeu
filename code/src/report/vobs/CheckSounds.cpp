// Error report, vobs: sounds

namespace GOTHIC_ENGINE {

	void ErrorReport::CheckVobSound(zCVob* vob)
	{
		auto pSoundDayTime = vob->CastTo<zCVobSoundDaytime>();

		if (auto pSound = vob->CastTo<zCVobSound>())
		{
			if (pSound->soundName.IsEmpty())
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_SOUNDNAME, vob, pSound->GetVobName());
			}
			else
			{
				if (!parserSoundFX->GetSymbol(pSound->soundName))
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_SOUNDNAME_NOINST, vob, pSound->soundName);
				}
			}
		}

		if (pSoundDayTime)
		{
			if (pSoundDayTime->soundStartTime > pSoundDayTime->soundEndTime)
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_SOUNDNAMEDAYTIME_WRONGTIME, vob, pSoundDayTime->GetObjectName());
			}

			if (pSoundDayTime->soundStartTime == 0 && pSoundDayTime->soundEndTime == 0)
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_SOUNDNAMEDAYTIME_NOTIME, vob, pSoundDayTime->GetObjectName());
			}

			if (pSoundDayTime->soundName2.Length() > 0 && !parserSoundFX->GetSymbol(pSoundDayTime->soundName2))
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_SOUNDNAMEDAYTIME_NOINST, vob, pSoundDayTime->soundName2);
			}
		}
	}
}
