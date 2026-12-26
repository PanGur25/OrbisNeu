// Functions for the interface. List of NPC to place

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_Spawn_ClearList()
		{
			theApp.ClearRespList();

			
			ogame->GetWorldTimer()->GetTime(theApp.spawnHour, theApp.spawnMinute);

#if ENGINE == Engine_G2A
			zCSkyControler_Outdoor* skyCtrl = dynamic_cast<zCSkyControler_Outdoor*>(ogame->GetWorld()->GetActiveSkyControler());

			if (skyCtrl && theApp.IsDx11Active())
			{
				if (skyCtrl->rainFX.outdoorRainFXWeight == 0)
				{
					skyCtrl->m_bDontRain = TRUE;
				}
			}
#endif
			
		}

		__declspec(dllexport) void Extern_Spawn_AddInList()
		{
			CString funcName = Stack_PeekString();
			theApp.AddRespListFunc(funcName);
		}

		__declspec(dllexport) void Extern_Spawn_Collect()
		{
			theApp.CollectRestList();

			ogame->GetWorldTimer()->SetTime(theApp.spawnHour, theApp.spawnMinute);

		}

		__declspec(dllexport) void Extern_Spawn_ClearFuncList()
		{
			theApp.ClearSpawnFuncList();
		}

		__declspec(dllexport) void Extern_Spawn_SetRadius(int radius)
		{
			zClamp(radius, 2000, 25000);

			theApp.showRespawnOnVobsRadius = radius;

		}
	}
}
