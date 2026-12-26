// The properties of a material as they are saved in a ZEN or in a library. Without the name and the detail object

#pragma once

#include <string>

namespace GOTHIC_ENGINE {

	struct MaterialRecord
	{
		struct Values
		{
			zCOLOR color;
			float smoothAngle;
			zTMat_Group matGroup;
			zTRnd_AlphaBlendFunc alphaFunc;
			float framesPerMs;
			zVEC2 texAniMapDelta;
			zVEC2 defaultMapping;
			zVEC2 texScale;
			int smooth;
			int dontUseLightmaps;
			int texAniMap;
			int lodDontCollapse;
			int noCollDet;
#if ENGINE >= Engine_G2
			int forceOccluder;
			int environmentalMapping;
			float environmentalMappingStrength;
			int ignoreSun;
			zTWaveAniMode waveMode;
			zTFFT waveSpeed;
			float waveMaxAmplitude;
			float waveGridSize;
#endif
			Values() { memset(this, 0, sizeof(Values)); }
		}
		values;

		std::string texture;

		MaterialRecord() {}
		explicit MaterialRecord(zCMaterial* material);

		void WriteTo(zCMaterial* material) const;
		bool operator==(const MaterialRecord& other) const;
	};

	// Without the hook which keeps the textures of a compiled world
	void Material_SetTexture_Engine(zCMaterial* material, zSTRING& name);
}
