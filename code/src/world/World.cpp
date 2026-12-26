// The world: helpers

namespace GOTHIC_ENGINE {

	/*
	//rx_report
	HOOK ivk_zERROR_Init AS(&zERROR::Init, &zERROR::Init_Union);
	void zERROR::Init_Union(zSTRING cmd) {
		THISCALL(ivk_zERROR_Init)(cmd);
		int target = 0;
		this->SetTarget(target | zERR_TARGET_SPY);
		
	}

	//0x0044C8D0 public: int __thiscall zERROR::Report(enum zERROR_TYPE, int, class zSTRING const &, signed char, unsigned int, int, char *, char *)

	zSTRING lastMsg = "";

	HOOK ivk_zERROR_Report AS(&zERROR::Report, &zERROR::Report_Union);
	int zERROR::Report_Union(zERROR_TYPE type, int id, zSTRING const& str_text, signed char levelPrio, unsigned int flag, int line, char* file, char* function) {


		if (str_text != lastMsg)
		{
			cmd << str_text << endl;
			lastMsg = str_text;
		}
		
		//OutFile("zERROR_TYPE: " + str_text, true);

		return 0;
		//return THISCALL(ivk_zERROR_Report)(type, id, str_text, levelPrio, flag, line, file, function);
	}
	
	*/

	#define d(i) (((char *)data)+(i)*size)


//not need?
#if ENGINE == Engine_G1
	//static zCSparseArray<const void*, int>& s_polyVertIndex = *(zCSparseArray<const void*, int>*)(0x8D8798);
#else
	//static zCSparseArray<const void*, int>& s_polyVertIndex = *(zCSparseArray<const void*, int>*)(0x8D8798);
#endif

	

	void insertionsort(void *data, size_t num, size_t size, int(__cdecl *compare)(const void *, const void *), bool falltoqs) {
		constexpr int MAXSIZE = 24;
		char swapplace[MAXSIZE];

		OutFile("Sort: num: " + ToStr (int)num + " size: " + ToStr(int)size, true);

		if (size>MAXSIZE) {
			qsort(data, num, size, compare);
			return;
		}

		int swaps = 0;
		for (int i = 1; i<(int)num; i++) {
			void *lower = d(i);
			for (int j = i - 1; j >= 0; j--) {
				void *upper = lower;
				lower = d(j);
				if ((*compare)(upper, lower) < 0) {
					swaps++;
					memcpy(&swapplace, upper, size);
					memcpy(upper, lower, size);
					memcpy(lower, &swapplace, size);
				}
				else
					j = 0;
			}
			if (falltoqs && swaps > 5 * i + 5) {
				qsort(data, num, size, compare);
				return;
			}
		}

	}


	

	void SpacerApp::RemoveBadLevelCompoVisual()
	{
		zCVob* foundVob = NULL;

		zCArray<zCVob*> resultList;
		zCWorld* world = ogame->GetWorld();

		world->SearchVobListByClass(zCVobLevelCompo::classDef, resultList, 0);

		int countResult = resultList.GetNumInList();

		for (int i = 0; i < countResult; i++)
		{
			auto vob = resultList.GetSafe(i);

			if (vob && vob->visual && (vob->visual->GetVisualName().Contains(".3ds")
				|| vob->visual->GetVisualName().Contains(".3DS")))
			{

				cmd << "zCVobLevelCompo: Set visual NULL for: " << vob->visual->GetVisualName() << endl;

				vob->SetVisual(NULL);

			}
		}

	}

	zCVob* SpacerApp::GetParentVob(zCVob* candidate)
	{
		if (candidate) return candidate;

		zCTree<zCVob>* tree = ogame->GetWorld()->globalVobTree.GetFirstChild();
		while (tree)
		{
			if (tree->GetData() && tree->GetData()->GetVobType() == zVOB_TYPE_LEVEL_COMPONENT)
			{
				return tree->GetData();
			}
			tree = tree->GetNextChild();
		}
		return 0;
	}


	void AddChildsToList(zCTree<zCVob>* node)
	{
		zCVob* vob = node->GetData();


		node = node->GetFirstChild();
		while (node != NULL)
		{
			AddChildsToList(node);
			node = node->GetNextChild();
		}
	}
}
