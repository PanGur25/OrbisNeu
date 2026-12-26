// Error report, vobs: kind of the vob and its visual

namespace GOTHIC_ENGINE {

	bool ErrorReport::CheckVobKind(zCVob* vob, int autoFix)
	{
		if (auto pBadVob = vob->CastTo<zCVobLevelCompo>())
		{
			return false;
		}

#if ENGINE >= Engine_G2

		else if (vob->m_fVobFarClipZScale < 0.0f || vob->m_fVobFarClipZScale >= 3.01f)
		{
			if (autoFix)
			{
				if (vob->m_fVobFarClipZScale > 3)
				{
					vob->m_fVobFarClipZScale = 2.0f;
					cmd << "Fixing vobFarClipZScale, set to 2.0: " << WHEX32((int)vob) << " " << vob->GetVobName() << endl;
				}
				else
				{
					vob->m_fVobFarClipZScale = 1.0f;
					cmd << "Fixing vobFarClipZScale, set to 1.0: " << WHEX32((int)vob) << " " << vob->GetVobName() << endl;
				}
			}
			else
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_BAD_ZFARVOB, vob, vob->GetVobName());
			}
		}
#endif //
		else if (auto pItem = vob->CastTo<oCItem>())
		{
			if (!pItem->visual)
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_ITEM_NO_VISUAL, vob, pItem->GetInstanceName());
			}

			if (pItem->HasChildren())
			{
				AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_ITEM_CANT_BE_PARENT, vob, pItem->GetInstanceName());
			}

			// NOPE IT IS OK, ITEM CAN BE IN PARENT
			/*
			if (pItem->HasParentVob())
			{
				if (auto pParentVob =  pItem->GetParentVob())
				{
					auto pTrigger = pParentVob->CastTo<zCMover>();
					auto pCompo = pParentVob->CastTo<zCVobLevelCompo>();

					if (!pTrigger && !pCompo)
					{
						AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_ITEM_PARENT, vob, pItem->GetInstanceName());
					}
				}
			}
			*/
		}
		else if (vob->GetClassDef() == zCVob::classDef)
		{
			if (!vob->visual)
			{
				if (vob->GetVobName() == "VOB_SPACER_CAMERA_START")
				{
					return false;
				}

				AddVobEntry(ERROR_REPORT_TYPE_INFO, ERROR_REPORT_PROBLEM_TYPE_ZCVOB_EMPTY_VISUAL, vob, vob->GetVobName());
			}
			else
			{
				if (auto visual = vob->visual->CastTo<zCParticleFX>())
				{
					if (vob->HasChildren())
					{
						AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_PFX_CANT_BE_PARENT, vob, vob->GetVobName());
					}

					if (vob->GetCollDetDyn())
					{
						if (autoFix)
						{
							vob->SetCollDetDyn(FALSE);
							cmd << "Fixing DynColl for PFX: " << WHEX32((int)vob) << " " << vob->GetVobName() << endl;
						}
						else
						{
							AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_PFX_CANT_HAVE_DYNCOLL, vob, vob->visual->GetVisualName());
						}
					}
				}
			}
		}

		return true;
	}

	void ErrorReport::CheckVobVisual(zCVob* vob, int autoFix)
	{
		if (vob->visual)
		{
			zSTRING visName = vob->visual->GetVisualName();
			zSTRING name = vob->GetVobName();

			auto pItem = vob->CastTo<oCItem>();

			if (!pItem && name.Length() > 0)
			{
				size_t lastindex = visName.SearchReverse(".");
				zSTRING visNameWork = visName;

				zSTRING rawname = visNameWork.Cut(lastindex, visNameWork.Length() - lastindex);

				//cmd << visName << ";" << name << ";" << rawname << endl;

				if (visName == name || name == rawname)
				{
					zCTrigger* trigVob = vob->CastTo<zCTrigger>();

					if (!trigVob)
					{
						if (autoFix)
						{
							cmd << "Fixing name == visual: " << WHEX32((int)vob) << " " << vob->GetVobName() << endl;
							vob->SetObjectName("");
						}
						else
						{
							AddVobEntry(ERROR_REPORT_TYPE_INFO, ERROR_REPORT_PROBLEM_TYPE_NAME_IS_VISUAL, vob, name);
						}
					}
				}
			}

			if (!pItem && visName.Length() > 0)
			{
				int lastIndexOf = visName.SearchReverse(".");
				int length = visName.Length();

				//cmd << "Visual: " << visName << " Index: " << lastIndexOf << " Length: " << length << endl;

				if (visName.Contains(" "))
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_VISUAL_SPACE, vob, visName);
				}
				else
				{
					Stack_PushString(visName);

					static auto callFunc = (intFuncPointer)GetProcAddress(theApp.module, "Utils_IsOnlyLatin");

					if (callFunc() == FALSE
						|| !visName.HasWord(".")
						|| (length - 1 - lastIndexOf) != 3
						|| visName.HasWord(";")
						|| visName.HasWord(",")
						|| visName.HasWord("!")
						|| visName.HasWord("=")
						)
					{
						AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_BAD_VISUAL_SYMBOLS, vob, visName);
					}
				}

				if ((visName.Upper().Contains(".TGA")))
				{
					if (vob->GetCollDetDyn())
					{
						AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_TGA_DYNCOLL, vob, vob->visual->GetVisualName());
					}

					/*if (auto pVisual = vob->GetVisual())
					{
						if (auto pDecal = pVisual->CastTo<zCDecal>())
						{
							if (pDecal->decalMaterial)
							{
								if (pDecal->decalMaterial->GetAlphaBlendFunc() == zRND_ALPHA_FUNC_NONE)
								{
									AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_DECAL_BAD_BLEND, vob, GetVobName(vob));
								}
							}
						}
					}*/
				}
			}
		}
	}
}
