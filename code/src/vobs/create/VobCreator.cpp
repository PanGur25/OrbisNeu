// Creates vobs of any class

namespace GOTHIC_ENGINE {

	VobCreator vobCreator;

	void VobCreator::CreateNewFreepoint(CString classNameChar, CString nameVob, bool autoName, bool ground)
	{
		zSTRING className = classNameChar;
		zSTRING vobName = zSTRING(nameVob);


		auto parent = theApp.GetSelectedVob();

		if (vobHierarchy.globalParent) parent = vobHierarchy.globalParent;

		if (parent && parent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return;
		};



		zCVob* newvob = dynamic_cast<zCVob*>(zCObject::CreateNewInstance(className));

		if (newvob)
		{
			if (autoName)
			{
				newvob->SetVobName(GetNextFreePointName(vobName));
			}
			else
			{
				newvob->SetVobName(vobName);
			}


			zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
			zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

			newvob->SetPositionWorld(pos + dir * 200);


			InsertIntoWorld(newvob, parent);

			if (turnWpMode == TurnWpMode::RANDOM)
			{
				newvob->RotateLocalY(GetRandVal(0, 360));
			}
			else if (turnWpMode == TurnWpMode::AGAINST_CAMERA)
			{
				newvob->SetHeadingWorld(pos);
				newvob->RotateLocalY(180);
			}
			else if (turnWpMode == TurnWpMode::ON_CAMERA)
			{
				newvob->SetHeadingWorld(pos);
			}

			newvob->ResetXZRotationsWorld();
			newvob->Release();

			if (ground)
			{
				SetOnFloor(newvob);
			}

			theApp.SetSelectedVob(newvob, "CreateNewVob");
		}

	}


	bool VobCreator::CheckForUniqVobs(CString className)
	{
		bool foundUniqVob = false;


		//cmd << className << endl;
		if (className == "zCZoneVobFarPlaneDefault")
		{
			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();
			world->SearchVobListByClass(zCZoneVobFarPlaneDefault::classDef, resultList, 0);

			if (resultList.GetNumInList() > 0)
				foundUniqVob = true;
		}
		else if (className == "zCZoneZFogDefault")
		{
			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();
			world->SearchVobListByClass(zCZoneZFogDefault::classDef, resultList, 0);

			if (resultList.GetNumInList() > 0)
				foundUniqVob = true;
		}
		else if (className == "zCZoneReverbDefault")
		{
			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();
			world->SearchVobListByClass(zCZoneReverbDefault::classDef, resultList, 0);

			if (resultList.GetNumInList() > 0)
				foundUniqVob = true;
		}
		else if (className == "oCZoneMusicDefault")
		{
			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();
			world->SearchVobListByClass(oCZoneMusicDefault::classDef, resultList, 0);

			if (resultList.GetNumInList() > 0)
				foundUniqVob = true;
		}
		else if (className == "zCVobStartpoint")
		{
			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();
			world->SearchVobListByClass(zCVobStartpoint::classDef, resultList, 0);

			if (resultList.GetNumInList() > 0)
				foundUniqVob = true;
		}

		return foundUniqVob;
	}

	void VobCreator::CreateNewVob(CString classNamePtr, CString vobNamePtr, CString visual, int dyn, int stat, int isStaticVob, int aniMode, float aniModeStrength)
	{
		zSTRING className = zSTRING(classNamePtr);
		zSTRING vobName = zSTRING(vobNamePtr);
		zSTRING visualVob = zSTRING(visual);

		zCClassDef* classDef = zCObject::GetClassDef(classNamePtr);

		auto parent = theApp.GetSelectedVob();

		if (vobHierarchy.globalParent) parent = vobHierarchy.globalParent;


		if (parent && parent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return;
		};

		if (parent && (dynamic_cast<zCZone*>(parent)))
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return;
		};



		if (!classDef || classDef->IsAbstractClass())
		{

			print.PrintRed(GetLang("UNION_CANT_ABSTRACT"));

			return;
		}

		

		if (CheckForUniqVobs(className))
		{
			print.PrintRed(GetLang("OnlyOneVobCanBe"));
			return;
		}

		//check zCVob no 3DS or TGA
		if (className != "zCVob" && className != "zCMover")
		{
			if (visualVob.Length() > 0 && (visualVob.EndWith(".3DS") || visualVob.EndWith(".TGA")))
			{
				if (theApp.options.GetIntVal("bShowVobVisualWarn"))
				{
					print.PrintRed(GetLang("COMMON_WARN_NOT_USUAL_VISUAL"), 7);
				}
			}
		}
		
			
		bool flag = nextInsertBlocked;
		nextInsertBlocked = false;
		//std::cout << "Create a vob of the class " << className << std::endl;

		zCVob* newvob = dynamic_cast<zCVob*>(zCObject::CreateNewInstance(className));

