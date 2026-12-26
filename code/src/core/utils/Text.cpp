// Helpers: text, translation, clipboard

namespace GOTHIC_ENGINE {

	bool replace(std::string& str, const std::string& from, const std::string& to) {
		size_t start_pos = str.find(from);
		if (start_pos == std::string::npos)
			return false;
		str.replace(start_pos, from.length(), to);
		return true;
	}

	void ClearLangStrings()
	{
		wordsMap.Clear();
	}

	CString GetLang(CString key)
	{
		//cmd << "Key: " << key << endl;

		auto& foundPair = wordsMap[key];

		CString result = "";

		if (!foundPair.IsNull())
		{
			result =  foundPair.GetValue();
		}
		else
		{
			Stack_PushString(key);

			int codePage = 1251;
			static auto caller = (voidFuncPointer)GetProcAddress(theApp.module, "GetLangString");
			codePage = caller();
			result =  Stack_PeekStringW().WToA(codePage);
			wordsMap.Insert(key, result);
			//cmd << "Get new string from c#: " << result << " cp: " << codePage << endl;
		}

		return result;
		
	}

	// Helper function to copy raw C-string to Windows Clipboard
	void CopyToClipboard(const char* output)
	{
		// 1. Basic validation
		if (!output)
		{
			return;
		}

		// 2. Allocate global memory (GMEM_MOVEABLE is required for clipboard)
		const size_t len = strlen(output) + 1;
		HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, len);

		// Check if allocation succeeded
		if (!hMem)
		{
			return;
		}

		// 3. Lock memory and copy data
		void* ptr = GlobalLock(hMem);
		if (!ptr)
		{
			// If lock fails, free memory and exit
			GlobalFree(hMem);
			return;
		}

		memcpy(ptr, output, len);
		GlobalUnlock(hMem);

		// 4. Open Clipboard
		// Passing 0 (NULL) implies the current task owns the clipboard
		if (!OpenClipboard(NULL))
		{
			// CRITICAL: If we cannot open clipboard, we MUST free the memory ourselves
			GlobalFree(hMem);
			return;
		}

		// 5. Clear and Set Data
		EmptyClipboard();

		// SetClipboardData transfers ownership of hMem to the system
		if (SetClipboardData(CF_TEXT, hMem) == NULL)
		{
			// If setting data failed, the system did NOT take ownership.
			// We must free the memory to avoid leaks.
			GlobalFree(hMem);
		}

		// 6. Close
		CloseClipboard();
	}

	// Wrapper for zSTRING (keeps code DRY - Don't Repeat Yourself)
	void CopyClipBoard(zSTRING str)
	{
		// Use the safe implementation above
		CopyToClipboard(str.ToChar());
	}

	zCArray<zSTRING> Split(zSTRING str, char t) {
		CString cstr = str;
		zCArray<zSTRING> carr;
		Array<CStringA> arr = cstr.Split(t);
		for (uint i = 0; i < arr.GetNum(); i++) {
			CStringA* node = arr.GetSafe(i);
			if (node) {
				zSTRING snode = *node;
				carr.Insert(snode);
			}
		}

		return carr;
	}


	bool ContainsSymbolsOtherThanRL(const std::string& str) {
		for (const char& c : str) {
			if (c != 'R' && c != 'L') {
				return true;
			}
		}
		return false;
	}

	void PrintInfoWinMessage(zSTRING text, zSTRING color = "#FF00000")
	{
		static auto pointer = (callVoidFunc)GetProcAddress(theApp.module, "InfoWin_AddText");

		Stack_PushString(text + "\n");
		Stack_PushString(color);

		pointer();
	}

	CString GetTimeForReport()
	{
		time_t rawTime;
		struct tm* timeInfo;
		char timeBuffer[80];

		time(&rawTime);
		timeInfo = localtime(&rawTime);

		strftime(timeBuffer, sizeof(timeBuffer), "%d %B %Y %H:%M:%S", timeInfo);
		CString reportTime = timeBuffer;

		return reportTime;
	}

	int GetAmountInContainer(const std::string& data, const std::string& name) {
		if (data.empty() || name.empty()) {
			return 0;
		}

		std::stringstream ss(data);
		std::string item;

		while (std::getline(ss, item, ',')) {
			// Remove spaces
			size_t start = item.find_first_not_of(" \t");
			if (start == std::string::npos) continue;
			item = item.substr(start);

			size_t end = item.find_last_not_of(" \t");
			if (end != std::string::npos) {
				item = item.substr(0, end + 1);
			}

			size_t colonPos = item.find(':');
			std::string itemName;
			int count = 1; 

			if (colonPos != std::string::npos) {
				
				itemName = item.substr(0, colonPos);
				std::string countStr = item.substr(colonPos + 1);

				
				size_t countStart = countStr.find_first_not_of(" \t");
				if (countStart != std::string::npos) {
					countStr = countStr.substr(countStart);
				}
				size_t countEnd = countStr.find_last_not_of(" \t");
				if (countEnd != std::string::npos) {
					countStr = countStr.substr(0, countEnd + 1);
				}

				if (!countStr.empty()) {
					count = std::stoi(countStr);
				}
			}
			else {
				
				itemName = item;
			}

	
			size_t nameStart = itemName.find_first_not_of(" \t");
			if (nameStart != std::string::npos) {
				itemName = itemName.substr(nameStart);
			}
			size_t nameEnd = itemName.find_last_not_of(" \t");
			if (nameEnd != std::string::npos) {
				itemName = itemName.substr(0, nameEnd + 1);
			}


			if (itemName.find(name) != std::string::npos) {
				return count;
			}
		}

		return 0; // Не найдено
	}
}
