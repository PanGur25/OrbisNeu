// The engine forgets the name of a model which it did not find, the vob just stays without a look. The names are kept
// here: when the file appears, the vob gets its model, and a saved world still has the name.

namespace GOTHIC_ENGINE {

	class MissingVisuals
	{
	public:
		// After the engine has tried to give the vob this visual
		void Check(zCVob* vob, const zSTRING& visual);
		void Forget(zCVob* vob) { if (!names.empty()) names.erase(vob); }
		void Clear() { names.clear(); }

		// The missing visual of the vob, or an empty text
		std::string Get(zCVob* vob) const;

	private:
		std::unordered_map<zCVob*, std::string> names;
	};

	// While the vob is written it has an empty model with the missing name: the engine takes the name from the model
	class NameForArchive
	{
	public:
		explicit NameForArchive(zCVob* vob);
		~NameForArchive();

	private:
		zCVob* const vob;
		zCVisual* const visual;
		bool named, replaced;

		static zCProgMeshProto* GetStandIn();

		NameForArchive(const NameForArchive&);
		NameForArchive& operator=(const NameForArchive&);
	};

	MissingVisuals missingVisuals;
}
