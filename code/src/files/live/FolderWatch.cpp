// See FolderWatch.h

namespace GOTHIC_ENGINE {

	FolderWatch::FolderWatch() : whole(false), thread(NULL), directory(INVALID_HANDLE_VALUE), stop(CreateEventA(NULL, TRUE, FALSE, NULL))
	{
		InitializeCriticalSection(&lock);
	}

	void FolderWatch::Start(const std::string& newFolder, bool newWhole)
	{
		if (newFolder == folder) return;

		Stop();
		folder = newFolder;
		whole = newWhole;

		if (folder.empty()) return;

		directory = CreateFileA(folder.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
			OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL);

		if (directory != INVALID_HANDLE_VALUE) thread = CreateThread(NULL, 0, &Run, this, 0, NULL);
	}

	void FolderWatch::Stop()
	{
		if (thread)
		{
			SetEvent(stop);
			WaitForSingleObject(thread, 2000);
			CloseHandle(thread);
			thread = NULL;
			ResetEvent(stop);
		}

		if (directory != INVALID_HANDLE_VALUE) CloseHandle(directory);

		directory = INVALID_HANDLE_VALUE;
		folder.clear();
		changed.clear();
		arrived.clear();
	}

	bool FolderWatch::Contains(const std::string& path) const
	{
		const std::string begin = ToCapitals(folder) + "\\";

		return !folder.empty() && !ToCapitals(path).compare(0, begin.length(), begin);
	}

	std::vector<std::string> FolderWatch::Take(std::set<std::string>& newFolders)
	{
		LockGuard guard(lock);
		const std::vector<std::string> files(changed.begin(), changed.end());

		newFolders.insert(arrived.begin(), arrived.end());
		changed.clear();
		arrived.clear();
		return files;
	}

	DWORD WINAPI FolderWatch::Run(void* watch)
	{
		((FolderWatch*)watch)->Listen();
		return 0;
	}

	void FolderWatch::Listen()
	{
		std::vector<DWORD> buffer(16 * 1024); // 64 KB, more is not allowed for a folder in the network
		OVERLAPPED wait = { 0 };
		const HANDLE events[2] = { stop, wait.hEvent = CreateEventA(NULL, FALSE, FALSE, NULL) };

		while (ReadDirectoryChangesW(directory, &buffer[0], buffer.size() * sizeof(DWORD), TRUE,
			FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE, NULL, &wait, NULL))
		{
			DWORD size = 0;

			if (WaitForMultipleObjects(2, events, FALSE, INFINITE) != WAIT_OBJECT_0 + 1)
			{
				CancelIo(directory);
				GetOverlappedResult(directory, &wait, &size, TRUE); // the buffer is free only after that
				break;
			}

			if (!GetOverlappedResult(directory, &wait, &size, FALSE)) break;

			LockGuard guard(lock);

			if (!size) // too many at once
			{
				if (whole)
				{
					changed.insert(folder + "\\");
					arrived.insert(folder);
				}

				continue;
			}

			for (BYTE* at = (BYTE*)&buffer[0];;)
			{
				const FILE_NOTIFY_INFORMATION* info = (FILE_NOTIFY_INFORMATION*)at;
				char name[MAX_PATH * 2];
				const int length = WideCharToMultiByte(CP_ACP, 0, info->FileName, info->FileNameLength / sizeof(WCHAR), name, sizeof(name), NULL, NULL);

				if (length > 0)
				{
					const std::string path = folder + "\\" + std::string(name, length);
					const bool isNew = info->Action == FILE_ACTION_ADDED || info->Action == FILE_ACTION_RENAMED_NEW_NAME;
					const DWORD attributes = isNew ? GetFileAttributesA(path.c_str()) : INVALID_FILE_ATTRIBUTES;

					changed.insert(path);
					if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY)) arrived.insert(path);
				}
				if (!info->NextEntryOffset) break;

				at += info->NextEntryOffset;
			}
		}

		CloseHandle(wait.hEvent);
	}
}
