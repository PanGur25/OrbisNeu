// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
	// Add your code here . . .


	void AB_NoGrass::AppendFromFile()
	{
		static std::ifstream file;

		file.open("./system/OrbisNeu_HideList.txt");

		std::string s;
		int count = 0;

		if (file.is_open())
		{

			while (std::getline(file, s))
			{
				zSTRING str = zSTRING(s.c_str()).Upper();


				

				
				str.TrimRight(' ');
				str.TrimLeft(' ');

				if (str.Length() == 0 || str == " ")
				{
					continue;
				}
				count++;
				//cmd << "\"" << str << "\"" << endl;

				grassList.Insert(str);
			}

			cmd << "Loaded " << count << " custom model names for NoGrass hiding" << endl;

			file.close();


		}
	}

	void AB_NoGrass::Init()
	{

		PlantModels::Fill(grassList, bushList);
		hiddenAmount = 0;
		bariCenter = zVEC3(0, 0, 0);
		percentGrass = 100;
		percentBush = 100;
		hideBush = true;
		hideGrass = true;
		hideActive = false;


		AppendFromFile();
	}


	void AB_NoGrass::SetPercentFromSettings(bool forceUpdate)
	{

		//cmd << "SetPercentFromSettings" << endl;
		
		bool flagUpdate = false;

		if (forceUpdate)
		{
			flagUpdate = true;
		}

		if (flagUpdate)
		{
			UpdateSettings();
		}

	}

	void AB_NoGrass::Loop()
	{


		//SetPercentFromSettings();

		return;
		/*
		if (zKeyPressed(KEY_F1)) {
		INP_CLR;

		RestoreObjects();
		CollectVobsFromLocation();

		}

		if (zKeyPressed(KEY_F2)) {
		INP_CLR;

		RestoreObjects();

		}
		*/

		
		PrintDebug("Filtered list: " + Z filteredList.GetNum());
		PrintDebug("GrassList: " + Z hiddenAmount);
		PrintDebug("HiddenList: " + Z hiddenList.GetNum());
		PrintDebug("GrassHide: " + Z percentGrass + "%");
		PrintDebug("BushHide: " + Z percentBush + "%");


	}
}