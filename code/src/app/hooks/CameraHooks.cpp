// Engine hooks: camera

namespace GOTHIC_ENGINE {

	//CS Camera EV_PLAY crashfix
	HOOK Ivk_CheckUnderWaterFX AS(&zCAICamera::CheckUnderWaterFX, &zCAICamera::CheckUnderWaterFX_Hook);
	int zCAICamera::CheckUnderWaterFX_Hook()
	{
		return FALSE;
	}

	// Hook the camera so that it flies through the frames in the camera tool
	HOOK ivk_zCCSCamera_Unarchive AS(&zCCSCamera::Unarchive, &zCCSCamera::Unarchive_Hook);
	void Unarchive_Hook(zCArchiver &);
	void zCCSCamera::Unarchive_Hook(zCArchiver & arc)
	{
		THISCALL(ivk_zCCSCamera_Unarchive)(arc);
		if (!arc.InProperties())
		{
			this->SetSleeping(FALSE);
		}
	}

	HOOK ivk_zCCsCamera_GetPlayerVob AS(&zCCSCamera::GetPlayerVob, &zCCSCamera::GetPlayerVob_Hook);
	zCVob* zCCSCamera::GetPlayerVob_Hook()
	{
		return NULL;
	}
}
