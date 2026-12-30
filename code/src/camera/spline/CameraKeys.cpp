// Keys of a camera flight: rename, select, remove

namespace GOTHIC_ENGINE {

	void CameraManager::OnRenameSplineKey(int index, CString name)
	{
		//cmd << "OnRenameSplineKey: " << name << " " << index << endl;

		Stack_PushString(name);
		Stack_PushInt(index);

		GetProcAddress(theApp.module, "OnRenameSplineKey_Interface")();
	}

	void CameraManager::OnRenameTargetKey(int index, CString name)
	{
		//cmd << "OnRenameTargetKey: " << name << " " << index << endl;

		Stack_PushString(name);
		Stack_PushInt(index);

		GetProcAddress(theApp.module, "OnRenameTargetKey_Interface")();
	}

	void CameraManager::SelectSplineKeyByIndex(int index)
	{
		if (!cur_cam) return;

		auto pKey = cur_cam->posKeys[index];

		if (pKey)
		{
			theApp.SetSelectedVob(pKey, "SelectSplineKeyByIndex");


			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)pKey);

			vobProperties.SelectObject(pKey);


		}
	}
	void CameraManager::SelectTargetKeyByIndex(int index)
	{
		if (!cur_cam) return;

		auto pKey = cur_cam->targetKeys[index];

		if (pKey)
		{
			theApp.SetSelectedVob(pKey, "SelectTargetKeyByIndex");

			
			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)pKey);
	
			vobProperties.SelectObject(pKey);
			
			
		}
	}

	void CameraManager::RemoveSplineKeyByIndex(int index)
	{
		if (!cur_cam) return;

		auto pKey = cur_cam->posKeys[index];

		if (pKey)
		{
			auto tempObj = cur_cam;

			cur_cam->RemoveCamKey(pKey);

			//cmd << "try to remove cam key by index: " << index << endl;
			vobRemover.RemoveVob(pKey);


			cur_cam = tempObj;

			theApp.SetSelectedVob(cur_cam, "RemoveSplineKeyByIndex");

			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)cur_cam);

			vobProperties.SelectObject(cur_cam);

		}
	}

	void CameraManager::RemoveTargetKeyByIndex(int index)
	{
		if (!cur_cam) return;

		auto pKey = cur_cam->targetKeys[index];

		if (pKey)
		{
			auto tempObj = cur_cam;

			cur_cam->RemoveTargetKey(pKey);

			//cmd << "try to remove target key by index: " << index << endl;
			vobRemover.RemoveVob(pKey);


			cur_cam = tempObj;

			theApp.SetSelectedVob(cur_cam, "RemoveTargetKeyByIndex");

			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)cur_cam);
	
			vobProperties.SelectObject(cur_cam);

		}
	}

	void CameraManager::RemoveSplineKey()
	{
		//cmd << "RemoveSplineKey" << endl;
	}
}
