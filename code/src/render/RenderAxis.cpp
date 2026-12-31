// The axes of the world as the camera sees them: a small old compass in the corner of the scene

namespace GOTHIC_ENGINE {

	struct AxisArm
	{
		int axis;    // of the engine
		float side;  // 1 the arrow, -1 the back end
		float x, y;  // where it points on the screen, 1 is the whole length
		float depth; // away from the camera
	};

	static winzigizmo_color AxisTint(const winzigizmo_color& color, float light, float alpha)
	{
		const winzigizmo_color result = { min(color.r * light, 1.0f), min(color.g * light, 1.0f), min(color.b * light, 1.0f), alpha };

		return result;
	}

	static winzigizmo_vec2 AxisPoint(const winzigizmo_vec2& from, float x, float y)
	{
		const winzigizmo_vec2 result = { from.x + x, from.y + y };

		return result;
	}

	// A plate of dark iron with a bronze ring, which is lit from the upper left
	static void DrawAxisPlate(const winzigizmo_vec2& center, float radius, float scale)
	{
		const int COUNT = 48;
		const winzigizmo_color iron = { 0.07f, 0.06f, 0.05f, 0.62f };
		const winzigizmo_color bronze = { 0.50f, 0.37f, 0.20f, 1.0f };
		winzigizmo_vec2 rim[COUNT + 1], groove[COUNT + 1];

		for (int i = 0; i <= COUNT; i++)
		{
			const float angle = 6.2831853f * i / COUNT;

			rim[i] = AxisPoint(center, cosf(angle) * radius, sinf(angle) * radius);
			groove[i] = AxisPoint(center, cosf(angle) * (radius - 4.0f * scale), sinf(angle) * (radius - 4.0f * scale));
		}

		DrawOverlayPolygon(rim, COUNT, false, iron);

		for (int i = 0; i < COUNT; i++)
		{
			const float light = 0.5f - 0.5f * sinf(6.2831853f * (i + 0.5f) / COUNT + 0.7854f); // 1 at the upper left

			DrawOverlayLine(rim + i, 2, false, AxisTint(bronze, 0.55f + 0.95f * light, 0.95f), 3.2f * scale);
			DrawOverlayLine(groove + i, 2, false, AxisTint(bronze, 0.75f - 0.55f * light, 0.8f), 1.2f * scale);
		}

		for (int i = 0; i < 8; i++)
		{
			const float angle = 0.7853982f * i;
			const float length = (i % 2 ? 4.0f : 8.0f) * scale;
			const winzigizmo_vec2 notch[2] =
			{
				AxisPoint(center, cosf(angle) * (radius - 5.0f * scale), sinf(angle) * (radius - 5.0f * scale)),
				AxisPoint(center, cosf(angle) * (radius - 5.0f * scale - length), sinf(angle) * (radius - 5.0f * scale - length))
			};

			DrawOverlayLine(notch, 2, false, AxisTint(bronze, 0.9f, 0.7f), 1.4f * scale);
		}
	}

	static void DrawAxisDot(const winzigizmo_vec2& center, float radius, const winzigizmo_color& color)
	{
		const int COUNT = 12;
		winzigizmo_vec2 p[COUNT];

		for (int i = 0; i < COUNT; i++) p[i] = AxisPoint(center, cosf(6.2831853f * i / COUNT) * radius, sinf(6.2831853f * i / COUNT) * radius);

		DrawOverlayPolygon(p, COUNT, true, color);
	}

	static void DrawAxisLetter(const winzigizmo_vec2& place, zSTRING letter, const winzigizmo_color& color)
	{
		screen->SetFont("FONT_OLD_10_WHITE_HI.TGA");
		screen->SetFontColor(OverlayColor(color, 1.0f));

		const int x = screen->anx((int)place.x) - screen->FontSize(letter) / 2;
		const int y = screen->any((int)place.y) - screen->FontY() / 2;

		screen->Print(x, y, letter);
		screen->SetFontColor(zCOLOR(255, 255, 255));
	}

