// Another list of mods while the editor works. The files are read by the new list at once, but the engine keeps in the
// memory what it has read before: textures, sounds, scripts, lines of the dialogues. Here all of that is read anew.
// The old world has to be closed before, its objects use the scripts.

namespace GOTHIC_ENGINE {

	bool ModSwitch::forced = false;

	static void ForgetNames(zCClassDef* baseClass)
	{
		for (int i = 0; i < zCClassDef::classDefList->GetNumInList(); i++)
		{
			zCClassDef* const classDef = zCClassDef::classDefList->GetSafe(i);

			if (!classDef || !zCObject::CheckInheritance(baseClass, classDef)) continue;

			for (int k = 0; k < classDef->objectList.GetNumInList(); k++) classDef->objectList[k]->SetObjectName("");
		}
	}

	// Textures, animations and sounds are read again when somebody needs them
	static void ForgetResources()
	{
		if (zsound) zsound->StopAllSounds();
		zresMan->PurgeCaches(NULL);

		// The hero of the last game and the sounds of the menu outlive the world. The engine finds what it already has by
		// the name. Without a name the old thing stays with its owner, and everybody else gets a new one from the files
		ForgetNames(zCSoundFX::classDef);
		ForgetNames(zCModelMeshLib::classDef);

		for (zCModelPrototype* model = zCModelPrototype::s_modelRoot; model; model = model->next) model->modelProtoFileName = "";
		for (zCMorphMeshProto* morph = zCMorphMeshProto::morphRoot; morph; morph = morph->next) morph->morphProtoName = "";
	}

	static void ReadParser(zCParser* scripts, const char* setting, const char* usual)
	{
		if (!scripts) return;

		zSTRING file = zgameoptions ? zgameoptions->ReadString("FILES", setting, "") : "";

		if (file.IsEmpty()) file = usual;

		zoptions->ChangeDir(DIR_SCRIPTS);
		scripts->Reset();
		scripts->Parse(file + ".SRC");
		scripts->CreatePCode();
	}

	static void ReadGameScripts()
	{
		zSTRING file = zgameoptions ? zgameoptions->ReadString("FILES", "Game", "") : zoptions->ReadString("INTERNAL", "gameScript", "");

		if (file.IsEmpty()) file = "Content\\Gothic";

		zoptions->ChangeDir(DIR_SCRIPTS);
		ogame->LoadParserFile(file + ".SRC");
	}

	// The engine collects the variables of the type C_NPC only once. When a person is deleted, it clears them by this list
	static void ForgetNpcVariables()
	{
#if ENGINE == Engine_G1
		int& collected = *(int*)0x008DBBBC;
		zCArray<int>& variables = *(zCArray<int>*)0x008DB484;
#elif ENGINE == Engine_G2A
		int& collected = *(int*)0x00AB2690;
		zCArray<int>& variables = *(zCArray<int>*)0x00AB1ED8;
#endif
#if ENGINE == Engine_G1 || ENGINE == Engine_G2A
		variables.EmptyList();
		collected = FALSE;
#endif
	}

	// They take their values from the scripts, as in oCGame::Init
	static void CreateManagers()
	{
		oCNpc::ExitFightAI(); // the new tactics would be added to the old ones
		ForgetNpcVariables();
		zoptions->ChangeDir(DIR_SCRIPTS);
		oCNpc::InitStatics();

		delete ogame->guilds;
		ogame->guilds = zNEW(oCGuilds)();

		delete ogame->infoman;
		ogame->infoman = zNEW(oCInfoManager)(parser);

		delete ogame->svmman;
		ogame->svmman = zNEW(oCSVMManager)();

		delete ogame->trademan;
		ogame->trademan = zNEW(oCTradeManager)(parser);

		delete ogame->newsman;
		ogame->newsman = zNEW(oCNewsManager)();
	}

	static void ReadCameras()
	{
		ReadParser(parserCamera, "Camera", "System\\Camera");

		if (!zCAICamera::current) return;

		zCAICamera::GlobalDialogCamCleanUp();
		zCAICamera::current->StartupDialogCam();
	}

	static void ReadDialogueLines()
	{
		const int BINARY_OR_TEXT = 3;

		ogame->GetCutsceneManager()->LibLoad(BINARY_OR_TEXT);
	}

	void ModSwitch::Force()
	{
		forced = true;
	}

	void ModSwitch::Apply()
	{
		const std::string setting = theApp.options.GetVal("modList").ToChar();

		if (!forced && !mods.IsChanged(setting)) return;

		forced = false;

#if ENGINE == Engine_G1A
		// no mods in the Sequel, and its scripts stay as they are: only the resources next to the world
		mods.Switch(setting);
		ForgetResources();
		theApp.dataFilled = false;
		mods.Report();
		return;
#endif
		// The hero for the plugins lives without a world and remembers his number in the old scripts
		const bool hadHero = player != NULL;

		if (hadHero)
		{
			player->Release();
			oCNpc::player = NULL;
		}

		mods.Switch(setting);
		ForgetResources();
		Progress::Step();

		ReadGameScripts();
		Progress::Step();

		zCParticleFX::ParseParticleFXScript();
		oCVisualFX::InitParser();
		ReadParser(parserSoundFX, "SoundEffects", "System\\SFX");
		ReadParser(parserMusic, "Music", "System\\Music");
		ReadCameras();
		CreateManagers();
		ReadDialogueLines();
		Progress::Step();

		if (hadHero) CreateHeroForPlugins();

		theApp.dataFilled = false; // the lists of items, effects, sounds and models
		mods.Report();
	}
}
