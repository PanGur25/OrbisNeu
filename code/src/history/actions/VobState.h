// Everything that can be edited in one vob: its place, box, properties, the keys of a mover

namespace GOTHIC_ENGINE {

	class VobState
	{
	public:
		void Read(zCVob* vob);
		void Restore(zCVob* vob) const;

		bool IsSame(const VobState& other) const { return IsSamePlace(other) && IsSameContent(other); }
		bool IsSameContent(const VobState& other) const;

		// Quick, for every frame
		bool IsPlaceOf(zCVob* vob) const;

		static bool HasOwnBox(zCVob* vob) { return !vob->GetVisual() && !vob->CastTo<zCVobLight>(); }

	private:
		zMAT4 trafo;
		bool ownBox;       // of a zone or a trigger; the box of anything else follows from its model
		zTBBox3D box;
		std::string text;  // as the window of the properties gets it
		std::string plain; // the same without the place and the header
		zSTRING name;
		zSTRING visual;
		std::vector<zCMover::zTMov_Keyframe> keys;

		struct ChildPlace
		{
			KeptVob vob;
			zMAT4 trafo;
			zTBBox3D box;
		};

		std::vector<ChildPlace> children; // everything under the vob

		bool IsSamePlace(const VobState& other) const;

		static bool IsSameBox(const zTBBox3D& a, const zTBBox3D& b) { return !memcmp(&a, &b, sizeof a); }
		static std::string WithoutPlace(const std::string& text);
		void ReadChildren(zCTree<zCVob>* node);
		void RestoreKeys(zCMover* mover) const;
	};
}
