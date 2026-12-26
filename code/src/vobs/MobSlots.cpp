// Helper vobs which show the places of a mob

namespace GOTHIC_ENGINE {

	void SpacerApp::RemoveMobInterHelpVobs()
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

	void SpacerApp::HideMobInterHelpVobs()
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
