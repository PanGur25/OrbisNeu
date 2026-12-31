// See BoxFilter.h

namespace GOTHIC_ENGINE {

	struct BoxKind
	{
		const char* option;
		bool (*has)(zCVob* vob);
	};

	// The first one which fits counts, so every vob has only one kind
	static const BoxKind boxKinds[] =
	{
		{ "boxTakesItems",      [](zCVob* vob) { return vob->CastTo<oCItem>() != NULL; } },
		{ "boxTakesMobs",       [](zCVob* vob) { return vob->CastTo<oCMOB>() != NULL; } },
		{ "boxTakesWaypoints",  [](zCVob* vob) { return vob->CastTo<zCVobWaypoint>() != NULL; } },
		{ "boxTakesFreepoints", [](zCVob* vob) { return vob->CastTo<zCVobSpot>() != NULL; } },
		{ "boxTakesLights",     [](zCVob* vob) { return vob->CastTo<zCVobLight>() != NULL; } },
		{ "boxTakesSounds",     [](zCVob* vob) { return vob->CastTo<zCVobSound>() != NULL; } },
		{ "boxTakesZones",      [](zCVob* vob) { return vob->CastTo<zCZone>() != NULL; } },
		{ "boxTakesMovers",     [](zCVob* vob) { return vob->CastTo<zCMover>() != NULL; } },
		{ "boxTakesTriggers",   [](zCVob* vob) { return vob->CastTo<zCTriggerBase>() || !vob->GetVisual(); } },
		{ "boxTakesEffects",    [](zCVob* vob) { return vob->GetVisual()->CastTo<zCParticleFX>() != NULL; } },
		{ "boxTakesDecals",     [](zCVob* vob) { return vob->GetVisual()->CastTo<zCDecal>() != NULL; } },
		{ "boxTakesObjects",    [](zCVob* vob) { return true; } }
	};

	BoxFilter::BoxFilter()
	{
		for (const BoxKind& kind : boxKinds) takes.push_back(theApp.options.GetIntVal(kind.option) != 0);

		hidden = theApp.options.GetIntVal("showInvisibleVobs") != 0;
		marks = zCVob::s_showHelperVisuals != FALSE;
	}

	bool IsForGroup(zCVob* vob)
	{
		return vob && vob->globalVobTreeNode && vob->GetHomeWorld() == ogame->GetWorld() && !IsTemporaryVob(vob) && !IsSpacerVob(vob)
			&& vob != ogame->GetCameraVob() && !vob->CastTo<zCVobLevelCompo>()
			&& !dynamic_cast<zCCSCamera*>(vob) && !dynamic_cast<zCCamTrj_KeyFrame*>(vob);
	}

	// The box must not take what nobody sees
	bool BoxFilter::IsSeen(zCVob* vob) const
	{
		if (!vob->GetVisual() || vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>()) return marks;

		return hidden || vob->GetShowVisual();
	}

	bool BoxFilter::Matches(zCVob* vob) const
	{
		if (!IsForGroup(vob) || vobHiding.IsHidden(vob) || !IsSeen(vob) || !picking.MatchesFilter(vob)) return false;

		for (size_t i = 0; i < takes.size(); i++)
		{
			if (boxKinds[i].has(vob)) return takes[i];
		}

		return false;
	}
}
