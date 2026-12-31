// The real shape of a vob in the world: the triangles which are drawn, not the box around them. A click and the selection
// box both ask it

namespace GOTHIC_ENGINE {

	class VobShape
	{
	public:
		// False: the vob is drawn as a point (a mark, a light, an effect), or its model is not loaded
		bool Read(zCVob* vob);

		int GetNumTriangles() const { return (int)corners.size() / 3; }
		const zVEC3& GetPoint(int triangle, int corner) const { return points[corners[triangle * 3 + corner].point]; }

		// Only one side of a triangle is drawn: a wall is not seen from behind
		bool IsTurnedTo(const zVEC3& camera, int triangle) const;

		bool HasHoles(int triangle) const;
		bool IsHole(int triangle, const zVEC3& point) const; // a point on this triangle
		const std::vector<zVEC3>& GetPoints() const { return points; }

		// Where the ray meets the nearest triangle, in parts of the ray. It goes through the holes of the textures
		bool Meets(const zVEC3& origin, const zVEC3& ray, float& part) const;

		// These have no shape of their own: one sees only their mark, or particles
		static bool IsPoint(zCVob* vob);

	private:
		struct Corner
		{
			int point;
			zVEC2 texture;
		};

		std::vector<zVEC3> points;
		std::vector<Corner> corners;        // three for each triangle
		std::vector<zCTexture*> textures;   // one for each triangle, NULL: without holes
		bool sprite;

		void AddTriangle(const Corner& a, const Corner& b, const Corner& c, zCTexture* texture);
		bool IsHoleAt(int triangle, float u, float v) const; // the parts of its two sides
		void AddVisual(zCVisual* visual, const zMAT4& place);
		void AddModelMesh(zCProgMeshProto* mesh, const zMAT4& place);
		void AddTriangles(zCProgMeshProto* mesh, int first);
		void AddMesh(zCMesh* mesh, const zMAT4& place);
		void AddSprite(zCDecal* decal, const zMAT4& place);
		void AddAnimated(zCModel* model, const zMAT4& place);
		void AddSoftSkin(zCMeshSoftSkin* skin, float fatness, const std::vector<zMAT4>& nodes);
	};
}
