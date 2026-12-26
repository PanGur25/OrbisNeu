// Functions for the interface. Triggers and movers

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_CollectTriggerSources() {

			theApp.CollectSourcerTriggerList();
		}

		__declspec(dllexport) void Extern_SetToKeyPos(int key) {
			theApp.SetCurrentKey(key);
			theApp.SetToKeyPos();
		}

		__declspec(dllexport) void Extern_OnKeyRemove() {
			theApp.OnKeyRemove();
		}

		__declspec(dllexport) void Extern_RemoveAllMoverKeysWithSavePosition() {
			theApp.RemoveAllMoverKeysWithSavePosition();
		}

		__declspec(dllexport) void Extern_RemoveAllMoverKeysWithSetZero() {
			theApp.RemoveAllMoverKeysWithSetZero();
		}

		__declspec(dllexport) void Extern_OnAddKey(int mode) {
			return theApp.OnAddMoverKey(mode);
		}

		__declspec(dllexport) void Extern_SetCollTrigger(int type, int value) {

			if (theApp.moverVob)
			{
				if (type == 0)
				{
					theApp.moverVob->SetCollDetDyn(value);
				}

				if (type == 1)
				{
					theApp.moverVob->SetCollDetStat(value);
				}
			}
			else if (theApp.triggerVob)
			{
				if (type == 0)
				{
					theApp.triggerVob->SetCollDetDyn(value);
				}

				if (type == 1)
				{
					theApp.triggerVob->SetCollDetStat(value);
				}
			}
			else if (theApp.triggerBaseVob)
			{
				if (type == 0)
				{
					theApp.triggerBaseVob->SetCollDetDyn(value);
				}

				if (type == 1)
				{
					theApp.triggerBaseVob->SetCollDetStat(value);
				}
			}
		}

		__declspec(dllexport) void Extern_SendTrigger(int index) {
			theApp.SendTrigger(index);
		}

		__declspec(dllexport) void Extern_SetMoverToKey() {
			
			int index = Stack_PeekInt();

			theApp.SetTriggerToKey(index);
		}

		__declspec(dllexport) int Extern_GetCurrentKey() {

			if (theApp.moverVob)
			{
				return theApp.moverVob->GetActKeyframe();
			}
			else
			{
				return 0;
			}
		}

		__declspec(dllexport) int Extern_GetMaxKey() {

			if (theApp.moverVob)
			{
				return theApp.moverVob->keyframeList.GetNumInList();
			}
			return 0;
		}
	}
}
