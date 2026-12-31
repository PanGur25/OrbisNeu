// What the selection box catches of a vob: its real shape counts, not the box around it

namespace GOTHIC_ENGINE {

	// The numbers are kept in the settings
	enum BoxRule
	{
		BOX_TAKES_MIDDLE,  // the middle of the vob is in the box
		BOX_TAKES_TOUCHED, // any part of it
		BOX_TAKES_WHOLE    // all of it
	};

	class BoxShape
	{
	public:
		BoxShape(const BoxView& view, const BoxCovers& covers);

		bool Catches(zCVob* vob, BoxRule rule);

		// Of the vob which was caught last
		bool IsHiddenByOthers() const;
		float GetDistance() const; // from its middle to the middle of the box, in parts of the box

	private:
		// The nearest point of the vob in each part of the box
		enum { PARTS = 6 };

		struct Seen
		{
			bool used;
			zVEC3 point; // in the space of the camera
		};

		const BoxView& view;
		const BoxCovers& covers;
		zMAT4 toCamera, toWorld;
		zCVob* vob;
		VobShape shape;
		zVEC3 middle; // in the space of the camera
		std::vector<Seen> seen;

		zMAT4 GetBox(zTBBox3D& box) const;
		bool IsFarBeside(bool& cameraInside);
		bool CatchesPoint();
		bool CatchesWhole() const;
		bool CatchesTouched();
		bool SeeSolid(int triangle, const zVEC3* corners, int count);
		void See(const zVEC3& point);
	};
}
