// Search for vobs: list of the classes, common data

namespace GOTHIC_ENGINE {

	const zSTRING	LIST_SEP = "----------";
	const zSTRING	LIST_ABSTRACT = "[abstract class]";
	const zSTRING	LIST_CORRUPT = "[corrupt class]";
	const zSTRING	LIST_SCRIPTED = "(scripted)";
	const char		LIST_PREFIX = '.';
	const char		LIST_POSTFIX = ' ';

	// Classes forbidden for conversion: vobs of these classes (and their
	// subclasses) can neither be a conversion source nor a conversion target.
	static bool IsConvertForbiddenClass(zCClassDef* classDef)
	{
		static const char* forbidden[] = {
			"zCZone",
			"zCVobWaypoint",
			"zCVobSpot",
			"zCVobStartpoint",
			"zCVobLight",
			"zCCSCamera",
			"zCCamTrj_KeyFrame",
			"oCDummyVobGenerator",
			"oCVisualFX",
			"zCEarthquake",
			"zCMusicControler",
			"zCVobLensFlare",
			"zCVobScreenFX",
			"zCVobStair",
			"zCTouchAnimate",
			"zCTouchAnimateSound",
			"zCTouchDamage",
			"zCVobLevelCompo",
		};

		if (!classDef)
		{
			return false;
		}

		// walk the hierarchy up: subclasses of a forbidden class are forbidden too
		for (zCClassDef* cd = classDef; cd != NULL; cd = cd->GetBaseClassDef())
		{
			for (int i = 0; i < (int)(sizeof(forbidden) / sizeof(forbidden[0])); i++)
			{
				if (cd->GetClassName_() == forbidden[i])
				{
					return true;
				}
			}
		}

		return false;
	}

	

	std::map<CString, SearchVobEntry> searchEntries;
	bool regExOn = false;

	// conversion debug log counter: log the first N vobs in detail,
	// the rest only in aggregate (otherwise the console overflows)
	int convertDbgCount = 0;
	const int CONVERT_DBG_LIMIT = 3;

	void SpacerApp::SearchSelectVob(zCVob* pickedVob)
	{
		if (!pickedVob || dynamic_cast<zCVobLevelCompo*>(pickedVob))
		{
			// dialog leer
			search.cur_vob = NULL;
			search.cur_vob_convert = NULL;
			Stack_PushString("");
		}
		else
		{

			zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
			arch->SetStringEOL(zSTRING("\n"));
			arch->WriteObject(pickedVob);
			zSTRING archBuffer;
			arch->GetBufferString(archBuffer);

			Stack_PushString(archBuffer);

			arch->Close();
			zRELEASE(arch);

		}
	}

	void SpacerApp::SearchFillVobClass(CString vobClass, bool isNewType)
	{
		bool debug = false; // debug output to console

		if (isNewType)
		{

			if (search.cur_vob_convert)
			{
				zRELEASE(search.cur_vob_convert);
			}

			search.cur_vob_convert = (zCVob*)zCObject::CreateNewInstance(vobClass);

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass: set target class='" << vobClass.ToChar()
					<< "' cur_vob_convert=" << (int)search.cur_vob_convert << endl;

			// important: SearchSelectVob(NULL) clears both search.cur_vob and
			// search.cur_vob_convert - do not call it for an empty/uncreatable class,
			// otherwise the original search class gets destroyed
			if (search.cur_vob_convert)
				SearchSelectVob(search.cur_vob_convert);
			else
				Stack_PushString("");
		}
		else
		{
			if (search.cur_vob)
			{
				zRELEASE(search.cur_vob);
			}

			search.cur_vob = (zCVob*)zCObject::CreateNewInstance(vobClass);

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass: set source class='" << vobClass.ToChar()
					<< "' cur_vob=" << (int)search.cur_vob << endl;

			if (search.cur_vob)
				SearchSelectVob(search.cur_vob);
			else
				Stack_PushString("");
		}



	}

	CString Characters(char ch, int anzahl)
	{
		CString newStr = "";
		for (int i = 0; i < anzahl; i++)
		{
			newStr += ch;
		}
		return newStr;
	}


	void BuildClassHierarchySearch(zCClassDef *parentClassDef, int depth)
	{
		static auto callFunc = (callVoidFunc)GetProcAddress(theApp.module, "AddSubClassConvert");

		depth++;
		CString baseName;
		CString s;


		for (int i = 0; i < zCClassDef::GetNum(); i++)
		{
			zCClassDef* classDef = zCClassDef::GetClassDefByIndex(i);

			if (classDef->GetBaseClassDef() == parentClassDef) {

				// forbidden classes are not offered as conversion targets;
				// their subclasses are forbidden too, so do not recurse
				if (IsConvertForbiddenClass(classDef))
				{
					continue;
				}

				zBOOL baseOK;
				if (classDef->GetBaseClassDef())
				{
					baseName = A classDef->GetBaseClassDef()->GetClassName_();
baseOK = (baseName == A classDef->GetBaseClassName());
				}
				else {
				baseOK = (classDef->GetBaseClassName() == "NULL");
				};

				s = A classDef->GetClassName_();
				if (!baseOK) s = s + A LIST_POSTFIX + A LIST_CORRUPT;

				if (classDef->IsAbstractClass()) s = s + A LIST_POSTFIX + A LIST_ABSTRACT;
				if (classDef->IsScriptedClass()) s = s + A LIST_POSTFIX + A LIST_SCRIPTED;

				s = A Characters(LIST_PREFIX, depth * 2 - 2) + s;


				Stack_PushString(s);
				callFunc();

				BuildClassHierarchySearch(classDef, depth);
			};
		};
	}

	void SpacerApp::SearchGetSubClasses(CString className)
	{

		static auto callFunc = (callVoidFunc)GetProcAddress(theApp.module, "AddSubClassConvert");

		if (search.cur_vob)
		{
			int c = 0;
			zBOOL found = FALSE;
			zCClassDef* vobClass = 0;
			while (c < zCClassDef::GetNum() && !found)
			{
				vobClass = zCClassDef::GetClassDefByIndex(c);
				found = zBOOL(A vobClass->GetClassName_() == className);
				if (!found) c++;
			}

			if (found)
			{
				int entryCount = 0;

				// the class itself: skip if forbidden for conversion
				if (!IsConvertForbiddenClass(vobClass))
				{
					Stack_PushString(vobClass->GetClassName_());
					callFunc();
					entryCount++;
				}

				Stack_PushString("--------up-classing-------");
				callFunc();
				entryCount++;

				int count = 0;
				zCClassDef* classDef = vobClass;
				while (classDef && classDef != zCVob::classDef)
				{
					classDef = classDef->GetBaseClassDef();
					if (classDef) count++;
				};

				int ins_pos = entryCount;
				classDef = vobClass;
				CString s;
				while (classDef && classDef != zCVob::classDef)
				{
					classDef = classDef->GetBaseClassDef();
					if (classDef)
					{
						count--;

						// forbidden base classes are not offered as targets
						if (IsConvertForbiddenClass(classDef))
						{
							continue;
						}

						s = Characters(LIST_PREFIX, count * 2) + A classDef->GetClassName_();
						if (classDef->IsAbstractClass()) s = s + A LIST_ABSTRACT;

						entryCount++;
						Stack_PushString(s);
						callFunc();
					}
				}

				Stack_PushString("--------down-classing-------");
				callFunc();

				BuildClassHierarchySearch(vobClass, 1);
			}

		}
	}

	zCArray<zCVob*> resultFound;
	zCVob* currentConvertVob = NULL;
	zCVob* currentConvertNewVob = NULL;
}
