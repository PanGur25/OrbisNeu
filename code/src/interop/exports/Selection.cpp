// Functions for the interface. Selection of one or several vobs

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) int Extern_GetMultiSelectionCount()
		{
			if (!ogame || !ogame->GetWorld() || picking.GetPickMode() != SWM_MULTISELECT)
				return 0;
			return Selector.GetCount();
		}

        // Group-selection ABI: docs/GROUP_SELECTION_API.md defines IDs, ownership and results.
        __declspec(dllexport) void Extern_SetMultiSelectionFilter(int filter) {
            Selector.SetFilter(filter);
        }
        __declspec(dllexport) int Extern_ChangeMultiSelection(uint vob, int action) {
            return Selector.ChangeSelection((zCVob*)vob, action);
        }
        __declspec(dllexport) int Extern_GetMultiSelectionVobs(uint* vobs, int capacity) {
            // Query with (nullptr, 0); fill at most capacity addresses but return total size.
            if (!ogame || !ogame->GetWorld() || picking.GetPickMode() != SWM_MULTISELECT) return 0;
            int count = Selector.GetCount();
            if (vobs && capacity > 0)
                for (int i = 0; i < count && i < capacity; ++i)
                    vobs[i] = (uint)theApp.SelectedVobs[i];
            return count;
        }
        __declspec(dllexport) void Extern_SetMultiSelectionThroughWalls(int enabled) {
            Selector.CancelPick();
            theApp.options.SetIntVal("multiSelectionThroughWalls", enabled != 0);
        }
        __declspec(dllexport) int Extern_MoveSelectedVobs(float x, float y, float z) {
            return Selector.Translate(x, y, z);
        }
        __declspec(dllexport) void Extern_SetMultiSelectionTransformMode(int mode) {
            Selector.SetTransformMode(mode);
        }
        __declspec(dllexport) int Extern_RotateSelectedVobs(float x, float y, float z) {
            return Selector.Rotate(x, y, z);
        }
        __declspec(dllexport) int Extern_UndoSelectionMove() {
            return Selector.UndoTranslation();
        }
        __declspec(dllexport) int Extern_CanUndoSelectionMove() {
            return Selector.CanUndoTranslation() ? 1 : 0;
        }
        __declspec(dllexport) void Extern_ClearMultiSelection() {
            Selector.ClearSelection();
        }

		__declspec(dllexport) int Extern_ReparentSelectedVobs(uint parent)
		{
			return Selector.ReparentSelected((zCVob*)parent);
		}

		__declspec(dllexport) void Extern_SelectVobSync(void* ptr) {

			zCVob* pVob = (zCVob*)ptr;

			
			if (!IsValidZObject(ptr))
			{
				//MessageBox(0, "Bad vob pointer in Extern_SelectVobSync!", 0, 0);
				OutFile("Bad vob pointer in Extern_SelectVobSync: " + AHEX32((int)ptr), false);
				return;
			}
			



			OutFile("Extern_SelectVobSync: " + AHEX32((int)pVob), false);

			if (pVob)
			{
				if (vobCreator.nextInsertionIsTempPfx)
				{
					//cmd << "Protection" << endl;
					vobCreator.nextInsertionIsTempPfx = false;
					return;
				}

				theApp.SetSelectedVob(pVob, "Extern_SelectVobSync");
				vobProperties.SelectObject(pVob);

			}

		}

		__declspec(dllexport) void Extern_SelectVob(void* ptr) {

			zCVob* pVob = (zCVob*)ptr;

			
			if (!IsValidZObject(ptr))
			{
				MessageBox(0, "Bad vob pointer in Extern_SelectVob!", 0, 0);
				OutFile("Bad vob pointer in Extern_SelectVob: " + AHEX32((int)ptr), false);
				return;
			}
			

			OutFile("Extern_SelectVob: " + AHEX32((int)pVob), false);

			if (pVob)
			{
				if (vobCreator.nextInsertionIsTempPfx)
				{
					vobCreator.nextInsertionIsTempPfx = false;
				}


				zCVob* movvob = ogame->GetCamera()->connectedVob;

				zVEC3 vob_pos = pVob->GetPositionWorld();
				zVEC3 cam_vec = movvob->GetAtVectorWorld();



				movvob->SetPositionWorld(vob_pos - cam_vec*(float)400);
				theApp.SetSelectedVob(pVob, "Extern_SelectVob");
				vobProperties.SelectObject(theApp.pickedVob);

			}

		}

		// overlap pick menu: the UI hands back the address of the vob the user chose
		__declspec(dllexport) void Extern_SelectVobFromMenu(uint vob) {

			zCVob* pVob = (zCVob*)vob;

			OutFile("Extern_SelectVobFromMenu: " + AHEX32(vob), false);

			// a removed vob has no world anymore; the menu is short-lived
			if (!pVob || !pVob->GetHomeWorld())
				return;

			picking.ApplyPickSelection(pVob);
		}

		// overlap pick menu: bbox highlight of the candidate under the mouse;
		// addr 0 clears the highlight (drawn green every frame, no state to
		// restore)
		__declspec(dllexport) void Extern_PickMenuHover(uint vob) {

			if (!vob)
			{
				picking.pickMenuHoverVob = NULL;
				return;
			}

			zCVob* pVob = (zCVob*)vob;

			if (!pVob->GetHomeWorld())
				return;

			picking.pickMenuHoverVob = pVob;
		}

		// overlap pick menu closed (item chosen or dismissed): highlight goes away
		__declspec(dllexport) void Extern_PickMenuClosed() {

			picking.pickMenuHoverVob = NULL;
		}
	}
}
