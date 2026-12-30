// Functions for the interface. Triggers and movers

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_CollectTriggerSources() {

			triggerEditor.CollectSourcerTriggerList();
		}

		__declspec(dllexport) void Extern_SetToKeyPos(int key) {
			triggerEditor.SetCurrentKey(key);
			triggerEditor.SetToKeyPos();
		}

		__declspec(dllexport) void Extern_OnKeyRemove() {
			triggerEditor.OnKeyRemove();
		}

		__declspec(dllexport) void Extern_RemoveAllMoverKeysWithSavePosition() {
			triggerEditor.RemoveAllMoverKeysWithSavePosition();
		}

		__declspec(dllexport) void Extern_RemoveAllMoverKeysWithSetZero() {
			triggerEditor.RemoveAllMoverKeysWithSetZero();
		}

		__declspec(dllexport) void Extern_OnAddKey(int mode) {
			return triggerEditor.OnAddMoverKey(mode);
		}

		__declspec(dllexport) void Extern_SetCollTrigger(int type, int value) {

			if (triggerEditor.moverVob)
			{
				if (type == 0)
				{
					triggerEditor.moverVob->SetCollDetDyn(value);
				}

				if (type == 1)
				{
					triggerEditor.moverVob->SetCollDetStat(value);
				}
			}
			else if (triggerEditor.triggerVob)
			{
				if (type == 0)
				{
					triggerEditor.triggerVob->SetCollDetDyn(value);
				}

				if (type == 1)
				{
					triggerEditor.triggerVob->SetCollDetStat(value);
				}
			}
			else if (triggerEditor.triggerBaseVob)
			{
				if (type == 0)
				{
					triggerEditor.triggerBaseVob->SetCollDetDyn(value);
				}

				if (type == 1)
				{
					triggerEditor.triggerBaseVob->SetCollDetStat(value);
				}
			}
		}

		__declspec(dllexport) void Extern_SendTrigger(int index) {
			triggerEditor.SendTrigger(index);
		}

		__declspec(dllexport) void Extern_SetMoverToKey() {
			
			int index = Stack_PeekInt();

			triggerEditor.SetTriggerToKey(index);
		}

		__declspec(dllexport) int Extern_GetCurrentKey() {

			if (triggerEditor.moverVob)
			{
				return triggerEditor.moverVob->GetActKeyframe();
			}
			else
			{
				return 0;
			}
		}

		__declspec(dllexport) int Extern_GetMaxKey() {

			if (triggerEditor.moverVob)
			{
				return triggerEditor.moverVob->keyframeList.GetNumInList();
			}
			return 0;
		}
	}
}
