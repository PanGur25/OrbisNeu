// Lists of the interface: items, effects, models, sounds

namespace GOTHIC_ENGINE {

	struct ObjectLists
	{
		void CreateItemsList();
		void CreatePFXList();
		void CreateMobNameList();
		void CreateVisualsList();
		void CreateSoundList();
		void CreateCameraPresetsList();
		void RebuiltWaypoints();

		zCArray<zSTRING> modelsStrVDF;
		zCArray<zSTRING> modelsStrWORK;
		zCObjPresetLib presetsLib;
	};

	extern ObjectLists objectLists;
}
