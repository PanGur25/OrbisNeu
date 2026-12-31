// Search for vobs with wrong children and statistics of the world

namespace GOTHIC_ENGINE {

	struct BadVobsEntry
	{
		zCVob* parentVob;
		zCArray<zCVob*> vobParentChangeList;

		BadVobsEntry::BadVobsEntry()
		{
			parentVob = NULL;
		}
	};

	void CheckVobHasChildren(zCTree<zCVob>* node, zCVob* original, BadVobsEntry* entry)
	{
		zCVob* vob = node->GetData();

		if (vob && vob != original) {


			entry->vobParentChangeList.InsertEnd(vob);
			
		}

		node = node->GetFirstChild();


		while (node != NULL)
		{
			CheckVobHasChildren(node, original, entry);
			node = node->GetNextChild();
		}
	}

	struct EntryFoundItem
	{
		zSTRING name;
		int countLoc;
		int countCont;

		int amountAll;

		int amoutLoc;
		int amountCont;

		EntryFoundItem::EntryFoundItem(zSTRING name)
		{
			this->name = name.Upper();
			this->countLoc = 0;
			this->countCont = 0;
			this->amountAll = 0;

			this->amoutLoc = 0;
			this->amountCont = 0;
		}
	};

	struct FoundVobStruct {

		zCArray<EntryFoundItem*> itemsLoc;

