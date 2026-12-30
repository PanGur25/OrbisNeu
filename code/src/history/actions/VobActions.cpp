// See VobActions.h

namespace GOTHIC_ENGINE {

	bool IsTemporaryVob(zCVob* vob)
	{
		return vob->dontWriteIntoArchive || vob->CastTo<oCVisualFX>() || vob == pfxManager.testVob || vob == pfxEditorVob;
	}

	bool ParentAction::Set(const KeptVob& parent)
	{
		if (!vob.IsInWorld() || !parent.IsInWorld()) return false;

		HandleParentChange(vob.Get(), parent.Get(), false, false);
		return vob.Get()->GetParentVob() == parent.Get();
	}

	bool WayAction::Set(bool exists)
	{
		zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

		if (!waynet || !first.IsInWorld() || !second.IsInWorld()) return false;

		zCWaypoint* from = waynet->SearchWaypoint(static_cast<zCVobWaypoint*>(first.Get()));
		zCWaypoint* to = waynet->SearchWaypoint(static_cast<zCVobWaypoint*>(second.Get()));

		if (!from || !to) return false;

		if (exists && !waynet->HasWay(from, to)) waynet->CreateWay(from, to);
		if (!exists && waynet->HasWay(from, to)) waynet->DeleteWay(from, to);

		return true;
	}
}
