// The tree of vobs: the global parent for new ones, moving out of a parent, the tree in the interface

namespace GOTHIC_ENGINE {

	VobHierarchy vobHierarchy;

	void VobHierarchy::MakeGlobalParent(zCVob* pVob)
	{
		if (pVob && pVob != ogame->GetCamera()->connectedVob && !pVob->IsPFX())
		{
			globalParent = pVob;
		}
	}

	zCArray<zCVob*> changeParentList;

	void GetVisibleVobsChildren(zCTree<zCVob>* node, zCVob* pVob)
	{
		zCVob* vob = node->GetData();

		if (vob)
		{
			changeParentList.Insert(vob);
		}

		node = node->GetFirstChild();

		while (node != NULL)
		{
			GetVisibleVobsChildren(node, pVob);
			node = node->GetNextChild();
		}
	}

	void VobHierarchy::Extern_RemoveAsParent(zCVob* pVob)
	{
		if (pVob && pVob != ogame->GetCamera()->connectedVob)
		{
			if (auto pCombo = pVob->CastTo<zCVobLevelCompo>())
			{
				print.PrintRed(GetLang("ACTION_FORBIDDEN"));
				return;
			}

			// Target: the parent of the selected vob. All descendants become
			// its siblings (they get the same parent). If the selected vob has
			// no parent there is nowhere to move them -> skip with a message.
			zCVob* target = pVob->GetParentVob();

			if (!target)
			{
				print.PrintRed(GetLang("REMOVE_AS_PARENT_NO_PARENT"));
				return;
			}

			print.PrintGreen(GetLang("REMOVE_AS_PARENT_START"));
			PrintInfoWinMessage(GetLang("REMOVE_AS_PARENT_START"));

			worldChanges.Set(true);

			zCVob* parentSafe = pVob;

			changeParentList.DeleteList();

			if (pVob->globalVobTreeNode)
			{
				GetVisibleVobsChildren(pVob->globalVobTreeNode, pVob);

			}

			// One BeginUpdate/EndUpdate pair for the whole batch: per-vob
			// toggling forced a full TreeView repaint per vob (~100 ms each).
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

			// Move bottom-up: the collected list is pre-order (a parent always
			// comes before its children), so iterating in reverse moves the
			// deepest vobs first. Each vob is then moved exactly once, with an
			// already-empty subtree -> one linear pass, internal hierarchy lost.
			int moved = 0;

			for (int i = changeParentList.GetNum() - 1; i >= 0; i--)
			{
				auto curVob = changeParentList.GetSafe(i);

				if (curVob && curVob != pVob)
				{
					HandleParentChange(curVob, target, false, false);
					moved++;
				}
			}

			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

			print.PrintGreen(ToStr GetLang("REMOVE_AS_PARENT_DONE") + " " + ToStr moved);
			PrintInfoWinMessage(ToStr GetLang("REMOVE_AS_PARENT_DONE") + " " + ToStr moved);

			if (parentSafe)
			{

				theApp.SetSelectedVob(parentSafe, "Extern_RemoveAsParent");
				auto onSelect = (onSelectNode)GetProcAddress(theApp.module, "SelectNode");
				onSelect((uint32)theApp.pickedVob);

			}

			
		}
	}

	

	void VobHierarchy::CleanGlobalParent()
	{
		globalParent = NULL;
	}

	zCVob* VobHierarchy::GetParentVob(zCVob* candidate)
	{
		if (candidate) return candidate;

		zCTree<zCVob>* tree = ogame->GetWorld()->globalVobTree.GetFirstChild();
		while (tree)
		{
			if (tree->GetData() && tree->GetData()->GetVobType() == zVOB_TYPE_LEVEL_COMPONENT)
			{
				return tree->GetData();
			}
			tree = tree->GetNextChild();
		}
		return 0;
	}

	void CreateBaseVobTreeBuildTree(zCTree<zCVob>* node, bool& foundBadItem);

	void VobHierarchy::BuildTree()
	{
		zCWorld* world = ogame->GetWorld();

		cmd << "[Union: BuildTree]" << endl;

		theApp.exports.toggleUIElement(UIElementType::UI_ALL_VOBS_TREE_LIST, FALSE);

		(callVoidFunc)GetProcAddress(theApp.module, "ClearAllEntries")();
	
		zCTree<zCVob>* tree = world->globalVobTree.GetFirstChild();

		bool foundBadItem = false;

		while (tree)
		{
			CreateBaseVobTreeBuildTree(tree, foundBadItem);
			tree = tree->GetNextChild();
		}


		worldFiles.treeIsReady = true;

		if (foundBadItem)
		{
			auto text = GetLang("MSG_ERR_BROKEN_ITEM");

			print.PrintRed(text, 12);

			PrintInfoWinMessage(text);

		}

		if (theApp.foundBadVisualNoExist)
		{
			auto text = GetLang("MSG_ERR_BROKEN_VISUAL_FILE");

			print.PrintRed(text, 12);

			PrintInfoWinMessage(text);
		}

		

		RX_Begin(8);

		CreateTree();

		RX_End(8);
		cmd << "[CreateTree UI List finished] " << RX_PerfString(8) << endl;

		theApp.exports.toggleUIElement(UIElementType::UI_ALL_VOBS_TREE_LIST, TRUE);

	}
}
