// Engine hooks: textures
//
// The engine keeps every texture of the video memory in a table of a fixed size: 10000 records in Gothic 1
// and the Sequel, 16384 in Gothic 2. The textures of light maps are locked in the memory, and the destructor
// releases nothing for a locked texture: its record keeps pointing to the deleted object, and its surface is
// lost. Every compiling of the light leaves thousands of such records. When the table is full, the engine
// clears all the records, touches a deleted texture and crashes. With the DirectX 11 renderer it looks like
// a fault of the renderer, but the usual one crashes in the same place.

namespace GOTHIC_ENGINE {

	void __fastcall DeleteTexture_Union(zCTex_D3D* texture);

	CInvoke <void(__thiscall*) (zCTex_D3D*)> Ivk_DeleteTexture(MultiZenDef(0x0071B1E0, 0x00757500, 0, 0x00653930), DeleteTexture_Union, IVK_AUTO);

	void __fastcall DeleteTexture_Union(zCTex_D3D* texture)
	{
		ForgetLightmapPixels(texture);

		// without a surface there is no record in the table
		if (texture->cacheOutLock && texture->xtex_pddtex[0])
		{
			texture->ReleaseData();
		}

		Ivk_DeleteTexture(texture);
	}
}
