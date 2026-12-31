// See DragMouse.h

namespace GOTHIC_ENGINE {

	bool SlowKeyHeld()
	{
		return zinput->KeyPressed(KEY_LSHIFT) || zinput->KeyPressed(KEY_RSHIFT);
	}

	void DragMouse::Start()
	{
		picking.TryPickMouse();

		x = seenX = picking.pickTryEntry.ax;
		y = seenY = picking.pickTryEntry.ay;
		jumpX = jumpY = 0.0f;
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

		jumpX = jumpY = 0.0f;

		if (!GetCursorPos(&now) || !GetWindowRect(hWndApp, &scene)) return;

		const float scaleX = (float)zrenderer->vid_xdim / max(scene.right - scene.left, 1L);
		const float scaleY = (float)zrenderer->vid_ydim / max(scene.bottom - scene.top, 1L);
		const float wayX = (now.x - cursor.x) * scaleX;
		const float wayY = (now.y - cursor.y) * scaleY;

		x += wayX * speed;
		y += wayY * speed;
		seenX += wayX;
		seenY += wayY;
		cursor = now;

		CrossEdge(scaleX, scaleY);
	}

	// The new place of the cursor becomes the start of the next step, so the jump itself is not counted
	void DragMouse::CrossEdge(float scaleX, float scaleY)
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

		jumpX = (target.x - cursor.x) * scaleX;
		jumpY = (target.y - cursor.y) * scaleY;
		seenX += jumpX;
		seenY += jumpY;

		SetCursorPos(target.x, target.y);
		Pause();
	}
}
