// The state of all vobs of the world before the game. The game takes items, opens chests, moves doors, removes vobs
// and adds its own ones; after it the world must be exactly as it was edited. The vobs stay the same objects, so the
// tree of the interface, the selection and the undo keep working.

namespace GOTHIC_ENGINE {

	class WorldSnapshot
	{
	public:
		void Take(oCWorld* world);
		void Restore(oCWorld* world);

		// Waypoints, freepoints, lights, triggers: they have no look of their own, only a helper mesh of the editor. The DX11
		// renderer draws these meshes no matter what the settings say. Also the frames of the selected vobs and the vobs which
		// the editor has put into the world for itself: the sides of a zone, previews, the corners of a box
		void HideHelpers() const;

	private:
		// A piece of the memory of a vob which holds only simple values
		struct Part
		{
			char* place;
			std::vector<char> bytes;
		};

		struct VobState
		{
			zCVob* vob;
			zCVob* parent;
			zCVisual* visual;
			zMAT4 trafo;
			zTVobSleepingMode sleepingMode;
			int contents;           // containers: what is inside
			zCVob* glow;            // Gothic 2: the effect of an item
			std::vector<Part> parts;
		};

		std::vector<VobState> states;
		std::set<zCVob*> known;
		std::set<zCVob*> looseItems; // which were in the lists of the world before the game

		void TakeBranch(zCTree<zCVob>* node, zCVob* parent);
		void TakeFields(VobState& state) const;
		static void Keep(VobState& state, void* from, void* to);

		void ReturnToWorld(oCWorld* world) const;
		void RemoveNewVobs(oCWorld* world) const;
		void RemoveLooseItems(oCWorld* world) const;
		void CollectNewVobs(zCTree<zCVob>* node, std::vector<zCVob*>& found) const;
		static void RestoreVob(VobState& state);
		static void RestoreMob(oCMobInter* mob, int oldState);
		static void RestoreContents(oCMobContainer* chest);
		void RestoreGlow(oCWorld* world) const;
	};
}
