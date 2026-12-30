// Changing of the area of a vob by its two corners

namespace GOTHIC_ENGINE {

	struct BboxEditor
	{
		void Reset();
		void PrepareBboxVobs(zCVob * vob);

		int isBboxChangeMod = 0;
		zCVob* bboxMinsVob = NULL;
		zCVob* bboxMaxsVob = NULL;
	};

	extern BboxEditor bboxEditor;
}
