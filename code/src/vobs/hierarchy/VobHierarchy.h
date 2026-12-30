// The tree of vobs: parents, copying of branches

namespace GOTHIC_ENGINE {

	struct VobHierarchy
	{
		void Reset()
		{
			globalParent = NULL;
			vobToCopy = NULL;
			treeToCopy = NULL;
		}

		zCVob* GetParentVob(zCVob * candidate);
		void MakeGlobalParent(zCVob* pVob);
		void Extern_RemoveAsParent(zCVob* pVob);
		void CleanGlobalParent();
		void BuildTree();

		zCVob* globalParent = NULL;
		bool isVobParentChange = false;
		zCVob* vobToCopy = NULL;
		zCTree<zCVob>* treeToCopy = NULL;
	};

	extern VobHierarchy vobHierarchy;
}
