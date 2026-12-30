// Macros: a list of commands which the editor runs one after another

namespace GOTHIC_ENGINE {

	class Macros
	{
	public:
		void Clean();
		void Add(CString command, CString raw, MacrosType type);
		void Run();
	};

	extern Macros macros;
}
