// Window with the progress of long work

namespace GOTHIC_ENGINE {

	Progress* Progress::current = NULL;
	DWORD Progress::lastStep = 0;

	Progress::Progress(const char* titleKey) : titleKey(titleKey), outer(current), objects(0), allObjects(0), objectsFrom(0), percent(0), worldFile(NULL),
		objectsBegin(-1),
		openedAt(outer ? outer->openedAt : GetTickCount())
	{
		// Otherwise Windows covers a busy window with a dead copy after a click ("not responding")
		if (!outer) DisableProcessWindowsGhosting();

		current = this;
		Open();
	}

	Progress::~Progress()
	{
		current = outer;

		if (outer)
		{
			outer->Open();
			return;
		}

		static auto close = (callVoidFunc)GetProcAddress(theApp.module, "CloseProgress");
		if (titleKey) close();
		DropInput();
	}

	void Progress::Open() const
	{
		static auto show = (callVoidFunc)GetProcAddress(theApp.module, "ShowProgress");

		static auto setPercent = (callIntFunc)GetProcAddress(theApp.module, "SetProgressPercent");

		if (!titleKey) return;

		Stack_PushString(GetLang(titleKey));
		show();
		setPercent(percent);
	}

	void Progress::Percent(int percent)
	{
		static auto setPercent = (callIntFunc)GetProcAddress(theApp.module, "SetProgressPercent");

		if (!current) return;

		if (percent > current->percent)
		{
			current->percent = percent;
			if (current->titleKey) setPercent(percent);
		}

		Step();
	}

	void Progress::ExpectObjects(int count)
	{
		if (!current) return;

		current->objects = 0;
		current->allObjects = count;
	}

	void Progress::ObjectWritten()
	{
		if (!current) return;

		if (current->objects++ == 0) current->objectsFrom = current->percent;

		if (!TimeForStep()) return;

		if (current->allObjects > 0) 
		{
			const int left = 100 - current->objectsFrom;

			Percent(current->objectsFrom + min(left * current->objects / current->allObjects, left));
		}

		Step();
	}

	void Progress::ReadingWorld(zCArchiver* arc)
	{
		if (!current) return;

		current->worldFile = arc ? arc->GetFile() : NULL;
		current->objectsBegin = -1;
		Step();
	}

	void Progress::ObjectRead(zCArchiver& arc)
	{
		// shares of the time: reading the geometry, reading the objects; the rest is for the lists of the editor
		const float GEOMETRY = 10.0f, OBJECTS = 80.0f;

		if (!current || !TimeForStep()) return;

		zFILE* file = current->worldFile;

		if (file && file == arc.GetFile())
		{
			const long pos = file->Pos();

			if (current->objectsBegin < 0) current->objectsBegin = pos;

			const long length = file->Size() - current->objectsBegin;

			if (length > 0) Percent((int)(GEOMETRY + OBJECTS * (pos - current->objectsBegin) / length));
		}

		Step();
	}

	void Progress::Step()
	{
		if (current && TimeForStep()) current->KeepWindowsAlive();
	}

	bool Progress::TimeForStep()
	{
		const DWORD STEP_MS = 50;

		return GetTickCount() - lastStep >= STEP_MS;
	}

	// Asking for messages tells Windows that the program works. The windows of the interface are painted, everything else
	// has to wait: a command of the menu in the middle of the loading would break it
	void Progress::KeepWindowsAlive() const
	{
		const int MAX_PAINTS = 30;
		MSG msg;

		lastStep = GetTickCount();
		PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE); // for Windows only a look at all the messages is an answer
		DropInput();

		for (int i = 0; i < MAX_PAINTS && PeekMessageA(&msg, NULL, WM_PAINT, WM_PAINT, PM_REMOVE); i++)
		{
			char name[64] = { 0 };
			GetClassNameA(msg.hwnd, name, sizeof(name));

			if (strstr(name, "WindowsForms")) DispatchMessageA(&msg);
			else ValidateRect(msg.hwnd, NULL); // the scene: the engine draws it itself when it is ready
		}
	}

	// Clicks and keys pressed during the work are not kept, otherwise all of them would work at once at the end
	void Progress::DropInput() const
	{
		const DWORD SHORT_WORK_MS = 250; // the window is not shown yet, the user does not notice such work

		if (GetTickCount() - openedAt < SHORT_WORK_MS) return;

		MSG msg;

		while (PeekMessageA(&msg, NULL, WM_MOUSEFIRST, WM_MOUSELAST, PM_REMOVE));
		while (PeekMessageA(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE));
		while (PeekMessageA(&msg, NULL, WM_NCMOUSEMOVE, WM_NCXBUTTONDBLCLK, PM_REMOVE));
	}
}
