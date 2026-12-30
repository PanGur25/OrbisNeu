// Helper figures at the places of the selected mob

namespace GOTHIC_ENGINE {

	struct MobSlots
	{
		void Hide();
		void Remove();

		zCArray<zCVob*> mobInterSlotsVobs;
	};

	extern MobSlots mobSlots;
}
