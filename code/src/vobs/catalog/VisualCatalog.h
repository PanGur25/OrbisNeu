// The catalogue of models and the comparison of worlds

namespace GOTHIC_ENGINE {

	struct VisualCatalog
	{
		void Reset()
		{
			compareDynList.DeleteList();
			compareVobsAll.DeleteList();
			compareCatalogVisualsMap.clear();
		}

		int IsVisualInVDF(CString visualName, CString vdfName);
		void GenerateLocationReport(CString path);

		zCArray<zCVob*> compareDynList;
		zCArray<zCVob*> compareVobsAll;
		std::map<std::string, int> compareCatalogVisualsMap;
	};

	extern VisualCatalog visualCatalog;
}
