// Engine hooks: particles

namespace GOTHIC_ENGINE {

	HOOK Invk_zCParticleFX   AS(&zCParticleFX::zCParticleFX, &zCParticleFX::zCParticleFX_Hook);
	zCParticleFX* zCParticleFX::zCParticleFX_Hook()
	{
		THISCALL(Invk_zCParticleFX)();
		this->dontKillPFXWhenDone = TRUE;
		return this;
	}

	// Óáčâŕĺň çŕďóńę ęîíňđîëëĺđŕ PFX â ńďĺéńĺđĺ
	HOOK ivk_zCPFXControler_PostLoad AS(&zCPFXControler::PostLoad, &zCPFXControler::PostLoad_Hook);
	void zCPFXControler::PostLoad_Hook()
	{
		//THISCALL(ivk_zCPFXControler_PostLoad)();
	}

	HOOK ivk_zCPFXControler_OnTrigger AS(&zCPFXControler::OnTrigger, &zCPFXControler::OnTrigger_Hook);
	void zCPFXControler::OnTrigger_Hook(zCVob *otherVob, zCVob *vobInstigator)
	{
		zCParticleFX *pfx = GetPFX();

		if (pfx)
		{
			pfx->dontKillPFXWhenDone = TRUE;
			pfx->RestoreEmitterOutput();
			pfx->CreateParticles();
		};
	}

	HOOK ivk_zCPFXControler_OnUntrigger AS(&zCPFXControler::OnUntrigger, &zCPFXControler::OnUntrigger_Hook);
	void zCPFXControler::OnUntrigger_Hook(zCVob *vob1, zCVob *vob2)
	{

		//print.PrintRed(Z killVobWhenDone);

		zCParticleFX *pfx = dynamic_cast<zCParticleFX*>(GetVisual());
		if (!pfx) return;

		pfx->StopEmitterOutput();

		SetVisual(0);
	}
}
