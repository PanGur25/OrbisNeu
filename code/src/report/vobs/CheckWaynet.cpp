// Error report, vobs: waypoints and freepoints

namespace GOTHIC_ENGINE {

	void ErrorReport::CheckWaypoint(zCVob* vob, ErrorReportNames& names)
	{
		zCWayNet* waynet = ogame->GetWorld()->wayNet;

		if (auto fp = vob->CastTo<zCVobSpot>())
		{
			auto fpName = fp->GetVobName();

			if (!names.spots.IsInList(fpName))
			{
				names.spots.InsertEnd(fpName);
			}
			else
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_NOT_UNIQ_NAME, vob, fpName + " (zCVobSpot)");
			}
		}
		else if (auto wp = vob->CastTo<zCVobWaypoint>())
		{
			auto wpName = wp->GetVobName();

			if (!names.waypoints.IsInList(wpName))
			{
				names.waypoints.InsertEnd(wpName);
			}
			else
			{
				AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_NOT_UNIQ_NAME, vob, wpName + " (zCVobWaypoint)");
			}

			if (wp->HasChildren())
			{
				AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_WP_HAS_CHILDREN, vob, wpName);
			}

			if (waynet)
			{
				zCWaypoint* wpNet = waynet->SearchWaypoint(wp);

				if (!wpNet)
				{
					AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, ERROR_REPORT_PROBLEM_TYPE_WP_NOT_IN_WAYNET, vob, wpName);
				}
				else
				{
					if (wpNet->GetNumberOfWays() == 0 && wp->GetVobName() != "TOT")
					{
						AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_WP_NO_CONNECTIONS, vob, wpName);
					}
				}
			}
		}
	}

	void ErrorReport::CheckStartWaypoint()
	{
#if ENGINE >= Engine_G2
		if (ogame->GetWorld()->wayNet)
		{
			auto wpTot = ogame->GetWorld()->wayNet->GetWaypoint("TOT");

			if (!wpTot)
			{
				AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_WP_NO_TOT, NULL, "");
			}
		}

#endif
	}
}
