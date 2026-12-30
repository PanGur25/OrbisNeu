// The coloured sides of the selected area: zones, triggers

namespace GOTHIC_ENGINE {

	class BboxDecals
	{
	public:
		bool sidesInit = false;

		bool IsSide(const zCVob* vob) const;

		void OnLevelLoaded();
		void Render();
		void Clear();
		void Reset();

	private:
		zCVob* sides[6]; // zeros: the object is static
		zVEC3 points[8];
		zCMaterial* decalMat = NULL;

		void SetSide(zCVob* side, const zTBBox3D& bbox, int sideType);
	};

	extern BboxDecals bboxDecals;
}
