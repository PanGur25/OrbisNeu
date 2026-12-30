// Actions with the found vobs: switch the collision, rename

namespace GOTHIC_ENGINE {

	int VobSearch::ToggleDynColl(int radius)
	{
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;
		Array<uint> arr; // already processed

		theApp.SetSelectedVob(NULL);
		zCVob* vob = NULL;
		zCZone* isZone = NULL;

		for (int i = 0; i < resultFound.GetNum(); i++)
		{
			vob = resultFound[i];

			isZone = dynamic_cast<zCZone*>(vob);

			if (vob && !isZone && !arr.HasEqual((uint)vob) && IsValidZObject(vob))
			{
				if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
				{
					continue;
				}

				arr.Insert((uint)vob);
				history.BeforeEdit(vob);
				vob->SetCollDetDyn(!vob->GetCollDetDyn());
				resultCount += 1;
			}

			isZone = NULL;
			vob = NULL;
		}

		return resultCount;
	}

	int VobSearch::RenameFound(int radius)
	{
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

		int type = vobSearch.renameOptions.type;
		int startNum = vobSearch.renameOptions.startNumber;

		for (int i = 0; i < resultFound.GetNum(); i++)
		{
			if (auto vob = resultFound.GetSafe(i))
			{
				if (vob->CastTo<oCItem>())
				{
					continue;
				}

				if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
				{
					continue;
				}

				zSTRING lastName = vob->GetObjectName();

				zSTRING name = "";

				// empty name
				if (type == 1)
				{
					//do nothing
				}
				else if (type == 2)
				{
					name = vobSearch.renameOptions.allName;
				}
				else if (type == 3)
				{
					name = vobSearch.renameOptions.prefixName + Z (startNum++);
				}

				//protect waypoints when name is empty
				if (auto wp = dynamic_cast<zCVobWaypoint*>(vob))
				{
					if (type == 1)
					{
						continue;
					}
				}

				history.BeforeEdit(vob);
				vob->SetVobName(name);
				resultCount += 1;

				RecalcWPBBox(vob);

				if (auto wp = dynamic_cast<zCVobWaypoint*>(vob))
				{
					wp->SetVobName(name);
					auto wpObj = ogame->GetWorld()->wayNet->GetWaypoint(lastName);

					if (wpObj)
					{
						wpObj->SetName(name);
					}
				}

				if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(vob))
				{
					if (pKey->cscam)
					{
						int index = -1;

						if (pKey->type == KF_CAM)
						{
							index = pKey->cscam->SearchCamKey(pKey);

							//cmd << "Rename: " << index << " all: " << pKey->cscam->GetNumCamKeys() << endl;
							if (index != -1)
							{
								theApp.camMan.OnRenameSplineKey(index, name);
							}
						}
						else
						{
							index = pKey->cscam->SearchTargetKey(pKey);

							if (index != -1)
							{
								theApp.camMan.OnRenameTargetKey(index, name);
							}
						}
					}
				}

				auto updateName = (onUpdateVobName)GetProcAddress(theApp.module, "UpdateVobName");
				Stack_PushString(GetVobName(vob));
				updateName((uint)vob);
			}
		}

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

		return resultCount;
	}
}