	static void DrawAxisArm(const AxisArm& arm, const winzigizmo_vec2& center, float length, float scale)
	{
		static const winzigizmo_color colors[3] = { { 0.78f, 0.22f, 0.15f, 1.0f }, { 0.47f, 0.66f, 0.24f, 1.0f }, { 0.33f, 0.50f, 0.80f, 1.0f } };

		const winzigizmo_color& tint = colors[HumanAxes::FromEngine(arm.axis)];
		const zSTRING letter(HumanAxes::Letter(arm.axis));
		const float light = 0.85f - 0.3f * arm.depth; // the near ones are brighter
		const float flat = sqrtf(arm.x * arm.x + arm.y * arm.y);
		const winzigizmo_vec2 end = AxisPoint(center, arm.x * length, arm.y * length);

		if (arm.side < 0.0f)
		{
			const winzigizmo_vec2 line[2] = { center, end };
			const winzigizmo_color dim = AxisTint(tint, light * 0.6f, 0.55f);

			DrawOverlayLine(line, 2, false, dim, 1.3f * scale);
			DrawAxisDot(end, 2.2f * scale, dim);
			return;
		}

		const winzigizmo_color color = AxisTint(tint, light, 1.0f);

		// it points at the camera or away from it: there is nothing to draw but its end
		if (flat < 0.12f)
		{
			DrawAxisDot(center, 5.0f * scale, color);
			DrawAxisLetter(AxisPoint(center, 0.0f, -14.0f * scale), letter, color);
			return;
		}

		const float dx = arm.x / flat, dy = arm.y / flat;
		const float head = min(13.0f * scale, flat * length * 0.7f);
		const float half = 5.0f * scale;
		const winzigizmo_vec2 neck = AxisPoint(end, -dx * head, -dy * head);
		const winzigizmo_vec2 line[2] = { center, neck };
		const winzigizmo_vec2 left[3] = { end, AxisPoint(neck, -dy * half, dx * half), neck };
		const winzigizmo_vec2 right[3] = { end, neck, AxisPoint(neck, dy * half, -dx * half) };

		DrawOverlayLine(line, 2, false, color, 2.4f * scale);
		DrawOverlayPolygon(left, 3, true, AxisTint(color, dy - dx > 0.0f ? 1.2f : 0.7f, 1.0f)); // two sides of a tip
		DrawOverlayPolygon(right, 3, true, AxisTint(color, dy - dx > 0.0f ? 0.7f : 1.2f, 1.0f));
		DrawAxisLetter(AxisPoint(end, dx * 11.0f * scale, dy * 11.0f * scale), letter, AxisTint(color, 1.25f, 1.0f));
	}

	void Overlay::RenderAxis()
	{
		if (!theApp.options.GetIntVal("showAxisSystem") || !ogame->GetCameraVob() || !LoadOverlayTexture()) return;

		zCVob* const camera = ogame->GetCameraVob();
		const zVEC3 right = camera->GetRightVectorWorld();
		const zVEC3 up = camera->GetUpVectorWorld();
		const zVEC3 at = camera->GetAtVectorWorld();

		const float scale = max(zrenderer->vid_ydim / 1080.0f, 0.75f);
		const float radius = 86.0f * scale;
		const float margin = 14.0f * scale;
		const winzigizmo_vec2 center = { zrenderer->vid_xdim - radius - margin, radius + margin };

		std::vector<AxisArm> arms;

		for (int axis = 0; axis < 3; axis++)
		{
			for (float side = -1.0f; side <= 1.0f; side += 2.0f)
			{
				const AxisArm arm = { axis, side, right[axis] * side, -up[axis] * side, at[axis] * side };
				arms.push_back(arm);
			}
		}

		// the far ones first
		std::sort(arms.begin(), arms.end(), [](const AxisArm& a, const AxisArm& b) { return a.depth > b.depth; });

		const OverlayState state;

		DrawAxisPlate(center, radius, scale);

		for (const AxisArm& arm : arms) DrawAxisArm(arm, center, radius * 0.66f, scale);
	}
}
