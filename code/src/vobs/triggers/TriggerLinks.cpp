// Who triggers whom, and sending of an event by hand

namespace GOTHIC_ENGINE {

	class zCVobCallback_CollectEventList : public zCVobCallback
	{
		zCVob*					vob;
		zCList<zCVob>*			sources;
	public:

		zCVobCallback_CollectEventList() { sources = 0; };
		virtual ~zCVobCallback_CollectEventList() { sources = 0; };

		void Init(zCList<zCVob>* _sources, zCVob* _vob)
		{
			vob = _vob;
			sources = _sources;
		};


		virtual void HandleVob(zCVob* checkVob, void *callbackData)
		{
			if (!vob) return;


			zSTRING triggerTarget = "";
			if (checkVob->GetTriggerTarget(0)) triggerTarget = checkVob->GetTriggerTarget(0)->ToChar();

			if (sources && !triggerTarget.IsEmpty() && triggerTarget == vob->GetVobName())
			{
				checkVob->AddRef();
				sources->Insert(checkVob);
			};
		};
	};

	void TriggerEditor::SendTrigger(int actionIndex)
	{
		if (!event_sourcevob)
		{
			event_sourcevob = new zCVob;
			event_sourcevob->SetVobName("Event-TestVob");
			event_sourcevob->SetCollDet(TRUE);
			event_sourcevob->SetPhysicsEnabled(TRUE);
		};

		if (!theApp.pickedVob) return;


		int index = actionIndex;
		if (index<0) return;

		worldChanges.Set(true);

		zCEventCore* eventCore = new zCEventCore((zCEventCore::zTEventCoreSubType)index, event_sourcevob, event_sourcevob, 10000.0f, 0, zVEC3(0));

		theApp.pickedVob->GetEventManager()->OnMessage(eventCore, event_sourcevob);

		zCMover* mov = dynamic_cast<zCMover*>(theApp.pickedVob);
		if (mov)
		{
			m_kf_pos = mov->GetActKeyframe();
		}
	}

	void TriggerEditor::RemoveTargetListTrigger()
	{
		zCVob* vob = 0;



		for (int i = 0; i<sourceVobList.GetNumInList(); i++)
		{
			vob = sourceVobList.Get(i);

			if (vob)
			{
				//std::cout << "sourceVobList: " << vob->GetVobName() << " " << vob->refCtr << std::endl;
				zRELEASE(vob);

			}

		};
		sourceVobList.DeleteList();



		for (int i = 0; i<targetVobList.GetNumInList(); i++)
		{
			vob = targetVobList.Get(i);

			if (vob)
			{
				//std::cout << "targetVobList: " << vob->GetVobName() << " " << vob->refCtr << std::endl;
				zRELEASE(vob);

			}

		};

		targetVobList.DeleteList();

	}

	void TriggerEditor::CollectTargetListTrigger()
	{

		//std::cout << "Union: CollectTargetListTrigger " << std::endl;

		RemoveTargetListTrigger();

		if (!theApp.pickedVob)
		{
			return;
		}

		zCWorld* world = ogame->GetWorld();
		zCVob* vob = NULL;

		if (theApp.pickedVob->GetTriggerTarget(0))
		{
			zCArray<zCVob*> targetList;

			int ttz = 0;
			while (theApp.pickedVob->GetTriggerTarget(ttz))
			{
				if (!theApp.pickedVob->GetTriggerTarget(ttz)->IsEmpty())
				{
					targetList.EmptyList();
					world->SearchVobListByName(*(theApp.pickedVob->GetTriggerTarget(ttz)), targetList);
					for (int i = 0; i<targetList.GetNumInList(); i++)
					{
						vob = targetList.GetSafe(i);
						if (vob) { vob->AddRef(); targetVobList.Insert(vob); }
					}
				}
				ttz++;
			}
		}




		if (targetVobList.GetNumInList() > 0)
		{
			for (int i = targetVobList.GetNumInList() - 1; i >= 0; i--)
			{
				zCVob* pVob = targetVobList.Get(i);

				if (pVob)
				{
					zSTRING triggerTarget = "";
					if (pVob->GetTriggerTarget(0)) triggerTarget = pVob->GetTriggerTarget(0)->ToChar();

					if (!triggerTarget.IsEmpty() && triggerTarget == vob->GetVobName())
					{
						pVob->AddRef();
						sourceVobList.Insert(pVob);
					};
				}

			}
		}


	}

	void TriggerEditor::CollectSourcerTriggerList()
	{
		if (!theApp.pickedVob)
		{
			return;
		}


		zCVob* vob = 0;

		for (int i = 0; i<sourceVobList.GetNumInList(); i++)
		{
			vob = sourceVobList.Get(i);

			if (vob)
			{
				zRELEASE(vob);
			}

		};

		sourceVobList.DeleteList();

		zCVobCallback_CollectEventList vobCallback;



		vobCallback.Init(&sourceVobList, theApp.pickedVob);
		ogame->GetWorld()->TraverseVobTree(vobCallback, theApp.pickedVob, 0);

		auto addSourcesToList = (addTargetListToForm)GetProcAddress(theApp.module, "AddSourcesToList");

		if (sourceVobList.GetNumInList() > 0)
		{
			for (int i = sourceVobList.GetNumInList() - 1; i >= 0; i--)
			{
				Stack_PushString(GetVobName(sourceVobList[i]));
				addSourcesToList((uint)sourceVobList[i]);
			}
		}
	}
}
