// Engine hooks: sounds

namespace GOTHIC_ENGINE {

	// Fix sound after saving sound vob
	HOOK ivk_zCVobSound_Archive AS(&zCVobSound::Archive, &zCVobSound::Archive_Hook);
	//void Archive_Hook(zCArchiver &);
	void zCVobSound::Archive_Hook(zCArchiver & arc) {
		THISCALL(ivk_zCVobSound_Archive)(arc);
		if (arc.InProperties())
		{
			this->StopSound();
			this->StartSound(TRUE);
		};
	}


	// Fix sound after loading sound vob
	HOOK ivk_zCVobSound_Unarchive AS(&zCVobSound::Unarchive, &zCVobSound::Unarchive_Hook);
	//void Unarchive_Hook(zCArchiver &);
	void zCVobSound::Unarchive_Hook(zCArchiver & arc) {
		THISCALL(ivk_zCVobSound_Unarchive)(arc);
		if (arc.InProperties())
		{
			this->StopSound();
			this->StartSound(TRUE);
		};
	}

	HOOK ivk_zCVobSound_ProcessZoneList AS(&zCVobSound::ProcessZoneList, &zCVobSound::ProcessZoneList_Union);
	void zCVobSound::ProcessZoneList_Union(zCArraySort<zCZone*> const& zoneList, zCArraySort<zCZone*> const& zoneDeactivateList, zCWorld* homeWorld)
	{
		for (int i = 0; i < zoneList.GetNum(); i++)
		{
			zCVobSound* vobSound = ((zCVobSound*)zoneList[i]);

			if (vobSound)
			{
				if (vobSound->soundAllowedToRun)
				{
					if (vobSound->soundAutoStart)
					{
						vobSound->soundAutoStart = FALSE;
						vobSound->StartSound(TRUE);
					};
					vobSound->DoSoundUpdate(1.0f);
				}
				else {
					if (vobSound->soundIsRunning)
						vobSound->StopSound();
				};
			}

		};

		for (int j = 0; j < zoneDeactivateList.GetNum(); j++) {
			zCVobSound* vobSound = (zCVobSound*)zoneDeactivateList[j];

			if (vobSound)
			{
				vobSound->StopSound();
			}
		};
	}
}
