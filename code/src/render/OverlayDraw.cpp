// Smooth lines and polygons in the pixels of the screen, over the scene: for the gizmo and for the axes of the world

namespace GOTHIC_ENGINE {

	// world-space position -> screen pixel coordinates
	// (the same projection math as in AB_Debug::ManageLines / GetProjection)
	static bool WorldToPixel(zVEC3 world, float& px, float& py)
	{
		auto pCamera = ogame->GetCamera();
		if (!pCamera)
			return false;

		px = FLT_MAX;
		py = FLT_MAX;

		pCamera->Activate();

		zVEC3 vec = pCamera->camMatrix * world;
		if (vec[2] <= 0)
			return false;

		pCamera->Project(&vec, px, py);

		return px != FLT_MAX && py != FLT_MAX;
	}

	static zCTexture* s_overlayTex = NULL;

	static zCOLOR OverlayColor(const winzigizmo_color& c, float alpha)
	{
		return zCOLOR((int)(c.r * 255.0f + 0.5f), (int)(c.g * 255.0f + 0.5f), (int)(c.b * 255.0f + 0.5f),
			(int)(c.a * alpha * 255.0f + 0.5f));
	}

	static void OverlayVertex(zTRndSimpleVertex& v, const winzigizmo_vec2& p, const zCOLOR& color)
	{
		v.pos = zVEC2(p.x, p.y);
		v.z = 1.0f;
		v.uv = zVEC2(0.5f, 0.5f);
		v.color = color;
	}

	// Offset of the outline at point i for a half width of 1, to the left of the direction of travel
	static winzigizmo_vec2 LineMiter(const winzigizmo_vec2* p, int count, int i, bool closed)
	{
		winzigizmo_vec2 n[2];
		int used = 0;

		for (int k = 0; k < 2; k++)
		{
			int a = i - 1 + k;
			int b = a + 1;

			if (closed)
			{
				a = (a + count) % count;
				b %= count;
			}
			else if (a < 0 || b >= count) continue;

			float dx = p[b].x - p[a].x;
			float dy = p[b].y - p[a].y;
			float len = sqrtf(dx * dx + dy * dy);

			if (len < 1e-4f) continue;

			n[used].x = dy / len;
			n[used].y = -dx / len;
			used++;
		}

		winzigizmo_vec2 res = { 0, 0 };

		if (used == 1) res = n[0];
		else if (used == 2)
		{
			float x = n[0].x + n[1].x;
			float y = n[0].y + n[1].y;
			float k = 2.0f / max(x * x + y * y, 0.5f); // limits the length at sharp corners

			res.x = x * k;
			res.y = y * k;
		}

		return res;
	}

	static void DrawOverlayLine(const winzigizmo_vec2* p, int count, bool closed, const winzigizmo_color& color, float thickness)
	{
		// Opaque in the middle and transparent at the edges: an anti-aliased line in one fan per segment
		const float half = max(thickness, 1.0f);
		const zCOLOR solid = OverlayColor(color, 1.0f);
		const zCOLOR clear = OverlayColor(color, 0.0f);

		for (int i = 0; i < (closed ? count : count - 1); i++)
		{
			int j = (i + 1) % count;
			winzigizmo_vec2 mi = LineMiter(p, count, i, closed);
			winzigizmo_vec2 mj = LineMiter(p, count, j, closed);

			winzigizmo_vec2 li = { p[i].x + mi.x * half, p[i].y + mi.y * half };
			winzigizmo_vec2 ri = { p[i].x - mi.x * half, p[i].y - mi.y * half };
			winzigizmo_vec2 lj = { p[j].x + mj.x * half, p[j].y + mj.y * half };
			winzigizmo_vec2 rj = { p[j].x - mj.x * half, p[j].y - mj.y * half };

			zTRndSimpleVertex v[6];
			OverlayVertex(v[0], p[i], solid);
			OverlayVertex(v[1], li, clear);
			OverlayVertex(v[2], lj, clear);
			OverlayVertex(v[3], p[j], solid);
			OverlayVertex(v[4], rj, clear);
			OverlayVertex(v[5], ri, clear);

			zrenderer->DrawPolySimple(s_overlayTex, v, 6);
		}
	}

	static void DrawOverlayPolygon(const winzigizmo_vec2* p, int count, bool antialias, const winzigizmo_color& color)
	{
		const int MAX_VERTS = 8; // the renderer copies the vertices into a fixed buffer
		const zCOLOR solid = OverlayColor(color, 1.0f);
		const zCOLOR clear = OverlayColor(color, 0.0f);
		zTRndSimpleVertex v[MAX_VERTS];

		for (int first = 1; first + 1 < count; first += MAX_VERTS - 2)
		{
			int n = 0;
			OverlayVertex(v[n++], p[0], solid);

			for (int i = first; i < count && n < MAX_VERTS; i++)
			{
				OverlayVertex(v[n++], p[i], solid);
			}

			zrenderer->DrawPolySimple(s_overlayTex, v, n);
		}

		if (!antialias) return;

		// One pixel of falloff outside. Polygons are clockwise on screen, so "left" is outside
		for (int i = 0; i < count; i++)
		{
			int j = (i + 1) % count;
			winzigizmo_vec2 mi = LineMiter(p, count, i, true);
			winzigizmo_vec2 mj = LineMiter(p, count, j, true);
			winzigizmo_vec2 oi = { p[i].x + mi.x, p[i].y + mi.y };
			winzigizmo_vec2 oj = { p[j].x + mj.x, p[j].y + mj.y };

			OverlayVertex(v[0], p[i], solid);
			OverlayVertex(v[1], oi, clear);
			OverlayVertex(v[2], oj, clear);
			OverlayVertex(v[3], p[j], solid);

			zrenderer->DrawPolySimple(s_overlayTex, v, 4);
		}
	}

	static bool LoadOverlayTexture()
	{
		if (!s_overlayTex)
		{
			zSTRING name = "WHITE.TGA";
			s_overlayTex = zCTexture::Load(name, 0);
		}

		return s_overlayTex != NULL;
	}

	// Renderer settings for drawing over the scene; the old ones come back at the end of the block
	struct OverlayState
	{
		const zTRnd_AlphaBlendFunc func;
		const zTRnd_AlphaBlendSource source;
		const zTRnd_ZBufferCmp compare;
		const int write;

		OverlayState() :
			func(zrenderer->GetAlphaBlendFunc()), source(zrenderer->GetAlphaBlendSource()),
			compare(zrenderer->GetZBufferCompare()), write(zrenderer->GetZBufferWriteEnabled())
		{
			zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
			zrenderer->SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
			zrenderer->SetZBufferCompare(zRND_ZBUFFER_CMP_ALWAYS);
			zrenderer->SetZBufferWriteEnabled(FALSE);
		}

		~OverlayState()
		{
			zrenderer->SetZBufferWriteEnabled(write);
			zrenderer->SetZBufferCompare(compare);
			zrenderer->SetAlphaBlendSource(source);
			zrenderer->SetAlphaBlendFunc(func);
		}
	};
}
