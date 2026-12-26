// The buttons of the toolbar which hide lights, triggers and other vobs without a look of their own. The DX11 renderer
// draws their helper meshes no matter what the engine says, but it respects the flag "showVisual" of every vob. So the
// flag is taken away while the meshes are hidden. The flag is saved into the world, that is why the archive always gets
// the real one.

namespace GOTHIC_ENGINE {

	class HelperMeshes
	{
	public:
		// Some worlds keep the helper mesh as the visual of the vob, for example of the start point. No engine and no
		// renderer hides such a mesh by itself
		static bool IsHelperMesh(zCVisual* visual);

		void Show(bool show);

		void OnAddedToWorld(zCVob* vob);
		void GiveFlagBack(zCVob* vob); // before the vob is loaded or gets a visual
		bool Hides(zCVob* vob) const { return hidden.count(vob) != 0; }

		HelperMeshes() : shown(true) {}

	private:
		std::set<zCVob*> hidden; // only the addresses, a vob may be deleted meanwhile
		bool shown;

		void Hide(zCVob* vob);
		void ApplyToBranch(zCTree<zCVob>* node);
	};

	HelperMeshes helperMeshes;
}