		void Clear()
		{
			itemsLoc.DeleteListDatas();

			
#if ENGINE == Engine_G1A
			// Valuables of the Sequel: it has no gold and no dishes of Gothic 2
			itemsLoc.Insert(new EntryFoundItem("ItMi_Coin"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_Silver"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_OreNugget"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_DarkOreNugget"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_BloodOreNugget"));
#else
			itemsLoc.Insert(new EntryFoundItem("ItMi_Gold"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_OldCoin"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_HolderGoldCandle"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_NecklaceGold"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_SilverRing"));

			itemsLoc.Insert(new EntryFoundItem("ItMi_SilverCup"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_SilverPlate"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_PlateGold"));

			itemsLoc.Insert(new EntryFoundItem("ItMi_CupGold"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_RingGold"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_SilverChalice"));


			itemsLoc.Insert(new EntryFoundItem("ItMi_ChaliceGold"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_ChestGold"));
			itemsLoc.Insert(new EntryFoundItem("ItMi_JeweleryChest"));
#endif

			/*
			itemsLoc.Insert(new EntryFoundItem("ITPO_PERM_HEALTH"));
			itemsLoc.Insert(new EntryFoundItem("ITPO_PERM_MANA"));
			itemsLoc.Insert(new EntryFoundItem("ItPo_Perm_STR"));
			itemsLoc.Insert(new EntryFoundItem("ItPo_Perm_DEX"));
			itemsLoc.Insert(new EntryFoundItem("ItPo_Perm_Stamina"));


			itemsLoc.Insert(new EntryFoundItem("ItPl_Perm_Herb"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Strength_Herb_01"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Dex_Herb_01"));
			itemsLoc.Insert(new EntryFoundItem("ITPL_SUPER_HERB"));
			itemsLoc.Insert(new EntryFoundItem("itpl_xagitta_herb_mis"));

			itemsLoc.Insert(new EntryFoundItem("ItPl_Planeberry"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Forestberry"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Health_Herb_03"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Mana_Herb_03"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Blueplant"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Mushroom_01"));
			itemsLoc.Insert(new EntryFoundItem("ItPl_Mushroom_02"));

			itemsLoc.Insert(new EntryFoundItem("ITFO_BREAD"));
			itemsLoc.Insert(new EntryFoundItem("ITFO_CHEESE"));
			itemsLoc.Insert(new EntryFoundItem("ITFO_APPLE"));
			itemsLoc.Insert(new EntryFoundItem("ITFO_MILK"));
			itemsLoc.Insert(new EntryFoundItem("ItFo_Honey"));


			itemsLoc.Insert(new EntryFoundItem("ItWr_StonePlateCommon_Addon"));
			itemsLoc.Insert(new EntryFoundItem("itwr_staminapointstoneplate"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_HitPointStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_StrStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_DexStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_OneHStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_TwoHStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_BowStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_CrsBowStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_ManaStonePlate1_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_IntStonePlate_Addon"));

			itemsLoc.Insert(new EntryFoundItem("itwr_druidplate_00"));
			itemsLoc.Insert(new EntryFoundItem("itwr_druidplate_01"));
			itemsLoc.Insert(new EntryFoundItem("itwr_druidplate_02"));
			


			itemsLoc.Insert(new EntryFoundItem("ItWr_StrStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_StrStonePlate3_Addon"));

			itemsLoc.Insert(new EntryFoundItem("ItWr_DexStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_DexStonePlate3_Addon"));

			itemsLoc.Insert(new EntryFoundItem("ItWr_HitPointStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_HitPointStonePlate3_Addon"));

			itemsLoc.Insert(new EntryFoundItem("ItWr_ManaStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_ManaStonePlate3_Addon"));


			itemsLoc.Insert(new EntryFoundItem("ItWr_OneHStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_OneHStonePlate3_Addon"));



			itemsLoc.Insert(new EntryFoundItem("ItWr_TwoHStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_TwoHStonePlate3_Addon"));


			itemsLoc.Insert(new EntryFoundItem("ItWr_BowStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_BowStonePlate3_Addon"));

			itemsLoc.Insert(new EntryFoundItem("ItWr_CrsBowStonePlate2_Addon"));
			itemsLoc.Insert(new EntryFoundItem("ItWr_CrsBowStonePlate3_Addon"));
			*/
		}

		void IncreaseByName(int num, zSTRING name, int type)
		{
			for (int i = 0; i < itemsLoc.GetNumInList(); i++)
			{
				auto pEntry = itemsLoc.GetSafe(i);

				if (pEntry && pEntry->name == name)
				{
					pEntry->countCont += 1;
					pEntry->amountAll += num;
					pEntry->amountCont += num;
				}
			}
		}

		void IncreaseByName(oCItem* pVob, zSTRING name, int type)
		{

			for (int i = 0; i < itemsLoc.GetNumInList(); i++)
			{
				auto pEntry = itemsLoc.GetSafe(i);

				if (pEntry && pEntry->name == name)
				{
					pEntry->countLoc += 1;
					pEntry->amountAll += pVob->amount;
					pEntry->amoutLoc += pVob->amount;

				}
			}

		}

		void Print()
		{

			cmd << ">Start<" << endl;

			for (int i = 0; i < itemsLoc.GetNumInList(); i++)
			{
				auto pEntry = itemsLoc.GetSafe(i);

				if (pEntry)
				{
					//cmd << pEntry->name << ", " << pEntry->countLoc << "/" << pEntry->countCont << endl;

					if (pEntry->countLoc == 0 && pEntry->countCont == 0)
					{
						//cmd << endl;
						continue;
					}

					cmd << pEntry->name << ", [" << pEntry->countLoc << "/" << pEntry->countCont 
						<< "]. Âńĺăî: " << pEntry->amoutLoc << "/"
						<< pEntry->amountCont
						<< " (" << pEntry->amountAll << ")"
						<< endl;
				}
			}

			cmd << ">End<" << endl;
		}
	} vobFoundStruct;

	void FindStatsVobs()
	{
		cmd << "============================ Looking for vobs ============================" << endl;

		zCArray<zCVob*> result;
		zCArray<oCItem*> foundItems;
		zCArray<oCMobContainer*> foundChests;

		vobFoundStruct.Clear();

		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, result, 0);


		int num = result.GetNumInList();

		for (int i = 0; i < num; i++)
		{
			auto pVob = result.GetSafe(i);

			if (pVob)
			{
				if (auto pItem = pVob->CastTo<oCItem>())
				{
					foundItems.InsertEnd(pItem);
				}

				if (auto pContainer = dynamic_cast<oCMobContainer*>(pVob))
				{
					foundChests.InsertEnd(pContainer);
				}
			}
			
		}


		cmd << "Found Items: " << foundItems.GetNumInList() << endl;
		cmd << "Found Chests: " << foundChests.GetNumInList() << endl;
		cmd << endl;

		for (int i = 0; i < foundItems.GetNumInList(); i++)
		{
			auto pVob = foundItems.GetSafe(i);

			if (pVob)
			{
				vobFoundStruct.IncreaseByName(pVob, pVob->GetInstanceName(), 0);

			}
		}

		for (int i = 0; i < foundChests.GetNumInList(); i++)
		{
			auto pVob = foundChests.GetSafe(i);

			if (pVob)
			{
				zSTRING s = pVob->contains.Upper();

				zSTRING info;
				int wordnr = 1;
				// Get Instance Name
				do {
					info = s.PickWord(wordnr, ",", "\r\t ");
					if (!info.IsEmpty()) {
						// Create these Objects
						zSTRING name = info.PickWord(1, ":", "\r\t ");
						int num = info.PickWord(3, ":", "\r\t ").ToInt();
						if (num <= 0) num = 1;

						int index = parser->GetIndex(name);
						if (index >= 0)
						{
							vobFoundStruct.IncreaseByName(num, name, 1);
						}
					}
					wordnr += 2;
				} while (!info.IsEmpty());

			}
		}


		vobFoundStruct.Print();
	}
}
