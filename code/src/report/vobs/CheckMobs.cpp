// Error report, vobs: mobs

namespace GOTHIC_ENGINE {

	bool ErrorReport::CheckMob(zCVob* vob)
	{
		if (auto pMob = vob->CastTo<oCMobContainer>())
		{
			if (pMob->focusNameIndex == 0 || pMob->focusNameIndex == -1 || pMob->name.IsEmpty())
			{
				AddVobEntry(ERROR_REPORT_TYPE_INFO, ERROR_REPORT_PROBLEM_TYPE_EMPTY_NAME_MOB_FOCUS, vob, vob->_GetClassDef()->className);
			}

			if (pMob->pickLockStr.Length() > 0)
			{
				std::string strCheck = pMob->pickLockStr.Upper();

				if (ContainsSymbolsOtherThanRL(strCheck))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_MOBCONT_BAD_LOCKSTRING, vob, vob->_GetClassDef()->className);
				}
			}

			if (pMob->locked)
			{
				if (pMob->pickLockStr.Length() == 0 && pMob->keyInstance.Length() == 0)
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_MOBCONT_CLOSED_NO_KEY, vob, vob->_GetClassDef()->className);
				}
			}
			else
			{
				if (pMob->pickLockStr.Length() > 0 || pMob->keyInstance.Length() > 0)
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_MOBCONT_NOT_CLOSED, vob, vob->_GetClassDef()->className);
				}
			}
		}

		if (auto pMobInter = vob->CastTo<oCMobInter>())
		{
			auto useWithItem = pMobInter->useWithItem;

			if (useWithItem.Length() > 0)
			{
				if (!IsItemExistsInScript(useWithItem))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_BAD_USE_WITHITEM, vob, useWithItem);
				}
			}

			auto triggerName = pMobInter->triggerTarget;

			if (triggerName.Length() > 0)
			{
				if (!FindVobByName(triggerName))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_BAD_TRIGGER, vob, triggerName);
				}
			}

			auto condFunc = pMobInter->conditionFunc;

			if (condFunc.Length() > 0)
			{
				if (!parser->GetSymbol(condFunc))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_BAD_COND_FUNC, vob, condFunc);
				}
			}

			auto onStateFunc = pMobInter->onStateFuncName;

			if (onStateFunc.Length() > 0)
			{
				if (theApp.isNewBalanceMod && onStateFunc == "RX_AUTOCHEST")
				{
					return false;
				}

				if (!parser->GetSymbol(onStateFunc + "_S0")
					&& !parser->GetSymbol(onStateFunc + "_S1")
					&& !parser->GetSymbol(onStateFunc + "_S2")
					&& !parser->GetSymbol(onStateFunc + "_S3")
					&& !parser->GetSymbol(onStateFunc + "_S4")
				)
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_BAD_ON_STATE_FUNC, vob, onStateFunc);
				}
			}
		}

		if (auto pMobCommon = vob->CastTo<oCMOB>())
		{
			auto focusName = pMobCommon->name;

			if (!focusName.IsEmpty())
			{
				if (!parser->GetSymbol(focusName))
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_FOCUS_NAME, vob, focusName);
				}
			}

			if (!pMobCommon->collDetectionDynamic && pMobCommon->showVisual && !pMobCommon->CastTo<oCMobSwitch>())
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_MOB_NO_COLL, vob, GetVobNameSafe(pMobCommon));
			}
		}

		if (auto pLock = vob->CastTo<oCMobLockable>())
		{
			auto keyName = pLock->keyInstance;

			if (keyName.Length() > 0)
			{
				if (!IsItemExistsInScript(keyName))
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_KEY_INSTANCE, vob, keyName);
				}
			}
		}

		return true;
	}

	void ErrorReport::CheckMobBed(zCVob* vob)
	{
		if (auto pMob = vob->CastTo<oCMobBed>())
		{
			if (pMob->focusNameIndex == 0 || pMob->focusNameIndex == -1 || pMob->name.IsEmpty())
			{
				AddVobEntry(ERROR_REPORT_TYPE_INFO, ERROR_REPORT_PROBLEM_TYPE_EMPTY_NAME_MOB_FOCUS, vob, vob->_GetClassDef()->className);
			}
		}
	}

	void ErrorReport::CheckMobContainer(zCVob* vob, ErrorReportNames& names)
	{
		if (auto mobCont = vob->CastTo<oCMobContainer>())
		{
			auto mobName = mobCont->GetVobName();

			if (mobName.Length() > 0)
			{
				if (!names.containers.IsInList(mobName))
				{
					names.containers.InsertEnd(mobName);
				}
				else
				{
					AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_NOT_UNIQ_NAME, vob, mobName + " (oCMobContainer)");
				}
			}

			auto contains = mobCont->contains;

			if (contains.Length() > 0)
			{
				if (contains.HasWord(" "))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_SPACES_CONTAINER, vob, mobName);
				}

				if (contains.HasWord(",,"))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINER_BAD_SYMBOLS, vob, ",,");
				}
				else if (contains.HasWord(";"))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINER_BAD_SYMBOLS, vob, ";");
				}
				else if (contains.HasWord("."))
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINER_BAD_SYMBOLS, vob, ".");
				}

				if (!contains.HasWord(','))
				{
					if (!contains.HasWord(':'))
					{
						if (!IsItemExistsInScript(contains))
						{
							AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINTER_ITEM, vob, contains);
						}
					}
					else
					{
						auto innerSplit = Split(contains, ':');

						if (innerSplit.GetNum() == 2)
						{
							auto word = innerSplit[0];

							//cmd << "Check item: '" << word << "'" << endl;

							if (!IsItemExistsInScript(word))
							{
								//cmd << "\tNOT FOUND" << endl;

								AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINTER_ITEM, vob, word);
							}
						}
					}
				}
				else
				{
					auto split = Split(contains, ',');

					for (int j = 0; j < split.GetNumInList(); j++)
					{
						auto str = split[j];

						str.TrimLeft(' ');
						str.TrimRight(' ');

						if (str.HasWord(':'))
						{
							auto innerSplit = Split(str, ':');

							if (innerSplit.GetNum() == 2)
							{
								auto word = innerSplit[0];

								if (!IsItemExistsInScript(word))
								{
									AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINTER_ITEM, vob, word);
								}
							}
						}
						else
						{
							if (!IsItemExistsInScript(str))
							{
								AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_CONTAINTER_ITEM, vob, str);
							}
						}
					}
				}
			}
		}
	}
}
