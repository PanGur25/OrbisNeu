// See CompiledFiles.h

namespace GOTHIC_ENGINE {

	CompiledFiles compiledFiles;

	CompiledFiles::CompiledFiles()
	{
		InitializeCriticalSection(&lock);
	}

	std::vector<std::string> CompiledFiles::MadeFrom(const std::string& source)
	{
		static const struct { const char* folder; const char* source; const char* made; } rules[] = {
			{ "MESHES",   ".3DS", ".MRM" },
			{ "TEXTURES", ".TGA", "-C.TEX" },
			{ "ANIMS",    ".ASC", ".MDL" },
			{ "ANIMS",    ".ASC", ".MDM" },
			{ "ANIMS",    ".ASC", ".MDH" },
			{ "ANIMS",    ".MDS", ".MSB" },
			{ "ANIMS",    ".MMS", ".MMB" } };

		const std::string data = "\\_WORK\\DATA\\";
		const size_t dot = source.find_last_of('.'), slash = source.find_last_of('\\');
		std::vector<std::string> made;

		if (dot == std::string::npos || slash == std::string::npos || dot < slash || source.find("\\_COMPILED\\") != std::string::npos) return made;

		const std::string name = source.substr(slash + 1, dot - slash - 1), ending = source.substr(dot);

		for (int i = 0; i < sizeof(rules) / sizeof(rules[0]); i++)
		{
			const std::string folder = data + rules[i].folder + "\\";

			if (ending == rules[i].source && !source.compare(0, folder.length(), folder)) made.push_back(folder + "_COMPILED\\" + name + rules[i].made);
		}

		return made;
	}

	void CompiledFiles::SourceChanged(const std::string& source)
	{
		const std::vector<std::string> made = MadeFrom(source);
		FILETIME now;

		GetSystemTimeAsFileTime(&now);
		LockGuard guard(lock);
		for (size_t i = 0; i < made.size(); i++) outdated[made[i]] = now;
	}

	bool CompiledFiles::IsOutdated(const std::string& path, const std::string& disk) const
	{
		LockGuard guard(lock);

		if (outdated.empty()) return false;

		const auto found = outdated.find(path);
		WIN32_FILE_ATTRIBUTE_DATA file;

		if (found == outdated.end()) return false;

		return !GetFileAttributesExA(disk.c_str(), GetFileExInfoStandard, &file) || CompareFileTime(&file.ftLastWriteTime, &found->second) < 0;
	}

	void CompiledFiles::Written(const std::string& disk)
	{
		LockGuard guard(lock);
		written[ToCapitals(disk)] = GetTickCount();
	}

	bool CompiledFiles::IsOwn(const std::string& disk)
	{
		const DWORD LATE = 15000; // the system tells about a file a bit later than it was written

		LockGuard guard(lock);
		const auto found = written.find(ToCapitals(disk));

		if (found == written.end()) return false;
		if (GetTickCount() - found->second < LATE) return true;

		written.erase(found);
		return false;
	}
}
