// The properties of a material as they are saved in a ZEN or in a library

namespace GOTHIC_ENGINE {

	MaterialRecord::MaterialRecord(zCMaterial* material)
	{
		texture = material->texture ? material->texture->GetObjectName().ToChar() : "";

		values.color = material->color;
		values.smoothAngle = material->smoothAngle;
		values.matGroup = material->matGroup;
		values.alphaFunc = material->rndAlphaBlendFunc;
		values.framesPerMs = material->texAniCtrl.aniFPS;
		values.texAniMapDelta = material->texAniMapDelta;
		values.defaultMapping = material->default_mapping;
		values.texScale = material->texScale;
		values.smooth = material->smooth;
		values.dontUseLightmaps = material->dontUseLightmaps;
		values.texAniMap = material->texAniMap;
		values.lodDontCollapse = material->lodDontCollapse;
		values.noCollDet = material->noCollDet;
#if ENGINE >= Engine_G2
		values.forceOccluder = material->forceOccluder;
		values.environmentalMapping = material->m_bEnvironmentalMapping;
		values.environmentalMappingStrength = material->m_bEnvironmentalMappingStrength;
		values.ignoreSun = material->m_bIgnoreSun;
		values.waveMode = material->m_enuWaveMode;
		values.waveSpeed = material->m_enuWaveSpeed;
		values.waveMaxAmplitude = material->m_fWaveMaxAmplitude;
		values.waveGridSize = material->m_fWaveGridSize;
#endif
	}

	void MaterialRecord::WriteTo(zCMaterial* material) const
	{
		zSTRING textureName = texture.c_str();

		if (texture.empty()) material->SetTexture((zCTexture*)NULL);
		else Material_SetTexture_Engine(material, textureName);

		material->color = values.color;
		material->smoothAngle = values.smoothAngle;
		material->matGroup = values.matGroup;
		material->rndAlphaBlendFunc = values.alphaFunc;
		material->texAniCtrl.aniFPS = values.framesPerMs;
		material->texAniMapDelta = values.texAniMapDelta;
		material->default_mapping = values.defaultMapping;
		material->texScale = values.texScale;
		material->smooth = values.smooth;
		material->dontUseLightmaps = values.dontUseLightmaps;
		material->texAniMap = values.texAniMap;
		material->lodDontCollapse = values.lodDontCollapse;
		material->noCollDet = values.noCollDet;
#if ENGINE >= Engine_G2
		material->forceOccluder = values.forceOccluder;
		material->m_bEnvironmentalMapping = values.environmentalMapping;
		material->m_bEnvironmentalMappingStrength = values.environmentalMappingStrength;
		material->m_bIgnoreSun = values.ignoreSun;
		material->m_enuWaveMode = values.waveMode;
		material->m_enuWaveSpeed = values.waveSpeed;
		material->m_fWaveMaxAmplitude = values.waveMaxAmplitude;
		material->m_fWaveGridSize = values.waveGridSize;
#endif
	}

	bool MaterialRecord::operator==(const MaterialRecord& other) const
	{
		return texture == other.texture && memcmp(&values, &other.values, sizeof(Values)) == 0;
	}
}