		if (newvob)
		{

			

			OutFile("CreateNewVob: created a new vob with addr: " + AHEX32((uint)newvob), true);


			if (visual.Length() > 0 && dynamic_cast<zCZone*>(newvob))
			{
				//print.PrintRed(GetLang("NoVisualForSuchVob"));
				visual = "";
			}



			if (
				dynamic_cast<zCMover*>(newvob) ||
				dynamic_cast<zCVobWaypoint*>(newvob) ||
				dynamic_cast<zCVobSpot*>(newvob)
				)
			{
				if (vobName.Length() == 0)
				{
					print.PrintRed(GetLang("ENTER_NAME"));

					newvob->Release();
					return;
				}
			}


			auto vobSound = dynamic_cast<zCVobSound*>(newvob);

			if (
				dynamic_cast<zCZone*>(newvob)
				&& !vobSound
				)
			{
				stat = 0;
				dyn = 0;
				parent = NULL;
			}

			if (vobSound || dynamic_cast<zCVobStartpoint*>(newvob) || dynamic_cast<zCVobLight*>(newvob))
			{
				stat = 0;
				dyn = 0;
			}


			if (className == "zCVobSound")
			{
				auto soundVob = newvob->CastTo<zCVobSound>();

				if (soundVob)
				{
					vobSound->SetVobName(vobName);
					vobSound->SetSound(vobName);
					vobSound->soundRadius = 1500;
					vobSound->soundVolume = 100;
#if ENGINE >= Engine_G2
					vobSound->m_zBias = 0;
#endif
					vobSound->soundVolType = zCVobSound::zTSoundVolType::SV_SPHERE;
					vobSound->showVisual = true;
					vobSound->soundMode = zCVobSound::zTSoundMode::SM_RANDOM;
					vobSound->soundRandDelay = 30;
					vobSound->soundRandDelayVar = 15;
					
					
					/*vobSound->SetSoundVolume(vobSound->soundVolume);

					if (vobSound->soundVolType == zCVobSound::zTSoundVolType::SV_SPHERE)
					{
						vobSound->SetSoundRadius(vobSound->soundRadius);
					}
					else if (vobSound->soundVolType == zCVobSound::zTSoundVolType::SV_ELLIPSOID)
					{
						zTBBox3D bbox = vobSound->GetBBox3DWorld();
						bbox.Scale(zVEC3(1, 1, 1));
						vobSound->SetBBox3DWorld(bbox);
					}*/

					//vobSound->StopSound();
					//vobSound->StartSound(FALSE);
					//vobSound->DoSoundUpdate(1.0f);
				}
			}
			else
			{
				newvob->SetVobName(vobName);
			}

			

			zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
			zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();


			HandleVobTranslation(newvob, pos + dir * 250);

			if (visualVob.Length() > 0)
			{
				newvob->SetVisual(visualVob);
			}

			// Decals init settings
			if (newvob->GetVisual())
			{
				if (auto dec = newvob->GetVisual()->CastTo<zCDecal>())
				{
					newvob->SetHeadingWorld(pos);
					newvob->RotateLocalY(180);
					dec->decal2Sided = true;
					dec->SetDecalDim(150, 150);
					dec->decalMaterial->rndAlphaBlendFunc = zRND_ALPHA_FUNC_BLEND;

				}
			}

			//rx_light
			if (auto vobLight = newvob->CastTo<zCVobLight>())
			{
				newvob->SetCollDet(FALSE);
				newvob->SetSleeping(TRUE);
				newvob->SetPhysicsEnabled(FALSE);
#if ENGINE >= Engine_G2
				vobLight->lightData.m_bCanMove = true;
#endif
				vobLight->SetPositionWorld(vobLight->GetPositionWorld());
			}

			newvob->ResetXZRotationsWorld();
			newvob->SetCollDetDyn(dyn);
			newvob->SetCollDetStat(stat);
			newvob->SetStaticVob(isStaticVob);
#if ENGINE >= Engine_G2
			newvob->m_AniMode = (zTAnimationMode)aniMode;
			newvob->m_aniModeStrength = aniModeStrength;
#endif
		

			selectNextVobForce = true;

			InsertIntoWorld(newvob, parent);

			newvob->Release();


			OutFile("CreateNewVob: after insert into world: " + AHEX32((uint)newvob), false);

		
			theApp.SetSelectedVob(newvob, "CreateNewVob");
		}
		else
		{
			cmd << "Creation Vob fail!!!!!!" << endl;
		}

		nextInsertBlocked = flag;

		if (GetSelectedTool() != TM_ONEMODE)
			SetSelectedTool(TM_TRANSLATE);

	}

	void VobCreator::OnCreateVob(zCVob* vob, bool select)
	{
		if (vob)
		{

			CALL_OnCreateVob(vob);


			//OutFile("OnCreateVob: vob: " + Z AHEX32((uint)vob) + Z " select: " + Z select, true);

			static auto addNode = (addNewVob)GetProcAddress(theApp.module, "OnVobInsert");

			nextInsertionIsTempPfx = false;

			Stack_PushString(vob->_GetClassDef()->className);
			Stack_PushString(GetVobName(vob));



			if (vob->GetParent() == 0)
			{
				zSTRING name = GetVobName(vob);

				if (name.Lower().Contains(".pfx"))
				{
					nextInsertionIsTempPfx = true;
				}
			}

			theApp.restorator.AddNewVobPos(vob);
			history.OnCreate(vob);

			addNode((uint)vob, vob->GetParent(), waynetEditor.selectedWpForCreateIsBlocked, (int)select);
		}

	}
}
