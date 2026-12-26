// Helpers: time measurement, debug output, memory

namespace GOTHIC_ENGINE {

	std::chrono::steady_clock::time_point begin_time[70];
	double perf[50];

	void RX_Begin(int index) {
		begin_time[index] = std::chrono::steady_clock::now();
	}

	void RX_End(int index) {
		perf[index] = (std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - begin_time[index]).count());
	}


	zSTRING RX_PerfString(int index) {
		return  zSTRING(perf[index] / 1000, 10) + zSTRING(" ms");
	}

	int printDebugCount = 0;

	void PrintDebug(zSTRING str) {

		screen->Print(F(1), F(1) + (F(3) * printDebugCount++), str);
	}

	void ResetPrintDebug()
	{
		printDebugCount = 0;
	}



	void OutFile(zSTRING str, bool close)
	{
		static std::ofstream fout;
		static bool enable = false;

		if (enable)
		{
			if (!fout.is_open())
			{
				fout.open("./system/_OrbisNeuErrors.txt", std::ios_base::app);
			}

			fout << "Union: " << str.ToChar() << std::endl;

			if (close)
			{
				fout.close();
			}
		}

		std::cout << "Union: " << str.ToChar() << std::endl;

	}


	


	int childrenCountVob = 0;

	void WriteLine(char* message)
	{
		std::cout << (std::string("Union: ").append(message)).c_str() << std::endl;
	}

	int RAMUsed() {
		int nRam;

		PROCESS_MEMORY_COUNTERS pmc;

		GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc));
		nRam = pmc.WorkingSetSize / 1000;
		return nRam;
	}

	void CheckRamUsage()
	{
		if (theApp.options.GetIntVal("bCheckRamMemory"))
		{
			if (theApp.IsDx11Active() && RAMUsed() >= 2500000)
			{
				print.PrintRed(GetLang("COMMON_WARN_MEMORY_FULL"), 5);

			}
			else if (!theApp.IsDx11Active() && RAMUsed() >= 2650000)
			{
				print.PrintRed(GetLang("COMMON_WARN_MEMORY_FULL"), 5);
			}
		}
	}
}
