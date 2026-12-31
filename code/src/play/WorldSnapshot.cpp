// Remembers the vobs before the game and returns them after it

namespace GOTHIC_ENGINE {

	// A sign of what lies in a container: changes with the items, their number and amount
	static int ContentsSign(oCMobContainer* chest)
	{
		int sign = 0;

		for (auto node = chest->containList.GetNextInList(); node; node = node->GetNextInList())
		{
			if (oCItem* item = node->GetData()) sign = sign * 31 + item->instanz * 7 + item->amount;
		}

		return sign;
	}

	void WorldSnapshot::Keep(VobState& state, void* from, void* to)
	{
		Part part;
		part.place = (char*)from;
		part.bytes.assign((char*)from, (char*)to);
		state.parts.push_back(part);
	}

	void WorldSnapshot::Take(oCWorld* world)
	{
		states.clear();
		known.clear();
		looseItems.clear();
		TakeBranch(world->globalVobTree.GetFirstChild(), NULL);

		for (auto node = world->voblist_items->GetNextInList(); node; node = node->GetNextInList())
		{
			if (node->GetData()) looseItems.insert(node->GetData());
		}
	}

	// Parents stand before their children in the list
	void WorldSnapshot::TakeBranch(zCTree<zCVob>* node, zCVob* parent)
	{
		for (; node; node = node->GetNextChild())
		{
			zCVob* vob = node->GetData();

			// people are made by the scripts at every start
			if (!vob || vob->CastTo<oCNpc>()) continue;

			VobState state;
			state.vob = vob;
			state.parent = parent;
			state.visual = vob->visual;
			state.trafo = vob->trafoObjToWorld;
			state.sleepingMode = zTVobSleepingMode(vob->sleepingMode);
			state.contents = 0;
			state.glow = NULL;
			TakeFields(state);

			vob->AddRef(); // the game may remove it
			if (state.visual) state.visual->AddRef();

			known.insert(vob);
			states.push_back(state);
			TakeBranch(node->GetFirstChild(), vob);
		}
	}

	// Only fields which the game changes. Strings and lists are not copied: the game does not touch them
	void WorldSnapshot::TakeFields(VobState& state) const
	{
		zCVob* vob = state.vob;

		Keep(state, &vob->visualAlpha, &vob->rigidBody);
		Keep(state, &vob->nextOnTimer, &vob->m_poCollisionObjectClass); // with all flags

		if (auto trigger = vob->CastTo<zCTrigger>())
		{
			Keep(state, &trigger->filterFlags, &trigger->respondToVobName);
			Keep(state, &trigger->numCanBeActivated, trigger + 1);
		}

		if (auto mover = vob->CastTo<zCMover>())
		{
			Keep(state, &mover->actKeyPosDelta, &mover->model);
			Keep(state, &mover->moverLocked, &mover->autoLinkEnabled);
		}

		if (auto start = vob->CastTo<zCTriggerWorldStart>()) Keep(state, &start->hasFired, &start->hasFired + 1);
		if (auto code = vob->CastTo<zCCodeMaster>()) Keep(state, &code->slaveTriggeredList, &code->numSlavesTriggered + 1);
		if (auto animate = vob->CastTo<zCVobAnimate>()) Keep(state, &animate->isRunning, &animate->isRunning + 1);
		if (auto spot = vob->CastTo<zCVobSpot>()) Keep(state, &spot->timerEnd, &spot->inUseVob + 1);
		if (auto light = vob->CastTo<zCVobLight>()) Keep(state, &light->lightData, &light->lightData + 1);
		if (auto sound = vob->CastTo<zCVobSound>()) Keep(state, &sound->soundMode + 1, &sound->sfx);

		if (auto mob = vob->CastTo<oCMOB>())
		{
			Keep(state, &mob->name + 1, &mob->visualDestroyed);
			Keep(state, &mob->owner, &mob->ignoreVobList);
		}

		if (auto mob = vob->CastTo<oCMobInter>()) Keep(state, &mob->state, mob + 1);
		if (auto mob = vob->CastTo<oCMobLockable>()) Keep(state, (oCMobInter*)mob + 1, &mob->keyInstance);
		if (auto fire = vob->CastTo<oCMobFire>()) Keep(state, &fire->fireVobtree, &fire->fireVobtree + 1);
		if (auto slot = vob->CastTo<oCMobItemSlot>()) Keep(state, &slot->insertedItem, slot + 1);
		if (auto chest = vob->CastTo<oCMobContainer>()) state.contents = ContentsSign(chest);

		if (auto item = vob->CastTo<oCItem>())
		{
#if ENGINE >= Engine_G2
			state.glow = item->effectVob;
#endif
			Keep(state, &item->hitp, &item->file);
			Keep(state, &item->amount, &item->magic_value + 1);
		}
	}

	// Effects are temporary too, but they belong to the world
	static bool IsOfEditor(zCVob* vob, zCVob* parent)
	{
		return vob->dontWriteIntoArchive && !vob->CastTo<oCVisualFX>() && (!parent || parent->CastTo<zCVobLevelCompo>());
	}

	void WorldSnapshot::HideHelpers() const
	{
		for (size_t i = 0; i < states.size(); i++)
		{
			zCVob* vob = states[i].vob;
			zCVisual* visual = states[i].visual;

			if (!visual || HelperMeshes::IsHelperMesh(visual) || IsOfEditor(vob, states[i].parent)) vob->showVisual = FALSE;

			vob->drawBBox3D = FALSE;
		}
	}

