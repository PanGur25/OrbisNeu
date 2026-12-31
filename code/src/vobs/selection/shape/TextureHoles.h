// Where a texture shows nothing: between leaves, in a grate. The engine keeps textures in the memory of the graphics card, so
// they are read from the compiled file, each one once

namespace GOTHIC_ENGINE {

	class TextureHoles
	{
	public:
		bool HasAny(zCTexture* texture) { return Get(texture).width != 0; }

		// Reach: how far around the point it must be empty, in parts of the texture
		bool IsHole(zCTexture* texture, const zVEC2& place, float reach = 0.0f);

	private:
		struct Mask
		{
			int width, height; // 0: without holes
			std::vector<bool> empty;
		};

		std::unordered_map<std::string, Mask> masks;

		const Mask& Get(zCTexture* texture);
		static void Read(zFILE* file, Mask& mask);
	};

	extern TextureHoles textureHoles;
}
