// The keys of a mover: positions between which it goes

namespace GOTHIC_ENGINE {

	void TriggerEditor::SetToKeyPos()
	{
		//cmd << "SetToKeyPos: " << endl;

		if (!moverVob) return;

		worldChanges.Set(true);

		zREAL position((float)m_kf_pos);

		if (
			moverVob->keyframeList.GetNumInList() > 0 
			&& m_kf_pos < moverVob->keyframeList.GetNumInList()
			)
		{
			//cmd << "SetToKeyframe: " << position << endl;
			moverVob->SetToKeyframe(position, 0);
		}
	}

	void TriggerEditor::SetCurrentKey(int key)
	{
		m_kf_pos = key;
		worldChanges.Set(true);
	}

	void TriggerEditor::SetTriggerToKey(int actionIndex)
	{
		if (!theApp.pickedVob) return;

		worldChanges.Set(true);

		zCMover* pMover = dynamic_cast<zCMover*>(theApp.pickedVob);

		if (pMover)
		{
			zREAL position((float)actionIndex);
			if (
				pMover->keyframeList.GetNumInList()>0 &&
				actionIndex<pMover->keyframeList.GetNumInList()
				)
			{
				pMover->SetToKeyframe(position, 0);
				m_kf_pos = position;
			}
		}
	}

	void TriggerEditor::OnAddMoverKey(int mode)
	{
		if (moverVob)
		{
			worldChanges.Set(true);

			zCMover::zTMov_Keyframe KF = zCMover::GetKeyframe(moverVob);
			int numInList = moverVob->keyframeList.GetNumInList();

			//std::cout << "Union: OnAddMoverKey, mode is " << mode << std::endl;

			if (numInList == 0)
			{
				moverVob->keyframeList.Insert(KF);
			}
			else
			{
				switch (mode)
				{
				case 0: // Insert After
					moverVob->keyframeList.InsertAtPos(KF, m_kf_pos + 1);
						
					m_kf_pos++;

					SetToKeyPos();

					break;
				case 1: // Insert Before
					moverVob->keyframeList.InsertAtPos(KF, m_kf_pos);
					break;
				case 2: // Overwrite			
					moverVob->keyframeList[m_kf_pos] = KF;
					break;
				};
			}
		}
	}

	void TriggerEditor::OnKeyRemove()
	{
		if (!moverVob) return;

		if (moverVob->keyframeList.GetNumInList() == 0) return;

		worldChanges.Set(true);

		//cmd << "Remove key: " << m_kf_pos << endl;

		moverVob->keyframeList.RemoveOrderIndex(m_kf_pos);

		if (m_kf_pos > 0)
		{
			m_kf_pos -= 1;
			moverVob->SetToKeyframe(m_kf_pos, 0);
		}

		
	
		SetToKeyPos();

		if (moverVob->keyframeList.GetNum() > 0)
		{
			moverVob->actKeyframeF = zREAL(moverVob->keyframeList.GetNum() - 1);
			moverVob->advanceDir = 0;
			moverVob->actKeyframe = moverVob->keyframeList.GetNum() - 1;


			//do nothing if we have the last key, bullshit code
			if (moverVob->keyframeList.GetNum() == 1 && moverVob->nextKeyframe == 1)
			{

			}
			else
			{
				m_kf_pos = moverVob->nextKeyframe;
				moverVob->actKeyframe = m_kf_pos;
			}
			

			/*cmd << "keyframeList: " << Z moverVob->keyframeList.GetNum() 
				<< "/m_kf_pos:" << Z m_kf_pos 
				<< "/nextKeyframe: " << Z moverVob->nextKeyframe
				
				<< endl;*/

			//hardfix last key
			if (m_kf_pos == 0 && moverVob->keyframeList.GetNum() == 1)
			{
				//print.PrintRed("TRIGGER 0");
				HandleVobTranslation(moverVob, moverVob->keyframeList.GetSafe(0).pos);

				auto quat = moverVob->keyframeList.GetSafe(0).quat;

				moverVob->SetRotationWorld(quat);
			}
		}

		
		//if (moverVob->keyframeList.GetNumInList() == 0)
		//ctrl_kf_edit.EnableWindow(false);
	}

	void TriggerEditor::RemoveAllMoverKeysWithSavePosition()
	{
		if (!moverVob) return;
		if (moverVob->keyframeList.GetNumInList() == 0) return;

		worldChanges.Set(true);

		auto pos = moverVob->GetPositionWorld();
		
		moverVob->keyframeList.DeleteList();
		moverVob->actKeyframeF = 0;
		moverVob->advanceDir = 0;
		moverVob->actKeyframe = 0;

		moverVob->ClearStateInternals();
		m_kf_pos = 0;
	}

	void TriggerEditor::RemoveAllMoverKeysWithSetZero()
	{
		if (!moverVob) return;
		if (moverVob->keyframeList.GetNumInList() == 0) return;

		worldChanges.Set(true);

		auto pos = moverVob->keyframeList.GetSafe(0).pos;
		auto quat = moverVob->keyframeList.GetSafe(0).quat;

		moverVob->keyframeList.DeleteList();
		moverVob->actKeyframeF = 0;
		moverVob->advanceDir = 0;
		moverVob->actKeyframe = 0;

		m_kf_pos = 0;

		HandleVobTranslation(moverVob, pos);
		moverVob->SetRotationWorld(quat);

		moverVob->ClearStateInternals();
	}
}
