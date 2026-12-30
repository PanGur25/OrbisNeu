// The selected mover or trigger: its form in the interface, the keys on the screen

namespace GOTHIC_ENGINE {

	TriggerEditor triggerEditor;

	typedef void(*createTriggerForm)(int, int, int, int);
	typedef void(*addTargetListToForm)(int);
	typedef void(*selectMoversTab)();
	typedef void(*addActionTypeMover)(char*);

	static zCView* pViewTrigger = NULL;

	void TriggerEditor::Trigger_DrawKey(int key, zVEC3 pos)
	{
		
		int sx, sy;

		if (!pViewTrigger)
		{
			pViewTrigger = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
			pViewTrigger->SetPos(0, 0);

			screen->InsertItem(pViewTrigger);
		}


		sx = 120;
		sy = screen->any(screen->nax(sx));

		zCCamera* cam = ogame->GetCamera();

		zVEC3 iconPosition = pos + zVEC3(0.0f, 120, 0.0f);
		zVEC3 viewPos = cam->GetTransform(zTCamTrafoType::zCAM_TRAFO_VIEW) * iconPosition;
		zCWorld* wld = ogame->GetWorld();

		int x, y;
		cam->Project(&viewPos, x, y);

		if (viewPos[2] > cam->nearClipZ) {
			int px = pViewTrigger->anx(x);
			int py = pViewTrigger->any(y);

			bool isWrong = sx <= 0 || sx >= 8192 || sy <= 0 || sy >= 8192 || px <= 0 || px >= 8192 || py <= 0 || py >= 8192;
			bool isWrong2 = (px + sx <= 0) || (px + sx >= 8192) || (py + sy <= 0) || (py + sy >= 8192);
			if (!isWrong && !isWrong2) {

				pViewTrigger->SetFontColor(zCOLOR(211, 202, 24));
				pViewTrigger->Print(px, py, Z key);
			}
		}
	}

	void TriggerEditor::TriggerLoop()
	{

		if (pViewTrigger)
		{
			pViewTrigger->ClrPrintwin();
		}

		if (!moverVob) return;


		m_kf_pos = moverVob->GetActKeyframe();
		
		auto callFunc = (callIntInt)GetProcAddress(theApp.module, "Trigger_UpdateKeys");
		callFunc(m_kf_pos, moverVob->keyframeList.GetNumInList());


		
		if (!theApp.options.GetIntVal("showMoverKeysVisually"))
		{
			return;
		}

		

		zCArray<zVEC3> positions;

		// draw key number
		for (int i = 0; i < moverVob->keyframeList.GetNumInList(); i++)
		{
			auto key = moverVob->keyframeList.GetSafe(i);

			Trigger_DrawKey(i, key.pos);

			positions.InsertEnd(key.pos);

			
		}

		// lines between keys
		for (int i = 0; i < positions.GetNumInList() - 1; i++)
		{
			zlineCache->Line3D(positions.GetSafe(i), positions.GetSafe(i+1), GFX_YELLOW, FALSE);


			zlineCache->Line3D(positions.GetSafe(i), positions.GetSafe(i) + zVEC3(0, 50, 0), GFX_YELLOW, FALSE);
		}

		// vertical lines
		for (int i = 0; i < positions.GetNumInList(); i++)
		{
			zlineCache->Line3D(positions.GetSafe(i), positions.GetSafe(i) + zVEC3(0, 50, 0), GFX_YELLOW, FALSE);
		}

		
		
	}

	void TriggerEditor::SetMover()
	{

		//cmd << "SetMover" << endl;

		CollectTargetListTrigger();

		if (theApp.options.GetIntVal("selectVobTab") && (dynamic_cast<zCTriggerBase*>(theApp.pickedVob) || dynamic_cast<zCPFXControler*>(theApp.pickedVob)))
		{
			(selectMoversTab)GetProcAddress(theApp.module, "SelectMoversTab")();
		}

		if (moverVob)
		{

			m_kf_pos = moverVob->GetActKeyframe();
			auto createTrigger = (createTriggerForm)GetProcAddress(theApp.module, "CreateTriggerForm");

			Stack_PushString(GetVobClassName(moverVob));

			Stack_PushString(GetCleanVobName(moverVob));
			createTrigger(m_kf_pos, moverVob->keyframeList.GetNumInList(), moverVob->GetCollDetDyn(), moverVob->GetCollDetStat());
		}
		else if (triggerVob)
		{
			auto createTrigger2 = (callVoidFunc)GetProcAddress(theApp.module, "CreateTriggerFormEmptyRealTrigger");

			Stack_PushString(GetVobClassName(triggerVob));
			Stack_PushString(GetCleanVobName(triggerVob));
			createTrigger2();
			
		}
		else if (triggerBaseVob)
		{
			auto createTrigger2 = (callVoidFunc)GetProcAddress(theApp.module, "CreateTriggerFormEmptyRealTrigger");

			Stack_PushString(GetVobClassName(triggerBaseVob));
			Stack_PushString(GetCleanVobName(triggerBaseVob));
			createTrigger2();
		}
		else if (theApp.pickedVob->CastTo<oCMobInter>() || theApp.pickedVob->CastTo<zCTriggerUntouch>() || theApp.pickedVob->CastTo<zCPFXControler>()
			||  theApp.pickedVob->CastTo<zCMessageFilter>())
		{
			auto createTrigger2 = (callVoidFunc)GetProcAddress(theApp.module, "CreateTriggerFormEmpty");

			Stack_PushString(GetVobClassName(theApp.pickedVob));
			Stack_PushString(GetCleanVobName(theApp.pickedVob));
			createTrigger2();
		}
		else
		{
			auto cleanTriggerForm = (voidFuncPointer)GetProcAddress(theApp.module, "CleanTriggerForm");
			cleanTriggerForm();
			return;
		}


		auto addActionType = (callVoidFunc)GetProcAddress(theApp.module, "AddActionTypeMover");


		zCEventCore* eventCore = new zCEventCore((zCEventCore::zTEventCoreSubType)0);
		int num_types = eventCore->MD_GetNumOfSubTypes();
		zSTRING s;
		for (int i = 0; i<num_types; i++)
		{
			s = eventCore->MD_GetSubTypeString(i);
			Stack_PushString(s);
			addActionType();
		}

		zRELEASE(eventCore);



		auto addTargetToList = (addTargetListToForm)GetProcAddress(theApp.module, "AddTargetToList");

		//std::cout << "Union: targetVobList count: " << targetVobList.GetNumInList() << std::endl;


		if (targetVobList.GetNumInList() > 0)
		{
			for (int i = targetVobList.GetNumInList() - 1; i >= 0; i--)
			{
				Stack_PushString(GetVobName(targetVobList[i]));
				addTargetToList((uint)targetVobList[i]);
			}
		}







	}
}
