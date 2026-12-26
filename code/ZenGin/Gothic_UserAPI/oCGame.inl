// Supported with union (c) 2020 Union team

// User API for oCGame
// Add your methods here

void CloseSavescreen_Hook();
void OpenSavescreen_Hook(bool);
void ShowFreePoints_Union();
int HandleEvent_Hook(int key);
void UpdatePlayerStatus_Hook();
void WriteSavegame_Hook(int slot, int saveGlobals);
void LoadSavegame_Hook(int slot, int loadGlobals);
void TriggerChangeLevel_Hook(zSTRING const& levelName, zSTRING const& startName);
void LoadGame_Patch(int slotID, const struct zSTRING& wldName);