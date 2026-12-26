// Functions of plugins in the scripts of a mod
//
// A script can call functions of the exe or of a plugin. The compiled scripts keep the address which such a function had
// on the computer of their author. The engine and the plugins define their functions before the scripts are read. If the
// plugin of a function is not here, the old address stays, and the first call breaks the script off in the middle.
// Such a function gets a replacement which only takes its parameters and returns an empty value.

namespace GOTHIC_ENGINE {

	static const int REPLACEMENT_SIZE = 16;

	static std::vector<std::string> s_missingFunctions;

	static void __cdecl CallWithoutPlugin(int index)
	{
		zCParser* const scripts = parser;
		zCPar_Symbol* function = scripts->GetSymbol(index);

		// the parameters are the next symbols, the last one lies on the top of the stack
		for (int i = function->ele; i > 0; i--)
		{
			int number;
			float real;
			zSTRING text;

			switch (scripts->GetSymbol(index + i)->type)
			{
			case zPAR_TYPE_FLOAT:    scripts->GetParameter(real); break;
			case zPAR_TYPE_STRING:   scripts->GetParameter(text); break;
			case zPAR_TYPE_INSTANCE: scripts->GetInstance(); break;
			default:                 scripts->GetParameter(number); break;
			}
		}

		static zSTRING empty; // the script gets a pointer to it
		empty = "";

		switch (function->offset) // the type of the result
		{
		case zPAR_TYPE_VOID:     break;
		case zPAR_TYPE_FLOAT:    scripts->SetReturn(0.0f); break;
		case zPAR_TYPE_STRING:   scripts->SetReturn(empty); break;
		case zPAR_TYPE_INSTANCE: scripts->SetReturn((void*)NULL); break;
		default:                 scripts->SetReturn(0); break;
		}
	}

	// push index; mov eax, CallWithoutPlugin; call eax; add esp, 4; ret
	static void WriteReplacement(BYTE* code, int index)
	{
		const DWORD target = (DWORD)&CallWithoutPlugin;

		code[0] = 0x68;
		memcpy(code + 1, &index, 4);
		code[5] = 0xB8;
		memcpy(code + 6, &target, 4);
		memcpy(code + 10, "\xFF\xD0\x83\xC4\x04\xC3", 6);
	}

	static bool IsOutsideFunction(const zCPar_Symbol* symbol)
	{
		return symbol && symbol->type == zPAR_TYPE_FUNC && (symbol->flags & zPAR_FLAG_EXTERNAL);
	}

	static std::set<std::string> GetDefinedFunctions()
	{
		std::set<std::string> names;

		for (int i = 0; i < parser->symtab.GetNumInList(); i++)
		{
			const zCPar_Symbol* symbol = parser->GetSymbol(i);

			if (IsOutsideFunction(symbol)) names.insert(symbol->name.ToChar());
		}

		return names;
	}

	static void ReplacePluginFunctions(const std::set<std::string>& defined)
	{
		std::vector<int> missing;

		for (int i = 0; i < parser->symtab.GetNumInList(); i++)
		{
			const zCPar_Symbol* symbol = parser->GetSymbol(i);

			if (IsOutsideFunction(symbol) && !defined.count(symbol->name.ToChar())) missing.push_back(i);
		}

		if (missing.empty()) return;

		// stays until the end of the program, as the scripts do
		BYTE* code = (BYTE*)VirtualAlloc(NULL, missing.size() * REPLACEMENT_SIZE, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

		if (!code) return;

		for (size_t i = 0; i < missing.size(); i++, code += REPLACEMENT_SIZE)
		{
			zCPar_Symbol* symbol = parser->GetSymbol(missing[i]);

			WriteReplacement(code, missing[i]);
			symbol->adr = code;
			s_missingFunctions.push_back(symbol->name.ToChar());
		}
	}

	HOOK Ivk_zCParser_Parse AS(&zCParser::Parse, &zCParser::Parse_Hook);
	int zCParser::Parse_Hook(zSTRING file)
	{
		const std::set<std::string> defined = this == parser ? GetDefinedFunctions() : std::set<std::string>();
		const int result = THISCALL(Ivk_zCParser_Parse)(file);

		// without defined functions these are not the scripts of the game
		if (!defined.empty())
		{
			s_missingFunctions.clear(); // of the scripts before
			ReplacePluginFunctions(defined);
		}

		return result;
	}
}
