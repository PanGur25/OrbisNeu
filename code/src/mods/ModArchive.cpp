// The list of the files in one *.mod or *.vdf

namespace GOTHIC_ENGINE {

	bool ModArchive::Read(const std::string& gameFolder, const std::string& path)
	{
		this->path = path;
		name = path.substr(path.find_last_of('\\') + 1);
		files.clear();
		folder = false;
		stamp = GetStamp(gameFolder + path); // before the reading: a later change is seen as a change

		std::ifstream file((gameFolder + path).c_str(), std::ios::binary);
		Head head;

		if (!file.read((char*)&head, sizeof(head)) || memcmp(head.signature, "PSVDSC_V2.00", 12)) return false;

		file.seekg(0, std::ios::end);
		const DWORD length = (DWORD)file.tellg();
		const DWORD table = head.table ? head.table : sizeof(head); // some tools leave 0: the table follows the head

		if (table > length || head.entries > (length - table) / sizeof(Entry)) return false;

		std::vector<Entry> entries(head.entries);

		file.seekg(table);
		if (head.entries && !file.read((char*)&entries[0], entries.size() * sizeof(Entry))) return false;

		time = head.time;
		packed = head.kind == KIND_PACKED;
		AddFolder(entries, 0, "\\", 0);

		// a broken archive can point outside of itself
		for (auto it = files.begin(); it != files.end();)
		{
			if (it->second.offset > length || it->second.size > length - it->second.offset) it = files.erase(it);
			else ++it;
		}

		return true;
	}

	ULONGLONG ModArchive::GetStamp(const std::string& disk)
	{
		WIN32_FILE_ATTRIBUTE_DATA file;

		if (!GetFileAttributesExA(disk.c_str(), GetFileExInfoStandard, &file)) return 0;

		const ULONGLONG time = (ULONGLONG)file.ftLastWriteTime.dwHighDateTime << 32 | file.ftLastWriteTime.dwLowDateTime;
		return time * 31 + file.nFileSizeLow + 1;
	}

	void ModArchive::AddFolder(const std::vector<Entry>& table, DWORD first, const std::string& folder, int depth)
	{
		if (depth > MAX_DEPTH) return;

		for (DWORD i = first; i < table.size(); i++)
		{
			const Entry& entry = table[i];

			std::string path(entry.name, strnlen(entry.name, sizeof(entry.name)));
			path.erase(path.find_last_not_of(' ') + 1);
			path = folder + path;
			CharUpperBuffA(&path[0], path.length());

			if (entry.kind & FOLDER)
			{
				// a folder lies after its parent, otherwise the table is a circle
				if (entry.offset > i) AddFolder(table, entry.offset, path + "\\", depth + 1);
			}
			else
			{
				const ModFile place = { entry.offset, entry.size };
				files[path] = place;
			}

			if (entry.kind & LAST) return;
		}
	}
}
