// Settings: read, write, apply

namespace GOTHIC_ENGINE {

	CSetting::CSetting(CSettingType type, CString section, CString name, CString default_value)
	{
		this->type = type;
		this->section = section;
		this->name = name;
		this->default_value = default_value;
	}



	float CSettings::GetFloatVal(CString key)
	{
		auto& pair = list[key];
		float result = 0.0f;
		if (!pair.IsNull())
		{
			result = pair.GetValue()->value_float;
		}

		return result;
	}

	int CSettings::GetIntVal(CString key)
	{
		auto& pair = list[key];
		int result = 0;
		if (!pair.IsNull())
		{
			result = pair.GetValue()->value_int;
		}

		return result;
	}

	CString CSettings::GetVal(CString key)
	{
		auto& pair = list[key];
		CString result = "";

		if (!pair.IsNull())
		{
			result = pair.GetValue()->value_string;
		}

		return result;
	}

	void CSettings::SetFloatVal(CString key, float val)
	{
		auto& pair = list[key];

		if (!pair.IsNull())
		{
			pair.GetValue()->value_float = val;
			pair.GetValue()->value_string = CString(val);
		}
	}

	void CSettings::SetIntVal(CString key, int val)
	{
		auto& pair = list[key];

		if (!pair.IsNull())
		{
			pair.GetValue()->value_int = val;
			pair.GetValue()->value_string = CString(val);
		}
	}

	void CSettings::SetStringVal(CString key, CString val)
	{
		auto& pair = list[key];

		if (!pair.IsNull())
		{
			pair.GetValue()->value_string = val;
		}
	}



	void CSettings::Load()
	{
		CString value;

		WriteLine("CSettings: reading settings...");

		auto arr = list.GetArray();

		for (uint i = 0; i < arr.GetNum(); i++)
		{
			CSetting* set = arr.GetSafe(i)->GetValue();

			if (set)
			{
				theApp.spcOpt.Read(value, set->section, set->name, set->default_value);

				set->value_string = value.ToChar();

				if (set->type == TYPE_INT)
				{
					set->value_int = value.ToInt32();
				}
				else if (set->type == TYPE_FLOAT)
				{
					set->value_float = value.ToReal32();
				}
			}
		}

		this->SetIntVal("bToggleWorkMode", 0);

#if ENGINE <= Engine_G1A
		// Older versions began the grass tool with a model of Gothic 2
		if (GetVal("grassModelName") == "NW_NATURE_GRASSGROUP_01.3DS") SetStringVal("grassModelName", PlantModels::USUAL);
#endif
	}

	void CSettings::Save()
	{
		CString value;

		auto arr = list.GetArray();

		for (uint i = 0; i < arr.GetNum(); i++)
		{
			CSetting* set = arr.GetSafe(i)->GetValue();

			if (set)
			{
				theApp.spcOpt.Write(set->value_string, set->section, set->name);
			}
		}


		auto getVersion = (callVoidFunc)GetProcAddress(theApp.module, "GetSpacerVersion");
		getVersion();

		CString version = Stack_PeekString();

		theApp.spcOpt.Write(version, "INFO", "Version");

		theApp.spcOpt.SaveAll();
	}

	void CSettings::Apply()
	{

		if (ogame->GetWorld())
		{
			zCVob::s_renderVobs = GetIntVal("showVobs");

			ogame->GetWorld()->showWaynet = GetIntVal("showWaynet");

			zCVobLight::renderLightVisuals = GetIntVal("showHelpVobs");
			zCVob::s_showHelperVisuals = zCVobLight::renderLightVisuals;
			helperMeshes.Show(zCVob::s_showHelperVisuals != FALSE);

			ogame->GetWorld()->bspTree.drawVobBBox3D = GetIntVal("drawBBoxGlobal");	

			int maxFps = GetIntVal("maxFPS");

			if (maxFps >= 0)
			{
				//ztimer->LimitFPS(maxFps);
				Union.GetSysPackOption().Write(maxFps, "PARAMETERS", "FPS_Limit");
			}

			if (zmusic) zmusic->SetVolume((float)GetIntVal("musicVolume") / 100.0f);


			vobCreator.turnWpMode = (TurnWpMode)GetIntVal("wpTurnOn");
			SetRangeVobs();
			SetRangeWorld();


			theApp.SetHoldTime(theApp.options.GetIntVal("holdTime"));

			theApp.zSpyLevel = GetIntVal("infoWinzSpyLevel");
			theApp.zSpyActive = GetIntVal("infoWinzSpyEnabled");


			if (theApp.zSpyActive)
			{
				zerr->SetFilterLevel(theApp.zSpyLevel);
			}

		}

		this->Save();

	}

	CSettings::~CSettings()
	{
		DeleteAndClearMap(list);
	}
}
