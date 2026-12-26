// Does the loaded world fit the scripts which work now? The world of a mod needs the scripts of this mod: without them
// there are no people in it, and its items and chests stay empty.

namespace GOTHIC_ENGINE {

	class WorldScriptsCheck
	{
	public:
		WorldScriptsCheck(oCWorld* world) : world(world), names(0) {}

		void Run()
		{
			zCArray<zCVob*> vobs;

			world->SearchVobListByClass(oCItem::classDef, vobs, NULL);
			for (int i = 0; i < vobs.GetNumInList(); i++)
			{
				names++;
				if (((oCItem*)vobs[i])->instanz < 0) unknown.insert(vobs[i]->GetVobName().ToChar());
			}

			vobs.EmptyList();
			world->SearchVobListByClass(oCMobInter::classDef, vobs, NULL);
			for (int i = 0; i < vobs.GetNumInList(); i++)
			{
				oCMobInter* mob = (oCMobInter*)vobs[i];

				Look(mob->useWithItem, "");
				Look(mob->conditionFunc, "");
				Look(mob->onStateFuncName, "_S1");
			}

			vobs.EmptyList();
			world->SearchVobListByClass(oCMobContainer::classDef, vobs, NULL);
			for (int i = 0; i < vobs.GetNumInList(); i++) LookInside(((oCMobContainer*)vobs[i])->contains);

			vobs.EmptyList();
			world->SearchVobListByClass(oCTriggerScript::classDef, vobs, NULL);
			for (int i = 0; i < vobs.GetNumInList(); i++) Look(((oCTriggerScript*)vobs[i])->scriptFunc, "");
		}

		// The worlds of the games themselves have some forgotten names too: up to 1.1 percent
		bool HasManyUnknown() const { return unknown.size() * 100 > (size_t)names * 2; }

		int names;
		std::set<std::string> unknown;

	private:
		oCWorld* world;

		void Look(const zSTRING& name, const char* ending)
		{
			CString text = A name;
			text = text.Shrink().Upper();

			if (text.IsEmpty()) return;

			names++;
			if (parser->GetIndex(zSTRING(text + ending)) == -1) unknown.insert((text + ending).ToChar());
		}

		// "ItMiNugget:15, ItFoApple"
		void LookInside(const zSTRING& contains)
		{
			std::istringstream stream((A contains).ToChar());
			std::string item;

			while (std::getline(stream, item, ',')) Look(item.substr(0, item.find(':')).c_str(), "");
		}
	};

	static void ReportForeignScripts()
	{
#if ENGINE == Engine_G1A
		return; // the scripts of Gothic Sequel are unfinished and do not fit its own worlds either, and it has no mods
#endif
		oCWorld* world = ogame->GetGameWorld();
		const bool whole = world->IsCompiled() != 0; // the parts from which a world is put together are not in the scripts
		const bool known = !FindScriptName((A world->worldName).Upper()).IsEmpty();

		WorldScriptsCheck check(world);
		check.Run();

		if (!check.HasManyUnknown() && (known || !whole)) return;

		print.PrintRed(GetLang("MODS_FOREIGN_WORLD"), 8);
		PrintInfoWinMessage(GetLang("MODS_FOREIGN_WORLD"), "#FF0000");

		if (check.unknown.empty()) return;

		PrintInfoWinMessage(zSTRING(GetLang("MODS_UNKNOWN_NAMES")) + ": " + NamesInLine(check.unknown).c_str(), "#FF0000");
	}
}
