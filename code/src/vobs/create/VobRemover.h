// Removing of vobs

namespace GOTHIC_ENGINE {

	struct VobRemover
	{
		void RemoveVob(zCVob* pVob, bool useSelect=true);
		void RemoveAllChilds(zCVob* pVob);
		void OnRemoveVob(zCVob * vob);

		bool groupVobRemoval = false;
		int groupVobRemovalCount = 0;
	};

	extern VobRemover vobRemover;
}
