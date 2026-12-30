// Macros: a list of commands which the editor runs one after another

namespace GOTHIC_ENGINE {

	Macros macros;

	struct MacrosEntry
	{
		CString arg;
		MacrosType type;
		CString raw;
	};

	zCArray<MacrosEntry*> pList;

	void Macros::Clean()
	{
		//cmd << "Macros_Clean" << endl;
		pList.DeleteListDatas();
	}


	void Macros::Run()
	{
		cmd << "Macros_Run" << endl;

		static auto pointer = (callVoidFunc)GetProcAddress(theApp.module, "InfoWin_AddText");


		Stack_PushString("\n[Macros START]\n");
		Stack_PushString("#FF00000");
		pointer();

		int saveValue = theApp.options.GetIntVal("g1SkipLod");

		for (int i = 0; i < pList.GetNumInList(); i++)
		{
			auto entry = pList.GetSafe(i);

			if (entry)
			{


				Stack_PushString(Z(i + 1) + ") " + Z entry->raw + "\n");
				Stack_PushString("");
				pointer();

				cmd << "Execute " << entry->type << " " << entry->raw  << " arg " << entry->arg << endl;

				switch (entry->type)
				{
					case MacrosType::MT_RESET: theApp.Reset(); break;

					case MacrosType::MT_COMPILE_LIGHT_HIGH: worldCompiler.DoCompileLight(3, 0); break;
					case MacrosType::MT_COMPILE_LIGHT_MID: worldCompiler.DoCompileLight(2, 0); break;
					case MacrosType::MT_COMPILE_LIGHT_LOW: worldCompiler.DoCompileLight(1, 0); break;
					case MacrosType::MT_COMPILE_LIGHT_VERTEX: worldCompiler.DoCompileLight(0, 0); break;

					case MacrosType::MT_COMPILE_WORLD_OUTDOOR_NOLOD: 
					{
				
						theApp.options.SetIntVal("g1SkipLod", 1);
						worldCompiler.DoCompileWorld(1); 
						break;
					}
					case MacrosType::MT_COMPILE_WORLD_INDOOR_NOLOD:
					{

						theApp.options.SetIntVal("g1SkipLod", 1);
						worldCompiler.DoCompileWorld(0);
						break;
					}
					case MacrosType::MT_COMPILE_WORLD_OUTDOOR: 
					{
						theApp.options.SetIntVal("g1SkipLod", 0);
						worldCompiler.DoCompileWorld(1); 
						break;
					}
						
					case MacrosType::MT_COMPILE_WORLD_INDOOR:
					{
						theApp.options.SetIntVal("g1SkipLod", 0);
						worldCompiler.DoCompileWorld(0); 
						break;
					}

					case MacrosType::MT_LOAD_MESH:
					{
						if (theApp.IsAWorldLoaded())
						{
							//cmd << " MergeMesh" << endl;
							worldFiles.MergeMesh(entry->arg);
						
						}
						else
						{

							//cmd << " LoadMesh" << endl;
							worldFiles.LoadMesh(entry->arg);

						}
						break;
					}
					case MacrosType::MT_SAVE_MESH:
					{
						//cmd << "Export mesh: " << entry->arg << endl;
						//cmd << "Export raw: " << entry->raw << endl;
						worldFiles.ExportWorldMesh(entry->arg);
						break;
					}

					case MacrosType::MT_SAVE_WORLD_BIN:
					{
						worldFiles.SaveWorld(entry->arg, SAVE_ZEN_BIN, 1);
						break;
					}

					case MacrosType::MT_SAVE_WORLD_UNCOMPILED_VOBS:
					{
						worldFiles.SaveWorld(entry->arg, SAVE_ZEN_UC, 1);
						break;
					}

					case MacrosType::MT_SAVE_WORLD_COMPILED_ASCII:
					{
						worldFiles.SaveWorld(entry->arg, SAVE_ZEN, 1);
						break;
					}

					case MacrosType::MT_LOAD_WORLD: 
					{
						if (theApp.IsAWorldLoaded())
						{
							
							worldFiles.MergeZen(entry->arg, true); break;
						}
						else
						{

							worldFiles.LoadWorld(entry->arg, LOAD_ZEN_UC, true);

						}
						break;
						
					}
				}
			}
		}

		theApp.options.SetIntVal("g1SkipLod", saveValue);

		if (ogame->GetWorld())
		{
			zCWayNet* waynet = ogame->GetWorld()->GetWayNet();
			if (waynet)
			{
				zSTRING result = waynet->MergeWaypoints();
				if (!result.IsEmpty())
				{
					
				};
			};

			
		}

		Stack_PushString("[Macros FINISHED]\n");
		Stack_PushString("#FF00000");
		pointer();

		PlaySoundGame(ToStr "CS_IAI_ME_ME");
		Clean();


		if (ogame->GetGameWorld())
		{
			Stack_PushString(ogame->GetGameWorld()->GetWorldFilename().GetWord("\\", -1));

			(callVoidFunc)GetProcAddress(theApp.module, "UpdateSpacerTitle")();
		}
	}


	void Macros::Add(CString command, CString raw, MacrosType type)
	{
		//cmd << command << " " << type << " " << raw << endl;

		auto entry = new MacrosEntry();
		entry->type = type;
		entry->arg = command;
		entry->raw = raw;

		pList.Insert(entry);
	}


}