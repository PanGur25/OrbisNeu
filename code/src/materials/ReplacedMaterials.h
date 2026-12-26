// Properties of materials which were not used, because a compiled world has its own. Materials are shared by name, so for
// each of them we remember the other properties

#pragma once

#include <map>
#include <set>

namespace GOTHIC_ENGINE {

	class ReplacedMaterials
	{
		struct Entry
		{
			MaterialRecord replaced;
			MaterialRecord used; // those of the world. If the material has others now, the user has chosen them
		};

		std::map<std::string, Entry> entries;

		void Swap();

	public:
		void Remember(zCMaterial* material, const MaterialRecord& replaced);

		// The remembered properties, to change some of them
		MaterialRecord& Remembered(zCMaterial* material);

		// The engine changes some materials while it is loading the world, that is not a choice of the user
		void WorldIsLoaded();

		void Forget(zCMaterial* material);
		void Clear() { entries.clear(); }

		// The materials get the remembered properties
		void PutBack();

		// The same, but only until the end of the block
		class Temporarily
		{
			ReplacedMaterials& materials;

		public:
			Temporarily(ReplacedMaterials& materials) : materials(materials) { materials.Swap(); }
			~Temporarily() { materials.Swap(); }
		};
	};

	// What the library and the *.3DS files wanted. Needed if the compiled world is compiled once more, because then it is
	// made from them again
	extern ReplacedMaterials materialsForCompiling;

	// What the material library (*.PML) has. It must be saved with its own properties, not with those of the world
	extern ReplacedMaterials materialsOfLibrary;
}
