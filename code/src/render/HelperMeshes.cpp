// Hiding of the helper meshes under the DX11 renderer

namespace GOTHIC_ENGINE {

	bool HelperMeshes::IsHelperMesh(zCVisual* visual)
	{
		if (!visual) return false;

		const zSTRING& name = visual->GetObjectName();

		return name.StartWith("INVISIBLE_") && !name.StartWith("INVISIBLE_DRAGVOB"); // the handles of the box of a vob stay
	}

	void HelperMeshes::Show(bool show)
	{
		if (show && shown) return;

		shown = show;
		ApplyToBranch(ogame->GetWorld()->globalVobTree.GetFirstChild());

		if (shown) hidden.clear();
	}

	void HelperMeshes::ApplyToBranch(zCTree<zCVob>* node)
	{
		for (; node; node = node->GetNextChild())
		{
			if (zCVob* vob = node->GetData())
			{
				if (shown) GiveFlagBack(vob);
				else Hide(vob);
			}

			ApplyToBranch(node->GetFirstChild());
		}
	}

	void HelperMeshes::Hide(zCVob* vob)
	{
		// without a visual of its own: the engine hides the mesh, only the DX11 renderer does not
		const bool drawn = vob->visual ? IsHelperMesh(vob->visual) : theApp.IsDx11Active();

		if (!drawn || !vob->showVisual) return;

		vob->showVisual = FALSE;
		hidden.insert(vob);
	}

	void HelperMeshes::GiveFlagBack(zCVob* vob)
	{
		if (hidden.erase(vob)) vob->showVisual = TRUE;
	}

	void HelperMeshes::OnAddedToWorld(zCVob* vob)
	{
		if (shown) return;

		GiveFlagBack(vob);
		Hide(vob);
	}
}
