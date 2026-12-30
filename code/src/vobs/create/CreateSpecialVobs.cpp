// Creates particles, items and lights

namespace GOTHIC_ENGINE {

	void VobCreator::CreatePFX(CString name)
	{
		zSTRING pfxName = zSTRING(name).Upper() + ".PFX";


		auto parent = theApp.GetSelectedVob();

		if (vobHierarchy.globalParent) parent = vobHierarchy.globalParent;

		if (parent && parent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return;
		};


		zCVob* pVob = new zCVob();
		zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
		zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();


		pos = pos + dir * 200;
		pVob->SetCollDet(FALSE);
		pVob->SetCollDetStat(FALSE);
		pVob->SetPositionWorld(pos);
		pVob->SetVisual(pfxName);
		//pVob->SetVobName(pfxName);
		InsertIntoWorld(pVob, parent);

		pVob->Release();
		
		theApp.SetSelectedVob(pVob, "CreatePFX");
	}

	oCItem* VobCreator::CreateItem(CString name)
	{

		auto parent = theApp.GetSelectedVob();

		if (vobHierarchy.globalParent) parent = vobHierarchy.globalParent;

		if (parent && parent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return NULL;
		};

		zSTRING itemName = zSTRING(name).Upper();

		int instance2 = parser->GetIndex(itemName);

		oCItem* pItem = dynamic_cast<oCItem*>((zCVob*)ogame->GetGameWorld()->CreateVob(zVOB_TYPE_ITEM, instance2));

		if (!pItem) {
			return NULL;
		}


		zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
		zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();


		/*
		if (theApp.options.GetIntVal("vobInsertItemLevel"))
		{
		zVEC3 levelVec = pos + dir * 150;
		levelVec.n[1] = pos[1];

		pItem->SetPositionWorld(levelVec);
		}
		else
		{
		pItem->SetPositionWorld(pos + dir * 150);
		}
		*/
		pItem->SetPositionWorld(pos + dir * 150);

		//ogame->GetGameWorld()->AddVob(pItem);

		OutFile("CreateItem: newVob: " + AHEX32((uint)pItem), true);


		InsertIntoWorld(pItem, parent);

		pItem->ResetXZRotationsWorld();
		pItem->Release();
		
		return pItem;

		//theApp.SetSelectedVob(pItem, "CreateItem");

	}

	zCVobLight* VobCreator::CreateLightVob(CString vobName, CString presetName)
	{
		auto parent = theApp.GetSelectedVob();
		if (vobHierarchy.globalParent)
			parent = vobHierarchy.globalParent;

		if (parent && parent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));
			return NULL;
		}

		zCVobLight* pVob = new zCVobLight();
		zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
		zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

		pos = pos + dir * 250;
		pVob->SetVobName(vobName.Upper());
		pVob->SetCollDet(FALSE);
		pVob->SetCollDetStat(FALSE);
		pVob->SetPhysicsEnabled(FALSE);

		if (presetName == "")
			lightEditor.UpdateLightPresetData(pVob->lightData);
		else
			pVob->SetByPreset(presetName);


#if ENGINE >= Engine_G2
		pVob->lightData.m_bCanMove = true;
#endif


		pVob->SetPositionWorld(pos);

		InsertIntoWorld(pVob, parent);

		pVob->Release();

		theApp.SetSelectedVob(pVob, "CreateLightVob");
	}
}
