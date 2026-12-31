// See GroupProperties.h

namespace GOTHIC_ENGINE {

	GroupProperties groupProperties;

	static const char* const PLACE = "trafoOSToWSPos";
	static const char* const NAME = "vobName";
	static const char* const VISUAL = "visual";

	// One line of the text of a vob: "name=type:value"
	struct PropLine
	{
		std::string name, type, value;

		bool Read(const std::string& line)
		{
			const size_t start = line.find_first_not_of(" \t");
			const size_t equal = line.find('=');
			const size_t colon = line.find(':', equal == std::string::npos ? 0 : equal);

			// the window does not show lines with a bracket either, they are the headers of objects
			if (start == std::string::npos || equal == std::string::npos || colon == std::string::npos
				|| line.find('[') != std::string::npos) return false;

			name = line.substr(start, equal - start);
			type = line.substr(equal + 1, colon - equal - 1);
			value = line.substr(colon + 1);

			// a flag of one bit is written as -1
			if (type == "bool" && value == "-1") value = "1";

			return type != "groupBegin" && type != "groupEnd";
		}
	};

	static std::vector<std::string> SplitLines(const std::string& text)
	{
		std::vector<std::string> lines;
		std::istringstream stream(text);
		std::string line;

		while (std::getline(stream, line))
		{
			if (!line.empty() && line.back() == '\r') line.pop_back();
			lines.push_back(line);
		}

		return lines;
	}

	static std::string GetText(zCVob* vob)
	{
		zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);
		zSTRING text;

		arch->SetStringEOL(zSTRING("\n"));
		arch->WriteObject(vob);
		arch->GetBufferString(text);
		arch->Close();
		zRELEASE(arch);

		return text.ToChar();
	}

	// The names of these are their addresses, two of them can't have the same one
	static bool HasOwnName(zCVob* vob)
	{
		return vob->CastTo<zCVobSpot>() || vob->CastTo<zCVobWaypoint>();
	}

	void GroupProperties::Loop()
	{
		zCVob* const active = theApp.GetSelectedVob();

		if (!vobGroup.IsActive())
		{
			// the group is over, and the window still shows what was common
			if (shown && active && vobProperties.current_object == active && shows == vobProperties.shows) vobProperties.SelectObject(active, false);

			shown = false;
			return;
		}

		if (!active || vobProperties.current_object != active || picking.GetPickMode() != SWM_VOBS) return;
		if (shown && version == vobGroup.GetVersion() && shows == vobProperties.shows) return;

		// another active vob or another group: the fields of the last one may be missing in the window
		if (shown && shows == vobProperties.shows) vobProperties.SelectObject(active, false);

		shown = true;
		version = vobGroup.GetVersion();
		shows = vobProperties.shows;
		Show();
	}

	void GroupProperties::Show()
	{
		struct Common
		{
			std::string type, value;
			size_t count;  // how many vobs have it
			bool differs;
		};

		const std::vector<zCVob*> members = vobGroup.GetMembers();
		std::unordered_map<std::string, Common> common;
		zCClassDef* const firstClass = members.front()->_GetClassDef();
		bool sameClass = true, ownNames = false;

		for (size_t i = 0; i < members.size(); i++)
		{
			sameClass = sameClass && members[i]->_GetClassDef() == firstClass;
			ownNames = ownNames || HasOwnName(members[i]);

			for (const std::string& text : SplitLines(GetText(members[i])))
			{
				PropLine line;
				if (!line.Read(text)) continue;

				if (!i)
				{
					const Common entry = { line.type, line.value, 1, false };
					common.insert(std::make_pair(line.name, entry));
					continue;
				}

				const auto found = common.find(line.name);

				if (found == common.end() || found->second.count != i || found->second.type != line.type) continue;

				found->second.count++;
				found->second.differs = found->second.differs || _stricmp(found->second.value.c_str(), line.value.c_str());
			}
		}

		// the number, the class, and then the names. "!": the values are different
		std::string list = std::to_string(members.size()) + "\n" + (sameClass ? firstClass->className.ToChar() : "") + "\n";

		for (const auto& entry : common)
		{
			const std::string& name = entry.first;

			if (entry.second.count != members.size() || name == "trafoOSToWSRot" || name == "bbox3DWS" || name == NAME && ownNames) continue;

			// the place is the one of the active vob, the others go along with it
			list += (entry.second.differs && name != PLACE ? "!" : "") + name + "\n";
		}

		static auto showGroup = (callVoidFunc)GetProcAddress(theApp.module, "ShowGroupProps");

		Stack_PushString(list.c_str());
		showGroup();
	}

	void GroupProperties::Apply(const std::string& changes)
	{
		zCVob* const active = theApp.GetSelectedVob();

		if (!vobGroup.IsActive() || !active || Grab.IsActive()) return;

		const std::vector<zCVob*> members = vobGroup.GetMembers();
		std::unordered_map<std::string, std::string> wanted;
		zVEC3 step(0.0f, 0.0f, 0.0f);

		for (const std::string& line : SplitLines(changes))
		{
			const size_t equal = line.find('=');
			if (equal == std::string::npos) continue;

			const std::string name = line.substr(0, equal), value = line.substr(equal + 1);
			zVEC3 place;

			if (name != PLACE) wanted[name] = value;
			else if (sscanf_s(value.c_str(), "%f %f %f", &place[VX], &place[VY], &place[VZ]) == 3) step = place - active->GetPositionWorld();
		}

		for (zCVob* vob : members) history.BeforeEdit(vob);

		if (!wanted.empty())
		{
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

			for (zCVob* vob : members)
			{
				std::string text, name = vob->GetVobName().ToChar();
				std::string visual = vob->GetVisual() ? vob->GetVisual()->GetVisualName().ToChar() : "";
				std::unordered_set<std::string> done;
				bool changed = false;

				for (std::string line : SplitLines(GetText(vob)))
				{
					PropLine prop;

					// a nested object may have a line of the same name, the window shows the first one
					if (prop.Read(line) && done.insert(prop.name).second)
					{
						const auto found = wanted.find(prop.name);

						if (found != wanted.end() && found->second != prop.value)
						{
							line = line.substr(0, line.find(':', line.find('=')) + 1) + found->second;
							changed = true;
							if (prop.name == NAME) name = found->second;
							if (prop.name == VISUAL) visual = found->second;
						}
					}

					text += line + "\n";
				}

				if (changed) vobProperties.ReadText(vob, text.c_str(), name.c_str(), visual.c_str(), FALSE, false);
			}

			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
		}

		if (step.Length() > 0.0f)
		{
			GroupMove move;
			move.Begin();

			zMAT4 pivot = move.GetStart();
			pivot.SetTranslation(pivot.GetTranslation() + step);
			move.Apply(pivot);
		}

		worldChanges.Set(true);
		vobProperties.SelectObject(active, false); // the values as the vob has taken them
	}
}
