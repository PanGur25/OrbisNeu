// After the selected vob was moved, its values in the interface are renewed with a small delay

namespace GOTHIC_ENGINE {

	struct MatrixUpdate
	{
		zCVob* lastSelectedVob = NULL;
		int timeSince = 0;
		bool active = false;

		void ResetMatrixUpdate()
		{
			active = false;
			timeSince = 0;
			lastSelectedVob = NULL;
		}

		void OnUpdateMatrix(zCVob* pVob)
		{
			timeSince = 300;
			active = true;
			lastSelectedVob = pVob;
		}

		void UpdateTimers();
		void CallUpdate();
	};

	extern MatrixUpdate matrixUpdate;
}
