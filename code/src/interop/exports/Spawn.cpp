// Functions for the interface. List of NPC to place

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_Spawn_ClearList()
		{
			respawnView.Clear();

			
			respawnView.RememberTime();

#if ENGINE == Engine_G2A
			zCSkyControler_Outdoor* skyCtrl = dynamic_cast<zCSkyControler_Outdoor*>(ogame->GetWorld()->GetActiveSkyControler());

			if (skyCtrl && dx11View.IsActive())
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
			respawnView.AddFunction(funcName);
		}

		__declspec(dllexport) void Extern_Spawn_Collect()
		{
			respawnView.Collect();

			respawnView.ReturnTime();

		}

		__declspec(dllexport) void Extern_Spawn_ClearFuncList()
		{
			respawnView.ClearFunctions();
		}

		__declspec(dllexport) void Extern_Spawn_SetRadius(int radius)
		{
			zClamp(radius, (int)RespawnView::MIN_RADIUS, (int)RespawnView::MAX_RADIUS);

			respawnView.radius = radius;

		}
	}
}
