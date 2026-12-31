// See HumanAxes.h

namespace GOTHIC_ENGINE {

	static bool IsAxisLetter(char letter) { return letter >= 'X' && letter <= 'Z'; }

	// A number without its sign keeps it that way: zero has none
	static void ChangeSign(std::string& part)
	{
		for (char& c : part)
		{
			if (c == '+') { c = '-'; return; }
			if (c == '-') { c = '+'; return; }
		}
	}

	std::string HumanAxes::Label(const char* gizmoText)
	{
		static const char DEGREE_SIGN = '\xB0';
		static const std::string GAP = "  ";

		const std::string text = gizmoText;
		std::vector<std::string> parts;

		for (size_t start = 0; start < text.size();)
		{
			const size_t end = min(text.find(GAP, start), text.size());

			parts.push_back(text.substr(start, end - start));
			start = end + GAP.size();
		}

		for (std::string& part : parts)
		{
			if (part.empty() || !IsAxisLetter(part[0])) return text; // around the look of the camera, or no axes at all

			part[0] = Letter(part[0] - 'X');
			if (part.find(DEGREE_SIGN) != std::string::npos) ChangeSign(part);
		}

		std::sort(parts.begin(), parts.end(), [](const std::string& a, const std::string& b) { return a[0] < b[0]; });

		std::string result;

		for (const std::string& part : parts) result += (result.empty() ? "" : GAP) + part;

		return result;
	}

	zCOLOR HumanAxes::LineColor(int axis)
	{
		switch (Letter(axis))
		{
		case 'X': return zCOLOR(255, 40, 30);
		case 'Y': return zCOLOR(40, 230, 30);
		default: return zCOLOR(50, 110, 255);
		}
	}

	void HumanAxes::PaintGizmo(winzigizmo_style& style)
	{
		const winzigizmo_color colors[3] = { style.axis[0], style.axis[1], style.axis[2] };

		for (int axis = 0; axis < 3; axis++) style.axis[axis] = colors[FromEngine(axis)];
	}
}
