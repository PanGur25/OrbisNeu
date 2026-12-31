// Engine hooks: vobs, their saving and loading

namespace GOTHIC_ENGINE {

	// Def vobname Fix
	HOOK Ivk_zCVob_SetVobPresetName   AS(&zCVob::SetVobPresetName, &zCVob::SetVobPresetName_Hook);
	void zCVob::SetVobPresetName_Hook(class zSTRING const &presetName)
	{
		if (!vobPresetName) vobPresetName = zNEW(zSTRING(presetName));
		else (*vobPresetName) = presetName;
	}

	HOOK Invk_zCVobArchive   AS(&zCVob::Archive, &zCVob::Archive_Hook);
	void zCVob::Archive_Hook(zCArchiver& arc)
	{
		Progress::ObjectWritten();

#if ENGINE >= Engine_G2
		if (zDYNAMIC_CAST<zCParticleFX>(this->GetVisual()))
			zDYNAMIC_CAST<zCParticleFX>(this->GetVisual())->m_bVisualNeverDies = TRUE;
#endif
		const bool hiddenHelper = helperMeshes.Hides(this);

		if (hiddenHelper) showVisual = TRUE;
		{
			const NameForArchive name(this);
			THISCALL(Invk_zCVobArchive)(arc);
		}
		if (hiddenHelper) showVisual = FALSE;
	}

	//kills certain triggers that are launch automatically, otherwise they will not be in the desired state in the game
	HOOK Invk_zCTriggerWorldStart_PostLoad AS(&zCTriggerWorldStart::PostLoad, &zCTriggerWorldStart::PostLoad_Hook);
	void zCTriggerWorldStart::PostLoad_Hook()
	{

	}

	HOOK Invk_zCVobUnarchive AS(&zCVob::Unarchive, &zCVob::Unarchive_Union);
	void zCVob::Unarchive_Union(zCArchiver& arc)
	{
		Progress::ObjectRead(arc);

		this->zCObject::Unarchive(arc);

		helperMeshes.GiveFlagBack(this);
		missingVisuals.Forget(this); // SetVisual tells about a missing one again, an erased name does not come back
		this->ResetOnTimer();

		{
			const PresetNameReader presetName(this);

			int	pack = 0;
			arc.ReadInt("pack", pack);
			if (pack == 0)			this->UnarchiveVerbose(arc);
			else					this->UnarchivePacked(arc, pack);
		};

		// SaveGame
		if (arc.InSaveGame())
		{
			this->SetSleepingMode(zTVobSleepingMode(arc.ReadByte("sleepMode")));

			zREAL nextOnTimerRel = this->nextOnTimer;
			arc.ReadFloat("nextOnTimer", nextOnTimerRel);
			this->nextOnTimer = (nextOnTimerRel >= zREAL_MAX) ? nextOnTimerRel : (ztimer->totalTimeFloat + nextOnTimerRel);
			if (this->GetPhysicsEnabled()) {
				this->GetRigidBody()->Unarchive(arc);
			};
		};

		if (!arc.InProperties())
		{
			this->RepairIllegalFloats(this->trafoObjToWorld);
			if (!this->trafoObjToWorld.IsUpper3x3Orthonormal())
				this->trafoObjToWorld.MakeOrthonormal();
			this->CorrectTrafo();
		};

		//
#if ENGINE <= Engine_G2
		this->UpdateVisualDependencies();
#else
		this->UpdateVisualDependencies(TRUE);
		const zREAL VOB_IGNORE_MIN_EXTEND = 10;
		zREAL minExtend = this->GetBBox3DWorld().GetMinExtent();
		if (minExtend > VOB_IGNORE_MIN_EXTEND) this->m_zBias = 0;


		RecalcWPBBox(this);
#endif

		helperMeshes.OnAddedToWorld(this); // new properties have brought the flag back
	}

	HOOK Ivk_zCVobLight_LoadLightPresets AS(&zCVobLight::LoadLightPresets, &zCVobLight::LoadLightPresets_Hook);
	void zCVobLight::LoadLightPresets_Hook()
	{
		Ivk_zCVobLight_LoadLightPresets.Detach();

		zCVobLight::LoadLightPresets();

		auto addPresetList = GetProcAddress(theApp.module, "AddLightPresetToList");

		for (int i = 0; i < zCVobLight::lightPresetList.GetNumInList(); ++i)
		{
			Stack_PushString(zCVobLight::lightPresetList[i]->presetName);
			addPresetList();
		}
	}
}
