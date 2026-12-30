// The corners of the polygons keep their own light and normals
//
// Polygons which meet in a vertex may use one common record of a corner: the normal, the light and the place in
// the texture. The engine joins such records before it writes the world, and after it has read one without common
// records. It joins them too readily: normals up to 45 degrees apart, texture up to 0.03 apart, and the light is not
// compared at all. So each saving took the light of a part of the corners from their neighbours.
//
// Here only equal records become common ones. The engine still does the work and owns the memory: while it
// compares, the place in the texture is replaced by the number of the record.

#include <cstring>
#include <unordered_map>
#include <vector>

namespace GOTHIC_ENGINE {

	struct CornerValue
	{
		DWORD bits[6]; // normal, light, place in the texture

		explicit CornerValue(const zCVertFeature& corner)
		{
			memcpy(bits, &corner.vertNormal, 12);
			memcpy(bits + 3, &corner.lightStat, 4);
			memcpy(bits + 4, &corner.texu, 4);
			memcpy(bits + 5, &corner.texv, 4);
		}

		bool operator==(const CornerValue& other) const { return !memcmp(bits, other.bits, sizeof bits); }
	};

	struct CornerValueHash
	{
		size_t operator()(const CornerValue& value) const
		{
			size_t hash = 2166136261u;
			for (DWORD bits : value.bits) hash = (hash ^ bits ^ (bits >> 15)) * 16777619u;
			return hash;
		}
	};

	struct TexturePlace { float u, v; };

	void __fastcall ShareFeatures_Union(zCMesh*, void*);
	CInvoke <void(__thiscall*) (zCMesh*)> Ivk_ShareFeatures(MultiZenDef(0x00558CF0, 0x00570D70, 0, 0x00571B90), ShareFeatures_Union, IVK_AUTO);
	void __fastcall ShareFeatures_Union(zCMesh* mesh, void* vt)
	{
		std::unordered_map<CornerValue, int, CornerValueHash> numbers; // value -> number
		std::unordered_map<zCVertFeature*, int> records;               // record -> number
		std::vector<TexturePlace> places;                              // number -> real place in the texture

		mesh->ArraysToLists();

		for (int i = 0; i < mesh->numPoly; i++)
		{
			zCPolygon* poly = mesh->polyList[i];

			for (int j = 0; j < poly->polyNumVert; j++)
			{
				zCVertFeature* corner = poly->feature[j];
				if (records.count(corner)) continue;

				auto added = numbers.insert({ CornerValue(*corner), (int)places.size() });
				if (added.second) places.push_back({ corner->texu, corner->texv });
				records[corner] = added.first->second;
			}
		}

		for (auto& record : records)
		{
			record.first->texu = (float)record.second; // exact up to 16 million
			record.first->texv = 0.0f;
		}

		Ivk_ShareFeatures(mesh);
		mesh->ArraysToLists();

		// a common record is met several times: the real place must be written once
		std::vector<zCVertFeature*> done;
		done.reserve(places.size());

		for (int i = 0; i < mesh->numPoly; i++)
		{
			zCPolygon* poly = mesh->polyList[i];
			for (int j = 0; j < poly->polyNumVert; j++) done.push_back(poly->feature[j]);
		}

		std::sort(done.begin(), done.end());
		done.erase(std::unique(done.begin(), done.end()), done.end());

		for (zCVertFeature* corner : done)
		{
			const TexturePlace& place = places[(int)corner->texu];
			corner->texu = place.u;
			corner->texv = place.v;
		}
	}
}
