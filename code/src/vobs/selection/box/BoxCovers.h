// What stands in front of other vobs in the selection box and is not known to the rays of the engine: animated models with a
// skin, and models with materials without collision (trunks, for example)

namespace GOTHIC_ENGINE {

	class BoxCovers
	{
	public:
		// Collects what is seen in the box, from all the vobs of the world
		BoxCovers(const BoxView& view, zCArray<zCVob*>& vobs);

		bool Meets(zCVob* except, const zVEC3& from, const zVEC3& ray) const;

	private:
		struct Cover
		{
			zCVob* vob;
			VobShape shape;
		};

		std::vector<Cover> covers;

		static bool IsKnown(zCVob* vob);
	};
}
