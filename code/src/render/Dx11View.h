// What the editor draws in another way with the DX11 renderer

namespace GOTHIC_ENGINE {

	struct Dx11View
	{
		bool IsActive();
		void AddAmbientLight();
		void RemoveAmbientLight();
		void RenderSelectedVobBbox();
		void RenderBbox(zCVob* vob);
		void RenderPivot(zCVob* vob);

		zCVobLight* pLightDx11 = NULL;
		bool pickedVobBBoxMode = false;
	};

	extern Dx11View dx11View;
}
