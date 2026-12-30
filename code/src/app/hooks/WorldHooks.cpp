// Engine hooks: world, waynet, BSP tree

namespace GOTHIC_ENGINE {

	HOOK Invk_oCWorld_SaveWorld   AS(&oCWorld::SaveWorld, &oCWorld::SaveWorld_Hook);
	int oCWorld::SaveWorld_Hook(zSTRING const & fileName, enum zCWorld::zTWorldSaveMode saveMode, int writeBinary, int _saveLevelMesh)
	{

		if (this->GetWayNet())
		{
			if (this->GetWayNet()) this->GetWayNet()->UpdateVobDependencies();
			this->GetWayNet()->ClearVobDependencies();
		}

		int result = THISCALL(Invk_oCWorld_SaveWorld)(fileName, saveMode, writeBinary, _saveLevelMesh);


		if (this->GetWayNet()) this->GetWayNet()->CreateVobDependencies(this);

		return result;
	}


	HOOK zCWayNet_Unarchive   AS(&zCWayNet::Unarchive, &zCWayNet::Unarchive_Hook);
	void zCWayNet::Unarchive_Hook(zCArchiver& arc)
	{
		THISCALL(zCWayNet_Unarchive)(arc);
		this->CreateVobDependencies(world);
	}

	//Enables adding zones to the world
	HOOK ivk_zCWorld_zCWorld AS(&zCWorld::zCWorld, &zCWorld::zCWorld_Hook);
	//zCWorld* zCWorld_Hook();
	zCWorld* zCWorld::zCWorld_Hook() {
		THISCALL(ivk_zCWorld_zCWorld)();
		addZonesToWorld = TRUE;
#if ENGINE >= Engine_G2
		SetWaveAnisEnabled(zoptions->ReadBool("SPACER", "zSpacerWaterAniEnabled", FALSE));
#endif
		return this;
	}

	HOOK ivk_AddVob AS(&zCBspTree::AddVob, &zCBspTree::AddVob_Hook);
	void zCBspTree::AddVob_Hook(zCVob* vob) {
		// an item of the bag is drawn in a small world of its own, it is not a vob of the edited world
		if (vob && ogame && ogame->GetWorld() && vob->homeWorld && vob->homeWorld != ogame->GetWorld())
		{
			THISCALL(ivk_AddVob)(vob);
			return;
		}

		if (vob)
		{
			helperMeshes.OnAddedToWorld(vob);

			if (theApp.g_bIsPlayingGame)
			{
				vob->dontWriteIntoArchive = true;

				// the camera of a dialogue: in the editor it has a helper mesh
				if (vob->CastTo<zCCSCamera>() || vob->CastTo<zCCamTrj_KeyFrame>()) vob->showVisual = FALSE;

				THISCALL(ivk_AddVob)(vob);
				return;
			}

			if (worldFiles.treeIsReady && !vobCreator.nextInsertBlocked)
			{
				//cmd << "AddVob_Hook: " << (int)vob << endl;

				zCVobLight* vobLight = dynamic_cast<zCVobLight*>(vob);

				//oCVisualFX* pVisualVob = dynamic_cast<oCVisualFX*>(vob);

				bool flag = (vobLight) && (vob->GetParent() == 0) || (vob->GetVobName() == "Vob_PFX_Editor") || (vob->GetVobName() == "Vob_PFX_EditorPanel");


				// don't add PFX child vobs into spacer list, don't save them
				if (auto pVisual = vob->GetVisual())
				{
					if (auto pPFX = pVisual->CastTo<zCParticleFX>())
					{
						if (vob->GetParentVob() == pfxManager.testVob || vob->GetParentVob() == pfxEditorVob)
						{
							//print.PrintRed("PFX child is not added");
							flag = true;
							vob->dontWriteIntoArchive = true;
						}
					}
				}

				if (!flag)
				{
					//OutFile("zCBspTree::AddVob: (" + AHEX32((uint)vob) + ") Parent: " + AHEX32(vob->GetParent()) + " NodesCount: " + A(ogame->GetWorld()->globalVobTree.CountNodes() - 1), false);
					
					if (vobCreator.selectNextVobForce)
					{
						vobCreator.selectNextVob = true;
						vobCreator.selectNextVobForce = false;
					}

					vobCreator.OnCreateVob(vob, vobCreator.selectNextVob);
					vobCreator.selectNextVob = false;
					
				}

			}
		}

		THISCALL(ivk_AddVob)(vob);
	}

	// globalWorldLoadType
	int globalWorldLoadType = zCWorld::zWLD_LOAD_EDITOR_COMPILED;

	auto Patch_oCGame_LoadGame = InvokeAuto_BySignature("&oCGame::LoadGame", &oCGame::LoadGame_Patch, IVK_REDEFINE);
	void oCGame::LoadGame_Patch(int slotID, const struct zSTRING& wldName)
	{

		switch (globalWorldLoadType)
		{
		case 1: GetGameWorld()->LoadWorld(wldName, zCWorld::zWLD_LOAD_EDITOR_COMPILED); break;
		case 2: GetGameWorld()->LoadWorld(wldName, zCWorld::zWLD_LOAD_EDITOR_UNCOMPILED); break;
		}
	}
}
