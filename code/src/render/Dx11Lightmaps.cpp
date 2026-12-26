// Pixels of light maps with the DirectX 11 renderer
//
// The renderer takes the pixels of a texture, but can't give them back: whoever reads a texture gets a piece
// of memory with garbage. The engine reads light maps twice: when it joins the small ones into big ones after
// the light was compiled, and when it saves the world. So the editor keeps a copy of their pixels and gives it
// to the engine. Light maps are the textures without a name; the ones from files always have it.

#include <unordered_map>
#include <vector>

namespace GOTHIC_ENGINE {

	struct LightmapPixels
	{
		zTRnd_TextureFormat format;
		int width;
		int height;
		int pitch;                 // bytes in a row, with the reserve at its end
		std::vector<BYTE> bytes;
		void* locked;              // the buffer of the renderer, which the engine is filling now
	};

	static std::unordered_map<zCTex_D3D*, LightmapPixels> lightmapPixels;

	static bool IsLightmap(zCTex_D3D* texture)
	{
		return theApp.IsDx11Active() && texture->GetObjectName().Length() == 0;
	}

	static bool IsCompressed(zTRnd_TextureFormat format)
	{
		return format >= zRND_TEX_FORMAT_DXT1 && format <= zRND_TEX_FORMAT_DXT5;
	}

	static int CountBytes(const zCTextureInfo& info, int pitch)
	{
		if (!IsCompressed(info.texFormat)) return pitch * info.sizeY;

		// blocks of 4 x 4 pixels, 8 bytes in DXT1 and 16 in the others
		int blocks = ((info.sizeX + 3) / 4) * ((info.sizeY + 3) / 4);
		return blocks * (info.texFormat == zRND_TEX_FORMAT_DXT1 ? 8 : 16);
	}

	// The copy, if it was made and the texture has not been changed to another one since
	static LightmapPixels* FindPixels(zCTex_D3D* texture)
	{
		auto found = lightmapPixels.find(texture);
		if (found == lightmapPixels.end()) return nullptr;

		LightmapPixels& pixels = found->second;
		const zCTextureInfo& info = texture->xtex_texinfo;
		bool isSame = pixels.format == info.texFormat && pixels.width == info.sizeX && pixels.height == info.sizeY;

		return isSame && !pixels.bytes.empty() ? &pixels : nullptr;
	}

	void ForgetLightmapPixels(zCTex_D3D* texture)
	{
		if (IsLightmap(texture)) lightmapPixels.erase(texture);
	}

	// zCTexture has two parents, and the engine calls these three functions with the second one, which lies
	// in the middle of the object

	int __fastcall GetTextureBuffer_Union(zCTextureExchange*, void*, int, void*&, int&);
	CInvoke <int(__thiscall*) (zCTextureExchange*, int, void*&, int&)> Ivk_GetTextureBuffer(MultiZenDef(0x0071C0B0, 0x00758510, 0, 0x006547F0), GetTextureBuffer_Union, IVK_AUTO);
	int __fastcall GetTextureBuffer_Union(zCTextureExchange* exchange, void* vt, int mipMap, void*& buffer, int& pitch)
	{
		zCTex_D3D* texture = static_cast<zCTex_D3D*>(exchange);
		int result = Ivk_GetTextureBuffer(exchange, mipMap, buffer, pitch);

		if (!result || !buffer || mipMap != 0 || !IsLightmap(texture)) return result;

		LightmapPixels* old = FindPixels(texture);

		if (old && old->pitch == pitch)
		{
			memcpy(buffer, old->bytes.data(), old->bytes.size());
			old->locked = buffer;
			return result;
		}

		const zCTextureInfo& info = texture->xtex_texinfo;
		lightmapPixels[texture] = { info.texFormat, info.sizeX, info.sizeY, pitch, {}, buffer };
		return result;
	}

	int __fastcall UnlockTexture_Union(zCTextureExchange*);
	CInvoke <int(__thiscall*) (zCTextureExchange*)> Ivk_UnlockTexture(MultiZenDef(0x0071B3A0, 0x007576E0, 0, 0x00653AF0), UnlockTexture_Union, IVK_AUTO);
	int __fastcall UnlockTexture_Union(zCTextureExchange* exchange)
	{
		zCTex_D3D* texture = static_cast<zCTex_D3D*>(exchange);

		if (IsLightmap(texture))
		{
			auto found = lightmapPixels.find(texture);

			// the buffer is ready now and will be deleted by the renderer
			if (found != lightmapPixels.end() && found->second.locked)
			{
				LightmapPixels& pixels = found->second;
				BYTE* buffer = (BYTE*)pixels.locked;
				pixels.bytes.assign(buffer, buffer + CountBytes(texture->xtex_texinfo, pixels.pitch));
				pixels.locked = nullptr;
			}
		}

		return Ivk_UnlockTexture(exchange);
	}

	int __fastcall CopyTextureDataTo_Union(zCTextureExchange*, void*, int, void*, int);
	CInvoke <int(__thiscall*) (zCTextureExchange*, int, void*, int)> Ivk_CopyTextureDataTo(MultiZenDef(0x0071B950, 0x00757CB0, 0, 0x006540A0), CopyTextureDataTo_Union, IVK_AUTO);
	int __fastcall CopyTextureDataTo_Union(zCTextureExchange* exchange, void* vt, int mipMap, void* target, int pitch)
	{
		zCTex_D3D* texture = static_cast<zCTex_D3D*>(exchange);
		LightmapPixels* pixels = mipMap == 0 && target && IsLightmap(texture) ? FindPixels(texture) : nullptr;

		if (!pixels) return Ivk_CopyTextureDataTo(exchange, mipMap, target, pitch);

		if (IsCompressed(pixels->format))
		{
			memcpy(target, pixels->bytes.data(), pixels->bytes.size());
			return TRUE;
		}

		int row = pixels->pitch < pitch ? pixels->pitch : pitch;

		for (int y = 0; y < pixels->height; y++)
		{
			memcpy((BYTE*)target + y * pitch, pixels->bytes.data() + y * pixels->pitch, row);
		}

		// The renderer is not asked at all: it would take the garbage back as the new pixels
		return TRUE;
	}
}
