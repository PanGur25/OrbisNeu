// Vobs of the editor itself: the preview of a model and the mark on the floor

namespace GOTHIC_ENGINE {

	struct HelperVobs
	{
		void Reset();

		zCVob* currentVobRender = NULL;
		zCVob* currenItemRender = NULL;
		zCVob* floorVob = NULL;
	};

	extern HelperVobs helperVobs;
}
