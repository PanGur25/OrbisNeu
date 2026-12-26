// Lines and polygons on top of the world

namespace GOTHIC_ENGINE {

	// Draw a line with a specific color
	void DrawLine(zCCamera *cam, zCVob* v1, zCVob* v2, zCOLOR col)
	{
		if (!cam || !v1 || !v2) return;

		zVEC3 wsPoint1, wsPoint2, csPoint1, csPoint2;
		zVEC3 ssPoint1, ssPoint2;

		wsPoint1 = v1->GetPositionWorld();
		wsPoint2 = v2->GetPositionWorld();
		csPoint1 = cam->Transform(wsPoint1);
		csPoint2 = cam->Transform(wsPoint2);
		Alg_ClipAtZ0(csPoint1, csPoint2);

		if (csPoint1[VZ] >= 0)
		{
			cam->Project(&csPoint1, ssPoint1[VX], ssPoint1[VY]);
		}
		else return;

		if (csPoint2[VZ] >= 0)
		{
			cam->Project(&csPoint2, ssPoint2[VX], ssPoint2[VY]);
		}
		else return;

		float camSpaceInf1 = (csPoint1[VZ] != 0 ? 1 / csPoint1[VZ] : 0);
		float camSpaceInf2 = (csPoint1[VZ] != 0 ? 1 / csPoint2[VZ] : 0);

		int x1 = (int)ssPoint1[VX];
		int y1 = (int)ssPoint1[VY];
		int x2 = (int)ssPoint2[VX];
		int y2 = (int)ssPoint2[VY];
		if (!screen->ClipLine(x1, y1, x2, y2)) return;

		if (zrenderer) zrenderer->DrawLineZ((float)x1, (float)y1, camSpaceInf1, (float)x2, (float)y2, camSpaceInf2, col);

		if (csPoint1[VZ]<1000)
		{
			screen->Print(screen->anx(x1), screen->any(y1), v1->GetVobName());
		}
		if (csPoint2[VZ]<1000)
		{
			screen->Print(screen->anx(x2), screen->any(x2), v2->GetVobName());
		}
	}

	void DrawPolygon(zCPolygon* poly, zCOLOR& color)
	{
		// protect ptr
		if (!poly)
			return;

		// run through all points of the polygon
		for (int i = 0; i < poly->polyNumVert; i++)
		{
			// get vertex coordinates
			zVEC3 vtx1 = poly->vertex[i]->position;

			// choice of next vertex index, taking into account the last
			int next = (i + 1 >= poly->polyNumVert) ? 0 : i + 1;

			// get next vertex coordinates
			zVEC3 vtx2 = poly->vertex[next]->position;

			// draw a line with two points
			zlineCache->Line3D(vtx1, vtx2, color, 0);
		}
	};

	inline void DrawPolygon(zCPolygon* p, const zCOLOR& clr, int drawFlag)
	{
		if (!p)
			return;

		for (unsigned char i = 0; i < p->polyNumVert; i++)
		{
			zVEC3 vtx1 = p->vertex[i]->position;
			int next = (i + 1 >= p->polyNumVert) ? 0 : i + 1;
			zVEC3 vtx2 = p->vertex[next]->position;
			zlineCache->Line3D(vtx1, vtx2, clr, drawFlag);
		}
	}
}
