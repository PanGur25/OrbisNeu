// See TextureHoles.h

namespace GOTHIC_ENGINE {

	TextureHoles textureHoles;

	static const int EMPTY_ALPHA = 64; // of 255: what is fainter is not seen

	// The numbers of the formats in the file
	enum
	{
		TEX_BGRA8, TEX_RGBA8, TEX_ABGR8, TEX_ARGB8,
		TEX_ARGB4 = 6, TEX_ARGB1555,
		TEX_DXT1 = 10, TEX_DXT2, TEX_DXT3, TEX_DXT4, TEX_DXT5
	};

	static int GetBitsPerPixel(int format)
	{
		if (format <= TEX_ARGB8) return 32;
		if (format == TEX_ARGB4 || format == TEX_ARGB1555) return 16;
		if (format == TEX_DXT1) return 4;

		return format >= TEX_DXT2 && format <= TEX_DXT5 ? 8 : 0;
	}

	// The alpha of one pixel in a block of 4x4
	static int GetBlockAlpha(const unsigned char* block, int format, int pixel)
	{
		if (format == TEX_DXT1)
		{
			const unsigned short first = *(const unsigned short*)block, second = *(const unsigned short*)(block + 2);
			const int index = *(const unsigned int*)(block + 4) >> pixel * 2 & 3;

			return first <= second && index == 3 ? 0 : 255;
		}

		if (format == TEX_DXT2 || format == TEX_DXT3) return (block[pixel / 2] >> pixel % 2 * 4 & 15) * 17;

		const int first = block[0], second = block[1];
		const unsigned __int64 bits = *(const unsigned __int64*)block >> 16;
		const int index = (int)(bits >> pixel * 3 & 7);

		if (index < 2) return index ? second : first;
		if (first > second) return ((8 - index) * first + (index - 1) * second) / 7;
		if (index > 5) return index == 6 ? 0 : 255;

		return ((6 - index) * first + (index - 1) * second) / 5;
	}

	static int GetPixelAlpha(const unsigned char* pixel, int format)
	{
		switch (format)
		{
		case TEX_BGRA8:
		case TEX_RGBA8: return pixel[0]; // the names go from the highest byte
		case TEX_ABGR8:
		case TEX_ARGB8: return pixel[3];
		case TEX_ARGB4: return (pixel[1] >> 4) * 17;
		default: return pixel[1] & 128 ? 255 : 0;
		}
	}

	void TextureHoles::Read(zFILE* file, Mask& mask)
	{
		int header[9]; // the mark, the version, the format, the width, the height, the number of sizes...

		if (file->Read(header, sizeof(header)) != sizeof(header) || memcmp(header, "ZTEX", 4)) return;

		const int format = header[2], width = header[3], height = header[4];
		const bool blocks = format >= TEX_DXT1;
		const int bits = GetBitsPerPixel(format);

		if (!bits || width < 1 || height < 1 || width > 8192 || height > 8192 || blocks && (width < 4 || height < 4)) return;

		const long size = (long)width * height / 8 * bits;
		const long begin = file->Size() - size; // the biggest picture is the last one
		std::vector<unsigned char> data(size);

		if (begin < (long)sizeof(header)) return;

		file->Seek(begin);
		if (file->Read(data.data(), size) != size) return;

		mask.empty.resize(width * height);
		bool any = false;

		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				const int alpha = blocks
					? GetBlockAlpha(&data[(y / 4 * (width / 4) + x / 4) * bits * 2], format, y % 4 * 4 + x % 4)
					: GetPixelAlpha(&data[(y * width + x) * bits / 8], format);

				if (alpha >= EMPTY_ALPHA) continue;

				mask.empty[y * width + x] = true;
				any = true;
			}
		}

		if (!any) return;

		mask.width = width;
		mask.height = height;
	}

	const TextureHoles::Mask& TextureHoles::Get(zCTexture* texture)
	{
		const std::string key = texture->GetObjectName().ToChar();
		const auto known = masks.find(key);

		if (known != masks.end()) return known->second;

		Mask& mask = masks[key];
		mask.width = mask.height = 0;

		const std::string name = key.substr(0, key.rfind('.')) + "-C.TEX";
		zFILE* const file = zfactory->CreateZFile(zoptions->GetDirString(DIR_COMPILED_TEXTURES) + name.c_str());

		if (file->Exists())
		{
			file->Open(false);
			Read(file, mask);
			file->Close();
		}

		delete file;
		return mask;
	}

	bool TextureHoles::IsHole(zCTexture* texture, const zVEC2& place, float reach)
	{
		if (!texture) return false;

		const Mask& mask = Get(texture);
		if (!mask.width) return false;

		const int aroundX = (int)(reach * mask.width), aroundY = (int)(reach * mask.height);
		const int x = (int)((place[0] - floorf(place[0])) * mask.width), y = (int)((place[1] - floorf(place[1])) * mask.height);

		for (int py = y - aroundY; py <= y + aroundY; py++)
		{
			for (int px = x - aroundX; px <= x + aroundX; px++)
			{
				const int wrappedX = (px % mask.width + mask.width) % mask.width, wrappedY = (py % mask.height + mask.height) % mask.height;
				if (!mask.empty[wrappedY * mask.width + wrappedX]) return false;
			}
		}

		return true;
	}
}
