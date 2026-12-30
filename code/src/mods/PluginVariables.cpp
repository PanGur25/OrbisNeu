// Variables of plugins in the scripts
//
// A plugin can define its own variables before the scripts are read. zCPar_SymbolTable::Load gives their addresses to the
// variables which it has read, but forgets whose memory it is: the scripts free it when they are read again, although it
// belongs to the plugin. Then somebody else gets it, and at the end of the program it is freed twice.

namespace GOTHIC_ENGINE {

	static bool IsOutsideVariable(const zCPar_Symbol* symbol)
	{
		return symbol && symbol->type != zPAR_TYPE_FUNC && (symbol->flags & zPAR_FLAG_EXTERNAL);
	}

	void __fastcall LoadSymbols_Union(zCPar_SymbolTable* symbols, void* edx, zFILE* file);

	CInvoke <void(__thiscall*) (zCPar_SymbolTable*, zFILE*)> Ivk_LoadSymbols(MultiZenDef(0x006F9970, 0x00733CF0, 0, 0x007A3460), LoadSymbols_Union, IVK_AUTO);

	void __fastcall LoadSymbols_Union(zCPar_SymbolTable* symbols, void* edx, zFILE* file)
	{
		std::map<std::string, bool> ownsMemory; // a variable can lie in the plugin itself, then the scripts must not free it

		for (int i = 0; i < symbols->table.GetNumInList(); i++)
		{
			zCPar_Symbol* symbol = symbols->table[i];

			if (!IsOutsideVariable(symbol)) continue;

			ownsMemory[symbol->name.ToChar()] = symbol->space != 0;
			symbol->space = FALSE; // the old variable goes, its memory stays for the new one
		}

		Ivk_LoadSymbols(symbols, file);

		if (ownsMemory.empty()) return;

		for (int i = 0; i < symbols->table.GetNumInList(); i++)
		{
			zCPar_Symbol* symbol = symbols->table[i];

			if (!IsOutsideVariable(symbol)) continue;

			const auto old = ownsMemory.find(symbol->name.ToChar());

			if (old != ownsMemory.end()) symbol->space = old->second;
		}
	}
}
