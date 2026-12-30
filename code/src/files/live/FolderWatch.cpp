// See FolderWatch.h

namespace GOTHIC_ENGINE {

	FolderWatch::FolderWatch() : thread(NULL), directory(INVALID_HANDLE_VALUE), stop(CreateEventA(NULL, TRUE, FALSE, NULL))
	{
		InitializeCriticalSection(&lock);
	}

	void FolderWatch::Start(const std::string& newFolder)
	{
		if (newFolder == folder) return;

		Stop();
		folder = newFolder;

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
	}

	std::vector<std::string> FolderWatch::Take()
	{
		LockGuard guard(lock);
		const std::vector<std::string> files(changed.begin(), changed.end());

		changed.clear();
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
			if (!size) continue; // too many at once

			LockGuard guard(lock);

			for (BYTE* at = (BYTE*)&buffer[0];;)
			{
				const FILE_NOTIFY_INFORMATION* info = (FILE_NOTIFY_INFORMATION*)at;
				char name[MAX_PATH * 2];
				const int length = WideCharToMultiByte(CP_ACP, 0, info->FileName, info->FileNameLength / sizeof(WCHAR), name, sizeof(name), NULL, NULL);

				if (length > 0) changed.insert(folder + "\\" + std::string(name, length));
				if (!info->NextEntryOffset) break;

				at += info->NextEntryOffset;
			}
		}

		CloseHandle(wait.hEvent);
	}
}
