// Marks the vobs of one type or with one model

namespace GOTHIC_ENGINE {

	struct VobTypeHighlight
	{
		void Loop();
		void VisualLoop();

		int vobListSelectedIndex = 0;
		bool vobListVisualActive = false;
		CString vobListVisualStr;
	};

	extern VobTypeHighlight vobTypeHighlight;
}
