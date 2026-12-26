// Search for vobs: does a vob match the conditions

namespace GOTHIC_ENGINE {

	void SpacerApp::PrepareSearchEntries(int regExOnFromUI)
	{
		searchEntries.clear();
		regExOn = regExOnFromUI;
		//cmd << "=== PrepareSearchEntries. Regex: " << regExOn << endl;
	}

	void SpacerApp::AddSearchEntry(CString fieldName, CString groupName, TPropEditType type, CString value, TSearchNumberType numberSearchType, int checkMoreThanZero)
	{
		SearchVobEntry newEntry;

		newEntry.fieldName = fieldName;
		newEntry.groupName = groupName;
		newEntry.type = type;
		newEntry.value = value;
		newEntry.patternSearch = std::regex(value, std::regex_constants::icase | std::regex_constants::optimize);
		newEntry.fastCheckValueInt = 0;
		newEntry.fastCheckValueFloat = 0.0f;
		newEntry.numberSearchType = numberSearchType;
		newEntry.checkMoreThanZero = checkMoreThanZero;

		// if we have bool or int, just convert input value (string) for real value (int) for fast checking in future
		if (type == PETbool || type == PETint || type == PETenum)
		{
			newEntry.fastCheckValueInt = newEntry.value.ToInt32();
		}
		else if (type == PETfloat)
		{
			newEntry.fastCheckValueFloat = newEntry.value.ToReal32();
		}
		
		/*cmd << fieldName << " | " << groupName << " | TPropEditType: " << type 
			<< " | Value: " << value 
			<< " | FastValueInt: " << newEntry.fastCheckValueInt
			<< " | FastValueFloat: " << newEntry.fastCheckValueFloat
			<< " | numberSearchType: " << newEntry.numberSearchType
			<< " | checkMoreThanZero: " << newEntry.checkMoreThanZero
			<< endl;*/
		

		searchEntries[fieldName] = newEntry;
	}

	bool SpacerApp::FastSearchVob_String(SearchVobEntry& entry, std::string value)
	{
		std::string valueSearch = entry.value;

		if (regExOn)
		{
			if (!std::regex_search(value, entry.patternSearch))
			{
				return false;
			}
		}
		else
		{
			//cmd << "'" << vobName.c_str() << "' | '" << valueSearch.c_str() << "'" << endl;

			if (value != valueSearch)
			{
				return false;
			}
		}

		return true;
	}

	bool SpacerApp::FastSearch_CheckIntValue(SearchVobEntry& entry, int& value)
	{
		if (entry.numberSearchType == TS_EQUALS)
		{
			if (value != entry.fastCheckValueInt)
			{
				return false;
			}
		}
		// <=
		else if (entry.numberSearchType == TS_LESSTHAN)
		{

			if (value >= entry.fastCheckValueInt ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}
		//>=
		else if (entry.numberSearchType == TS_MORETHAN)
		{

			if (value < entry.fastCheckValueInt ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}

		return true;
	}

	bool SpacerApp::FastSearch_CheckFloatValue(SearchVobEntry& entry, float& value)
	{
		if (entry.numberSearchType == TS_EQUALS)
		{
			if (value != entry.fastCheckValueFloat)
			{
				return false;
			}
		}
		// <=
		else if (entry.numberSearchType == TS_LESSTHAN)
		{

			if (value >= entry.fastCheckValueFloat ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}
		//>=
		else if (entry.numberSearchType == TS_MORETHAN)
		{

			if (value < entry.fastCheckValueFloat ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}

		return true;
	}

	// Fast checking of MOST usable fields in Search
	bool SpacerApp::SearchHandleVobByFastMethod(zCVob*& vob, int selectedCount, int fastSearchTypeMask)
	{
		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_NAME) != 0)
		{
			auto& entry = searchEntries["vobName"];
			std::string value = vob->GetVobName();

			if (!FastSearchVob_String(entry, value))
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_VISUAL) != 0)
		{
			auto& entry = searchEntries["visual"];
			std::string value = vob->GetVisual() ? vob->GetVisual()->GetVisualName() : "";

			if (!FastSearchVob_String(entry, value))
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_SHOW_VISUAL) != 0)
		{
			auto& entry = searchEntries["showVisual"];
			
			if (vob->showVisual != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_CD_STATIC) != 0)
		{
			auto& entry = searchEntries["cdStatic"];

			if (vob->collDetectionStatic != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_CD_DYNYAMIC) != 0)
		{
			auto& entry = searchEntries["cdDyn"];

			if (vob->collDetectionDynamic != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_STATIC_VOB) != 0)
		{
			auto& entry = searchEntries["staticVob"];

			if (vob->staticVob != entry.fastCheckValueInt)
			{
				return false;
			}
		}
#if ENGINE >= Engine_G2


		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_ANI_MODE) != 0)
		{
			auto& entry = searchEntries["visualAniMode"];

			if (vob->m_AniMode != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_ANI_MODE_STR) != 0)
		{
			auto& entry = searchEntries["visualAniModeStrength"];

			if (!FastSearch_CheckFloatValue(entry, vob->m_aniModeStrength))
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_FAR_CLIP_ZSCALE) != 0)
		{
			auto& entry = searchEntries["vobFarClipZScale"];

			if (!FastSearch_CheckFloatValue(entry, vob->m_fVobFarClipZScale))
			{
				return false;
			}
		}
#endif

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_VISUAL_CAM_ALIGN) != 0)
		{
			auto& entry = searchEntries["visualCamAlign"];

			if (vob->visualCamAlign != entry.fastCheckValueInt)
			{
				return false;
			}
		}


		resultFound.Insert(vob);
		return true;

	}

	bool SpacerApp::SearchHandleVob(zCVob*& vob, int selectedCount, int fastSearchTypeMask)
	{

		static auto compare = (compareVobs)GetProcAddress(theApp.module, "CompareVobs");
		static auto compareByNameOrVisual = (compareVobs)GetProcAddress(theApp.module, "CompareByNameOrVisual");

		if (!vob) return false;

		//if fastSearchTypeMask exists => Fast search
		if (fastSearchTypeMask > 0)
		{
			return SearchHandleVobByFastMethod(vob, selectedCount, fastSearchTypeMask);
			
			/*Stack_PushString(vobName);
			Stack_PushString(visualName);

			if (compareByNameOrVisual())
			{
				resultFound.Insert(vob);
				return true;
			}*/
		}

		zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
		arch->SetStringEOL(zSTRING("\n"));
		arch->WriteObject(vob);
		zSTRING archBuffer;
		arch->GetBufferString(archBuffer);

		Stack_PushString(archBuffer);

		arch->Close();
		zRELEASE(arch);

		

		if (compare())
		{
			resultFound.Insert(vob);
		}

		return true;
	}
}
