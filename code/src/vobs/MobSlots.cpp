// Helper vobs which show the places of a mob

namespace GOTHIC_ENGINE {

	MobSlots mobSlots;

	void MobSlots::Remove()
	{

		for (int i = 0; i < mobInterSlotsVobs.GetNumInList(); i++)
		{
			auto pVob = mobInterSlotsVobs.GetSafe(i);

			if (pVob)
			{
				pVob->RemoveVobFromWorld();
				zRELEASE(pVob);
			}
		}
		

		mobInterSlotsVobs.DeleteList();
	}

	void MobSlots::Hide()
	{
		for (int i = 0; i < mobInterSlotsVobs.GetNumInList(); i++)
		{
			auto pVob = mobInterSlotsVobs.GetSafe(i);

			if (pVob)
			{
				pVob->SetPositionWorld(zVEC3(0, 0, 0));
				pVob->SetShowVisual(FALSE);
			}
		}
	}
}
