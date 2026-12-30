// Unsaved changes of the world and the reminder about them

namespace GOTHIC_ENGINE {

	WorldChanges worldChanges;

	void WorldChanges::Set(bool value)
	{
		madeAfterAutoSave = value;
		if (value) history.OnWorldChange();

		if (made == value)
		{
			return;
		}

		made = value;

		if (value)
		{
			PrintInfoWinMessage(GetLang("COMMON_CHANGES_WERE_MADE"), "#FF0000");
		}
	}

	void WorldChanges::RemindLoop()
	{
		if (mainTimer[TIMER_ID_CHECK_NOSAVE_TIME].Await(1000))
		{
			if (theApp.options.GetIntVal("warnLastSaveMsg") && made)
			{


				timeNotSaved += 1;

				int INTERVAL_MINUTES = theApp.options.GetIntVal("remindSaveTime");
				zClamp(INTERVAL_MINUTES, 1, 60);

				const int TICKS_PER_MINUTE = 60;

				if (timeNotSaved % (INTERVAL_MINUTES * TICKS_PER_MINUTE) == 0)
				{

					//cmd << "###############" << endl;

					auto textOriginal = GetLang("MSG_NOT_SAVED_WARN");
					int minutes = timeNotSaved / TICKS_PER_MINUTE;

					std::string textInsert = textOriginal.ToChar();

					size_t pos = textInsert.find("{0}");
					if (pos != std::string::npos) {
						textInsert.replace(pos, 3, std::to_string(minutes));
					}

					CString textFinal = textInsert.c_str();

					print.PrintRed(textFinal, 10);
					PrintInfoWinMessage(textFinal);
				}
			}
		}
	}
}
