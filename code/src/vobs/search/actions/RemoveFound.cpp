// Actions with the found vobs: remove them or replace them with a saved vob tree

namespace GOTHIC_ENGINE {

	// Add the vob subtree (all descendants) to the processed list: RemoveVob
	// deletes the vob together with its subtree, later resultFound-loop
	// iterations must not dereference freed children (dangling pointers).
	static void AddSubtreeToProcessed(zCTree<zCVob>* node, Array<uint>& arr)
	{
		bool debug = false; // debug output to console

		int added = 0;

		for (zCTree<zCVob>* child = node->GetFirstChild(); child; child = child->GetNextChild())
		{
			if (child->GetData())
			{
				arr.Insert((uint)child->GetData());
				added++;
				AddSubtreeToProcessed(child, arr);
			}
		}

		if (debug)
			cmd << "[REMOVE] AddSubtreeToProcessed: added=" << added << endl;
	}

	int VobSearch::ReplaceFound(int radius)
	{
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;
		Array<uint> arr; // already processed

		theApp.SetSelectedVob(NULL);

		zSTRING path = vobSearch.replaceZenPath;
		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

		for (int i = 0; i < resultFound.GetNum(); i++)
		{
			zCVob* vob = resultFound[i];

			// freed child of an already removed subtree: compare pointer
			// value only, no dereference
			if (!vob || arr.SearchEqual((uint)vob) != Invalid)
			{
				continue;
			}

			zCZone* isZone = dynamic_cast<zCZone*>(vob);

			if (!isZone)
			{
				if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
				{
					continue;
				}

				zMAT4 trafo = vob->trafoObjToWorld;

				zCVob* parentVob = 0;
				if (vob->globalVobTreeNode && vob->globalVobTreeNode->GetParent())
				{
					parentVob = vob->globalVobTreeNode->GetParent()->GetData();
				}

				zCVob* newvob = ogame->GetWorld()->MergeVobSubtree(path, parentVob, zCWorld::zWLD_LOAD_MERGE_ADD);

				if (newvob)
				{
					zBOOL lcddyn = newvob->GetCollDetDyn();
					zBOOL lcdstat = newvob->GetCollDetStat();
					newvob->SetCollDet(FALSE);
					newvob->SetTrafoObjToWorld(trafo);
					newvob->SetCollDetDyn(lcddyn);
					newvob->SetCollDetStat(lcdstat);
				}
				else
				{
				};

				if (newvob) // vob loeschen, wenn ersetzt
				{
					vob->SetDrawBBox3D(FALSE);
					arr.Insert((uint)vob);

					if (vob->globalVobTreeNode)
					{
						AddSubtreeToProcessed(vob->globalVobTreeNode, arr);
					}

					vobRemover.RemoveVob(vob);
					vob = NULL;
					resultCount++;
				}
			}
		}

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
		//MessageBox(0, "Replace: " + A resultFound.GetNum(), 0, 0);

		return resultCount;
	}

	int VobSearch::RemoveFound(int radius)
	{
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;
		Array<uint> arr; // already processed

		//cmd << "All found: " << A resultFound.GetNum() << endl;

		theApp.SetSelectedVob(NULL);
		zCVob* vob = NULL;
		zCZone* isZone = NULL;

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

		bool debug = false; // debug output to console

		for (int i = 0; i < resultFound.GetNum(); i++)
		{
			vob = resultFound[i];

			if (debug)
				cmd << "[REMOVE] loop i=" << i << " vob=" << (int)vob << endl;

			// freed child of an already removed subtree: compare pointer
			// value only, no dereference
			if (!vob || arr.HasEqual((uint)vob))
			{
				if (debug)
					cmd << "[REMOVE] loop i=" << i << " skip (null/processed)" << endl;
				continue;
			}

			isZone = dynamic_cast<zCZone*>(vob);

			if (!isZone && IsValidZObject(vob))
			{
				if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
				{
					continue;
				}

				//vob->SetDrawBBox3D(FALSE);
				arr.Insert((uint)vob);

				if (vob->globalVobTreeNode)
				{
					AddSubtreeToProcessed(vob->globalVobTreeNode, arr);
				}

				if (debug)
					cmd << "[REMOVE] loop i=" << i << " -> RemoveVob vob=" << (int)vob << endl;

				vobRemover.RemoveVob(vob);
				//vob->RemoveVobSubtreeFromWorld();

				if (debug)
					cmd << "[REMOVE] loop i=" << i << " -> RemoveVob done vob=" << (int)vob << endl;

				vob = NULL;
				resultCount += 1;
			}

			isZone = NULL;
			vob = NULL;
		}

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

		if (debug)
			cmd << "[REMOVE] branch done" << endl;

		return resultCount;
	}
}
