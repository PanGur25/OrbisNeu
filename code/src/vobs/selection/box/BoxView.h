// The part of the scene which is seen through the selection box: a pyramid with its top in the camera. All points here are
// in the space of the camera

namespace GOTHIC_ENGINE {

	struct BoxArea
	{
		winzigizmo_vec2 mins, maxs; // pixels of the scene
	};

	class BoxView
	{
	public:
		explicit BoxView(const BoxArea& area);

		bool Has(const zVEC3& point) const;

		// Are all of them on the outer side of one wall? Then nothing between them can be inside
		bool IsBeside(const zVEC3* points, int count) const;

		// The part of a triangle which is inside. Returns the number of its corners, 0: all of it is outside
		enum { MOST_CORNERS = 3 + 5 };
		int Cut(const zVEC3 (&triangle)[3], zVEC3 (&inside)[MOST_CORNERS]) const;

		// Where in the box a point is seen, from 0 to 1
		winzigizmo_vec2 GetPlace(const zVEC3& point) const;

	private:
		enum { WALLS = 5 };

		float left, right, low, high; // at the distance 1
		float nearest;

		float GetSide(int wall, const zVEC3& point) const; // below 0: outside
	};
}
