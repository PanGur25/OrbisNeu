// The editor of particle effects

namespace GOTHIC_ENGINE {

	struct PfxEditor
	{
		void GetAllPfx();
		void GetPFXInstanceProps(CString pfxName);
		void UpdatePFXField();
	};

	extern PfxEditor pfxEditor;
}
