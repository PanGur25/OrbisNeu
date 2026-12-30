// Movers and triggers: the keys of a mover, who triggers whom, sending of events

namespace GOTHIC_ENGINE {

	class TriggerEditor
	{
	public:
		// the selected vob, by its kinds
		zCMover* moverVob = NULL;
		zCTrigger* triggerVob = NULL;
		zCTriggerBase* triggerBaseVob = NULL;

		int m_kf_pos = 0; // the key of the mover
		zCVob* event_sourcevob = NULL;

		zCList<zCVob> sourceVobList; // who triggers the selected vob
		zCList<zCVob> targetVobList; // whom it triggers

		void TriggerLoop();
		void SetMover();

		void SetToKeyPos();
		void SetCurrentKey(int key);
		void SetTriggerToKey(int key);
		void OnAddMoverKey(int mode);
		void OnKeyRemove();
		void RemoveAllMoverKeysWithSavePosition();
		void RemoveAllMoverKeysWithSetZero();

		void SendTrigger(int actionIndex);
		void CollectTargetListTrigger();
		void RemoveTargetListTrigger();
		void CollectSourcerTriggerList();

	private:
		void Trigger_DrawKey(int key, zVEC3 pos);
	};

	extern TriggerEditor triggerEditor;
}
