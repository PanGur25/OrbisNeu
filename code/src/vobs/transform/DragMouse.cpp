// See DragMouse.h

namespace GOTHIC_ENGINE {

	bool SlowKeyHeld()
	{
		return zinput->KeyPressed(KEY_LSHIFT) || zinput->KeyPressed(KEY_RSHIFT);
	}

	void DragMouse::Start()
	{
		picking.TryPickMouse();

		x = picking.pickTryEntry.ax;
		y = picking.pickTryEntry.ay;
		Pause();
	}

	void DragMouse::Pause()
	{
		GetCursorPos(&cursor);
	}

	void DragMouse::Update(float speed)
	{
		POINT now;
		RECT scene;

		if (!GetCursorPos(&now) || !GetWindowRect(hWndApp, &scene)) return;

		const float width = (float)max(scene.right - scene.left, 1L);
		const float height = (float)max(scene.bottom - scene.top, 1L);

		x += (now.x - cursor.x) * speed * zrenderer->vid_xdim / width;
		y += (now.y - cursor.y) * speed * zrenderer->vid_ydim / height;
		cursor = now;

		CrossEdge();
	}

	// The new place of the cursor becomes the start of the next step, so the jump itself is not counted
	void DragMouse::CrossEdge()
	{
		const LONG BORDER = 2;
		MONITORINFO monitor;
		RECT scene, area;

		monitor.cbSize = sizeof monitor;

		if (!GetWindowRect(hWndApp, &scene)
			|| !GetMonitorInfo(MonitorFromWindow(hWndApp, MONITOR_DEFAULTTONEAREST), &monitor)
			|| !IntersectRect(&area, &scene, &monitor.rcMonitor)) return;

		if (area.right - area.left < 8 * BORDER || area.bottom - area.top < 8 * BORDER) return;

		POINT target = cursor;

		if (cursor.x < area.left + BORDER) target.x = area.right - 2 * BORDER;
		else if (cursor.x >= area.right - BORDER) target.x = area.left + 2 * BORDER;

		if (cursor.y < area.top + BORDER) target.y = area.bottom - 2 * BORDER;
		else if (cursor.y >= area.bottom - BORDER) target.y = area.top + 2 * BORDER;

		if (target.x == cursor.x && target.y == cursor.y) return;

		SetCursorPos(target.x, target.y);
		Pause();
	}
}
