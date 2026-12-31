// Functions for the interface. The program itself: messages, sound, mouse, play mode

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) int SpacerIsActive = 1;

		__declspec(dllexport) void Extern_PrintRed() {

			CString str = Stack_PeekString();

			print.PrintRed(str);
		}

		__declspec(dllexport) void Extern_PrintGreen() {

			CString str = Stack_PeekString();

			print.PrintGreen(str);
		}

		__declspec(dllexport) void Extern_PlayHero() {
			
			Play.Start(PLAY_FROM_START);
		}

		__declspec(dllexport) void Extern_PlayFromCamera() {

			Play.Start(PLAY_FROM_CAMERA);
		}

		__declspec(dllexport) void Extern_BlockMouse(bool disabled) {

			if (disabled)
			{
				theApp.BlockMouseClick(1000 * 3600);
			}
			else
			{
				theApp.BlockMouseClick(0);
			}
		}

		__declspec(dllexport) void Extern_Exit() {

			Play.Stop(); // the game changes some settings
			theApp.isExit = true;
			theApp.options.Save();
			theApp.restorator.Reset();
			gameMan->ExitGame();
		}

		__declspec(dllexport) void Extern_PlaySound() {

			CString name = Stack_PeekString().Upper();
			PlaySoundGame(ToStr name);
		}

		__declspec(dllexport) void Extern_PlayMusic() {

			CString name = Stack_PeekString().Upper();
			theApp.PlayMusic(ToStr name);
		}

		__declspec(dllexport) void Extern_StopAllSounds() {

			if (zsound) zsound->StopAllSounds();
		}

		__declspec(dllexport) void Extern_ClearMouseClick() {

			//print.PrintRed("Click");
			zinput->ClearKey(MOUSE_LEFT);
			ClearLMB();
		}

		__declspec(dllexport) void Extern_ToggleMusic(int mod) {

			ToggleMusic(mod);
		}

		__declspec(dllexport) int Extern_IsGameModActive()
		{
			return (int)theApp.g_bIsPlayingGame;
		}

		// Gothic 1 and the Sequel have the same features: no wind, no vobFarClipZScale, but levels of detail of the world
		__declspec(dllexport) int Extern_IsGothic_2()
		{
			return ENGINE >= Engine_G2;
		}

		__declspec(dllexport) int Extern_Union_FileExists()
		{
			CString visualName = Stack_PeekString();

			return (int)(Union_FileExists(visualName));
		}
	}
}
