// The selected light, its presets and the sphere of its radius

namespace GOTHIC_ENGINE {

	struct LightEditor
	{
		int GetLightPresetIdx(const char* presetName);
		void UpdateLightPresetData(zCVobLightData& lightData);
		void UpdateLightPresetView(zCVobLightData& lightData);

		zCVobLight* vobLightSelected = NULL;
		zCMesh* s_pLightSphereMesh = NULL;

		struct
		{
			// draw sphere mod
			eSphereDrawMode sphereDrawMode = DRAW_NONE;

			// wire color
			zCOLOR sphereWireColor = zCOLOR(170, 170, 170, 255);

			// show radius as text
			BOOL bDrawRadiusValue = TRUE;

			// use tilt of a sphere
			BOOL bUseSphereTrafo = TRUE;

			// string format for output radius as text
			string radiusTextFmt = "R: %s";

		} lightSphereSettings;
	};

	extern LightEditor lightEditor;
}
