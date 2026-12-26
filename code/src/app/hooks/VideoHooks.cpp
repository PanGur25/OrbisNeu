// Videos of the game

namespace GOTHIC_ENGINE {

	// ORBISNEU.PATCH removes the logos at the start. This is for the case when the patch has not been applied
	// (another version of the exe, another list of plugins): videos are played only in the game mode.
	// The intro, which the scripts of the first world begin with, is skipped there as well.
#if ENGINE >= Engine_G2
	int __fastcall PlayVideo_Union(CGameManager* manager, void* vt, zSTRING file);
	CInvoke <int(__thiscall*) (CGameManager*, zSTRING)> Ivk_PlayVideo(0x0042B940, PlayVideo_Union, IVK_AUTO);

	int __fastcall PlayVideo_Union(CGameManager* manager, void* vt, zSTRING file)
	{
		return Play.ShowsVideos() ? Ivk_PlayVideo(manager, file) : TRUE;
	}
#else
	int __fastcall PlayVideo_Union(CGameManager* manager, void* vt, zSTRING file, int stopMusic);
	CInvoke <int(__thiscall*) (CGameManager*, zSTRING, int)> Ivk_PlayVideo(MultiZenDef(0x00429B80, 0x0042C8C0, 0, 0), PlayVideo_Union, IVK_AUTO);

	int __fastcall PlayVideo_Union(CGameManager* manager, void* vt, zSTRING file, int stopMusic)
	{
		return Play.ShowsVideos() ? Ivk_PlayVideo(manager, file, stopMusic) : TRUE;
	}
#endif
}
