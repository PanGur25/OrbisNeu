// Draws the list of polygons, lines and labels which the gizmo has produced for the frame

namespace GOTHIC_ENGINE {

	static void GizmoDrawText(const winzigizmo_vec2& p, const char* text, const winzigizmo_color& color)
	{
		screen->SetFont("FONT_OLD_10_WHITE_HI.TGA");
		screen->SetFontColor(OverlayColor(color, 1.0f));
		screen->Print(screen->anx((int)p.x), screen->any((int)p.y), text);
		screen->SetFontColor(zCOLOR(255, 255, 255));
	}

	// The only non-ASCII character is the degree sign: C2 B0 in UTF-8, B0 in the game fonts
	static std::string GizmoLabel(const char* utf8)
	{
		std::string text = utf8;

		text.erase(std::remove(text.begin(), text.end(), '\xC2'), text.end());

		return HumanAxes::Label(text.c_str());
	}

	void Gizmo::Render()
	{
		if (!s_gizmo.cmd_count || !screen || !LoadOverlayTexture()) return;

		const OverlayState state;

		for (int i = 0; i < s_gizmo.cmd_count; i++)
		{
			const winzigizmo_cmd& cmd = s_gizmo.cmds[i];
			const winzigizmo_vec2* p = s_gizmo.points + cmd.first;

			switch (cmd.type)
			{
			case WINZIGIZMO_CMD_POLYGON: DrawOverlayPolygon(p, cmd.count, cmd.antialias != 0, cmd.color); break;
			case WINZIGIZMO_CMD_POLYLINE: DrawOverlayLine(p, cmd.count, cmd.closed != 0, cmd.color, cmd.thickness); break;
			case WINZIGIZMO_CMD_TEXT: GizmoDrawText(*p, GizmoLabel(cmd.text).c_str(), cmd.color); break;
			}
		}
	}
}
