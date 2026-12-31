#pragma once

// Models of grass and bushes: they can be hidden, and the grass tool begins with one of them
namespace GOTHIC_ENGINE {

	namespace PlantModels
	{
#if ENGINE <= Engine_G1A
		const char* const USUAL = "OW_LOB_BUSH_V4.3DS"; // the plant which the worlds of Gothic 1 and the Sequel have most of
#else
		const char* const USUAL = "NW_NATURE_GRASSGROUP_01.3DS";
#endif
		void Fill(zCArray<zSTRING>& grass, zCArray<zSTRING>& bushes);
		bool IsBush(const zSTRING& name, zCArray<zSTRING>& bushes);
	}
}
