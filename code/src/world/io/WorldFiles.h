// Opening, merging and saving of worlds

namespace GOTHIC_ENGINE {

	struct WorldFiles
	{
		void Reset()
		{
			isMerged = false;
			isMesh = false;
			levelReady = false;
			treeIsReady = false;
			showAfterWorldCompileMessage = false;
			useSortPolys = true;
		}

		void LoadWorld(zSTRING worldName, int type, bool useMacros=false);
		void LoadMesh(zSTRING worldName);
		void MergeMesh(CString worldName);
		void MergeZen(zSTRING worldName, bool isMacro=false);
		void WorldPreLoad();
		void WorldAfterLoad();
		void OnLevelReady();
		void SaveWorld(zSTRING worldName, int type, int polysSort, bool quiet = false); // quiet: no window with the progress
		void QuickSave();
		void SaveFile(zSTRING worldName, int type);
		void HandleWorldBeforeSave();
		void HandleWorldAfterSave();
		void HandleUpperCase();
		void RemoveBadLevelCompoVisual();
		void ExportWorldMesh(zSTRING worldName);
		void SaveVobTree(zSTRING path);
		void OpenVobTree(zSTRING path, bool globalInsert, bool insertNearCamera);

		bool isMesh = false;
		bool isMerged = false;
		bool isMergingMeshNow = false;
		bool isLoadingMeshNow = false;
		bool levelReady = false;
		bool treeIsReady = false;
		bool firstZenLoad = false;
		bool showAfterWorldCompileMessage = false;
		bool useSortPolys = false;
		bool bDebugSpacerLoadMesh = false;
		CString openedWorld; // the file which has been opened or saved last
	};

	extern WorldFiles worldFiles;
}
