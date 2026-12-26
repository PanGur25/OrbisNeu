// The global parent for new vobs

namespace GOTHIC_ENGINE {

	void SpacerApp::MakeGlobalParent(zCVob* pVob)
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

	void SpacerApp::Extern_RemoveAsParent(zCVob* pVob)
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

			SetChangesWereMade(true);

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

				SetSelectedVob(parentSafe, "Extern_RemoveAsParent");
				auto onSelect = (onSelectNode)GetProcAddress(module, "SelectNode");
				onSelect((uint32)pickedVob);

			}

			
		}
	}

	

	void SpacerApp::CleanGlobalParent()
	{
		globalParent = NULL;
	}
}
