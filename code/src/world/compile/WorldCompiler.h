// Compiling of the world and of its light

namespace GOTHIC_ENGINE {

	struct WorldCompiler
	{
		void DoCompileWorld(int type);
		void DoCompileLight(int type, int radius);

		bool dynLightCompile = false;
	};

	extern WorldCompiler worldCompiler;
}
