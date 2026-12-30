// Engine hooks: a visual is set to a vob

namespace GOTHIC_ENGINE {

#if ENGINE <= Engine_G1A
	HOOK ivk_zCVob_SetVisual AS(&zCVob::SetVisual, &zCVob::SetVisual_Union);
	void zCVob::SetVisual_Union(const zSTRING& name)
	{
		if (!name.Length() || s_ignoreVisuals)
			return;

		helperMeshes.GiveFlagBack(this);

		// Working with copy of the name
		zSTRING sName = name;

		if (theApp.options.GetIntVal("bFixBadNamesOnLoad") && sName.Length() > 0)
		{
			// Spaces trim
			if (sName.EndWith(' ') || sName.StartWith(' '))
			{
				cmd << "Remove symbol 'space' in name: '" << sName << "'" << endl;

				CString text = GetLang("MSG_LOAD_AUTOFIX_SPACE_IN_NAME");
				text += "'" + A sName.ToChar() + "'";
				PrintInfoWinMessage(text, "#0000FF");

				sName.TrimLeft(' ');
				sName.TrimRight(' ');
			}

			// 3DS in the middle
			if (this->GetVobType() != zVOB_TYPE_LEVEL_COMPONENT)
			{
				zSTRING sUpper = sName;
				sUpper.Upper();

				if (sUpper.Contains(".3DS") && !sUpper.EndWith(".3DS"))
				{
					int pos = sUpper.Search(".3DS", 1);
					if (pos != -1)
					{
						CString originalName = sName;
						sName.Delete(pos + 4, sName.Length() - (pos + 4));

						CString text = GetLang("MSG_LOAD_AUTOFIX_3DS_END");
						text += "'" + originalName + "' => '" + sName.ToChar() + "'";
						PrintInfoWinMessage(text, "#0000FF");
						cmd << text << endl;
					}
				}
			}
		}


		THISCALL(ivk_zCVob_SetVisual)(sName);
		missingVisuals.Check(this, sName);
	}
#elif ENGINE == Engine_G2A

	// Checks if a visual exists and outputs the error in Info Windows
	HOOK ivk_zCVob_SetVisual AS(&zCVob::SetVisual, &zCVob::SetVisual_Union);
	void zCVob::SetVisual_Union(const zSTRING& visualFileName)
	{
		if (visualFileName.IsEmpty())	return;
		if (GetIgnoreVisuals())			return;

		helperMeshes.GiveFlagBack(this);

		zSTRING s(visualFileName);
		s.Upper();

		if (theApp.options.GetIntVal("bFixBadNamesOnLoad") && s.Length() > 0)
		{
			if (s.EndWith(' ') || s.StartWith(' '))
			{
				cmd << "Remove symbol 'space' in name: '" << s << "'" << endl;

				CString text = GetLang("MSG_LOAD_AUTOFIX_SPACE_IN_NAME");

				text += "'" + A s.ToChar() + "'";

				PrintInfoWinMessage(text, "#0000FF");

				s.TrimLeft(' ');
				s.TrimRight(' ');
			}

			if (this->GetVobType() != zVOB_TYPE_LEVEL_COMPONENT && s.Contains(".3DS"))
			{
				if (!s.EndWith(".3DS"))
				{

					int pos = s.Search(".3DS");

					//cmd << "Fix .3DS in : '" << s << "'";

					CString originalName = s;

					if (pos != -1)
					{
						s.Delete(pos + 4, s.Length() - (pos + 4));
					}

					//cmd << " => Result: '" << s << "'" << endl;

					CString text = GetLang("MSG_LOAD_AUTOFIX_3DS_END");

					text += "'" + originalName + "' => '" + s.ToChar() + "'";

					PrintInfoWinMessage(text, "#0000FF");

					cmd << text << endl;
				}
			}
		}
		
		/*if (GetVisual())
		{
			cmd << "'" << s << "'" << " -> '" << GetVisual()->GetVisualName() << "'" << endl;
		}*/
		
		if (GetVisual())
			if (GetVisual()->GetVisualName() == s)
				return;

		zCVisual* newVisual = zCVisual::LoadVisual(s);

		if (!newVisual)
		{
			
			zERR_FAULT("D: (zCVob::SetVisual): could not load visual '" + visualFileName + "' for vobName '" + GetVobName() + "' of class '" + GetClassDef()->className + "'");


			if (this->GetVobType() != zVOB_TYPE_LEVEL_COMPONENT && this->GetVobType() != zTVobType::zVOB_TYPE_ITEM)
			{
				theApp.foundBadVisualNoExist = true;

				zSTRING message = GetLang("MSG_LOAD_NO_VISUAL_FOUND") + ": '";

				PrintInfoWinMessage(message
					+ visualFileName
					+ "' | vobName '"
					+ GetVobName()
					+ "' | class '"
					+ GetClassDef()->className
					+ "'");
			}
		};

		// ein bereits vorhandenes Visual nicht loeschen, falls kein neues da ist
		if (newVisual)
		{
			if (newVisual != GetVisual())
			{
				SetVisual(newVisual);
			};

			newVisual->Release();
		};

		missingVisuals.Check(this, s);
	}
#endif
}