	void WorldSnapshot::Restore(oCWorld* world)
	{
		ReturnToWorld(world);

		for (size_t i = 0; i < states.size(); i++) RestoreVob(states[i]);

		RemoveNewVobs(world); // after the others: animations of the objects add effects as well
		RestoreGlow(world);
		RemoveLooseItems(world);

		for (size_t i = 0; i < states.size(); i++)
		{
			if (states[i].visual) states[i].visual->Release();

			states[i].vob->Release();
		}

		states.clear();
		known.clear();
		looseItems.clear();
	}

	// Taken items, destroyed objects and vobs with another parent
	void WorldSnapshot::ReturnToWorld(oCWorld* world) const
	{
		for (size_t i = 0; i < states.size(); i++)
		{
			zCVob* vob = states[i].vob;
			zCVob* parent = states[i].parent;
			zCTree<zCVob>* place = parent ? parent->globalVobTreeNode : &world->globalVobTree;

			if (!vob->globalVobTreeNode || vob->homeWorld != world)
			{
				world->AddVobAsChild(vob, place);
			}
			else if (vob->GetParentVob() != parent)
			{
				world->MoveVobSubtreeTo(vob, place);
			}
		}
	}

	void WorldSnapshot::CollectNewVobs(zCTree<zCVob>* node, std::vector<zCVob*>& found) const
	{
		for (; node; node = node->GetNextChild())
		{
			zCVob* vob = node->GetData();

			if (vob && !known.count(vob)) found.push_back(vob);
			else CollectNewVobs(node->GetFirstChild(), found);
		}
	}

	void WorldSnapshot::RemoveNewVobs(oCWorld* world) const
	{
		std::vector<zCVob*> found;
		CollectNewVobs(world->globalVobTree.GetFirstChild(), found);

		for (size_t i = 0; i < found.size(); i++) world->RemoveVobSubtree(found[i]);
	}

	// The things of people and of the hero go into the lists of the world when their owner is deleted, and stay there
	void WorldSnapshot::RemoveLooseItems(oCWorld* world) const
	{
		const int REFS_OF_LISTS = 2; // the list of all vobs and the list of items: nobody else has the item
		std::vector<oCItem*> found;

		for (auto node = world->voblist_items->GetNextInList(); node; node = node->GetNextInList())
		{
			oCItem* item = node->GetData();

			if (item && !item->homeWorld && !looseItems.count(item) && item->refCtr == REFS_OF_LISTS) found.push_back(item);
		}

		for (size_t i = 0; i < found.size(); i++) world->RemoveVob(found[i]);
	}

	void WorldSnapshot::RestoreVob(VobState& state)
	{
		zCVob* vob = state.vob;
		oCMobInter* mob = vob->CastTo<oCMobInter>();
		const int stateAfterGame = mob ? mob->state : 0;

		if (vob->eventManager) vob->eventManager->KillMessages();

		if (vob->physicsEnabled) vob->SetPhysicsEnabled(FALSE);

		if (memcmp(&vob->trafoObjToWorld, &state.trafo, sizeof(zMAT4)))
		{
			vob->SetCollDet(FALSE);
			vob->SetTrafoObjToWorld(state.trafo);
		}

		if (vob->visual != state.visual) vob->SetVisual(state.visual);

		// the world keeps a list of the awake vobs, so the engine must change this flag itself before the others are copied
		vob->SetSleepingMode(state.sleepingMode);

		for (size_t i = 0; i < state.parts.size(); i++)
		{
			memcpy(state.parts[i].place, &state.parts[i].bytes[0], state.parts[i].bytes.size());
		}

		if (mob) RestoreMob(mob, stateAfterGame);

		if (auto chest = vob->CastTo<oCMobContainer>())
		{
			if (ContentsSign(chest) != state.contents) RestoreContents(chest);
		}
	}

	void WorldSnapshot::RestoreMob(oCMobInter* mob, int stateAfterGame)
	{
		// the places around the object remember who used them, and these people are gone
		for (auto node = mob->optimalPosList.GetNextInList(); node; node = node->GetNextInList())
		{
			if (auto place = node->GetData()) place->npc = NULL;
		}

		zCModel* model = mob->GetModel();

		const zSTRING ani = "S_S" + Z mob->state;

		if (!model || (mob->state == stateAfterGame && model->IsAnimationActive(ani))) return;

		model->StopAnisLayerRange(0, 1000);
		model->StartAni(ani, 0);
		model->AdvanceAnis(); // the effects of its first frame appear now and are removed with the other new vobs
	}

	// The glow of an item is a vob of its own. It ends for good when the hero takes the item, so then a new one is made
	void WorldSnapshot::RestoreGlow(oCWorld* world) const
	{
#if ENGINE >= Engine_G2
		for (size_t i = 0; i < states.size(); i++)
		{
			oCItem* item = states[i].vob->CastTo<oCItem>();
			zCVob* oldGlow = states[i].glow;

			if (!item || item->effectVob == oldGlow) continue;

			item->RemoveEffect();

			if (!oldGlow) continue;

			vobRemover.OnRemoveVob(oldGlow);
			if (oldGlow->homeWorld) world->RemoveVobSubtree(oldGlow);

			item->InsertEffect();
			if (item->effectVob) vobCreator.OnCreateVob(item->effectVob, false);
		}
#endif
	}

	// The interface knows the contents as a text, and the items are made from it
	void WorldSnapshot::RestoreContents(oCMobContainer* chest)
	{
		while (auto node = chest->containList.GetNextInList())
		{
			oCItem* item = node->GetData();
			chest->Remove(item); // puts it into the lists of the world and gives up the reference of the chest
			ogame->GetGameWorld()->RemoveVob(item);
		}

		chest->CreateContents(chest->contains);
	}
}
