// Which people and monsters the scripts place at the points of the world

namespace GOTHIC_ENGINE {

	RespawnView respawnView;

	void RespawnView::Clear()
	{
		active = false;
		ClearFunctions();
		DeleteAndClearMap(people);
	}

	void RespawnView::ClearFunctions()
	{
		functions.DeleteList();
	}

	void RespawnView::AddFunction(zSTRING function)
	{
		if (!functions.IsInList(function)) functions.InsertEnd(function);
	}

	// The functions call Wld_InsertNpc, its hook gives the names to AddMonster
	void RespawnView::Collect()
	{
		for (int i = 0; i < functions.GetNumInList(); i++)
		{
			auto function = functions.GetSafe(i);

			if (parser->GetSymbol(function)) parser->CallFunc(function.Upper());
		}

		active = true;
	}

	void RespawnView::AddMonster(const zSTRING& point, const CString& monster)
	{
		auto& found = people[point];

		if (!found.IsNull())
		{
			found.GetValue()->monsters.Insert(monster);
			return;
		}

		auto entry = new RespawnEntry();
		entry->monsters.Insert(monster);
		people.Insert(point, entry);
	}

	void RespawnView::RememberTime()
	{
		ogame->GetWorldTimer()->GetTime(hour, minute);
	}

	void RespawnView::ReturnTime()
	{
		ogame->GetWorldTimer()->SetTime(hour, minute);
	}

	void RespawnView::PrintAt(const zVEC3& place, const CString& text) const
	{
		const int MARGIN = 500; // a name goes before its point leaves the radius

		zPOINT2 onScreen;
		zPOINT3 inCamera = ogame->GetCamera()->Transform(place);

		if (inCamera[VZ] <= 0 || inCamera[VZ] >= radius - MARGIN) return;

		ogame->GetCamera()->Project(&inCamera, onScreen[VX], onScreen[VY]);
		screen->Print(screen->anx(onScreen[VX]), screen->any(onScreen[VY]), text);
	}

	void RespawnView::Render()
	{
		if (!active) return;

		zTBBox3D bbox;
		zCArray<zCVob*> found;
		const zVEC3 center = ogame->GetCamera()->GetVob()->GetPositionWorld();

		for (int i = 0; i < 3; i++)
		{
			bbox.mins[i] = center[i] - radius;
			bbox.maxs[i] = center[i] + radius;
		}

		ogame->GetWorld()->CollectVobsInBBox3D(found, bbox);
		screen->SetFontColor(zCOLOR(255, 255, 255));

		for (int i = 0; i < found.GetNumInList(); i++)
		{
			zCVob* vob = found.GetSafe(i);
			const bool isSpot = dynamic_cast<zCVobSpot*>(vob) != NULL;

			if (!isSpot && !dynamic_cast<zCVobWaypoint*>(vob)) continue;

			auto& point = people[vob->GetVobName()];

			if (point.IsNull()) continue;

			auto& monsters = point.GetValue()->monsters;
			CString names = "";

			for (int k = 0; k < monsters.GetNumInList(); k++)
			{
				if (k) names += " | ";
				names += monsters.GetSafe(k);
			}

			PrintAt(vob->GetPositionWorld() + zVEC3(0, isSpot ? 350 : 150, 0), names);
		}
	}
}
