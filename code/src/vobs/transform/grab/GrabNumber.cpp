// See GrabNumber.h

namespace GOTHIC_ENGINE {

	void GrabNumber::Clear()
	{
		for (int i = 0; i < FIELDS; i++)
		{
			text[i].clear();
			minus[i] = false;
		}

		field = 0;
		count = 1;
	}

	void GrabNumber::ReadKeys(int newCount)
	{
		static const int digits[10][2] = {
			{ KEY_0, KEY_NUMPAD0 }, { KEY_1, KEY_NUMPAD1 }, { KEY_2, KEY_NUMPAD2 }, { KEY_3, KEY_NUMPAD3 }, { KEY_4, KEY_NUMPAD4 },
			{ KEY_5, KEY_NUMPAD5 }, { KEY_6, KEY_NUMPAD6 }, { KEY_7, KEY_NUMPAD7 }, { KEY_8, KEY_NUMPAD8 }, { KEY_9, KEY_NUMPAD9 } };
		const size_t MAX_LENGTH = 9;

		count = newCount;
		if (field >= count) field = 0;

		std::string& now = text[field];

		for (int i = 0; i < 10; i++)
		{
			if ((KeyClick(digits[i][0]) || KeyClick(digits[i][1])) && now.length() < MAX_LENGTH) now += (char)('0' + i);
		}

		if ((KeyClick(KEY_PERIOD) || KeyClick(KEY_COMMA) || KeyClick(KEY_DECIMAL)) && now.find('.') == std::string::npos) now += '.';

		if (KeyClick(KEY_MINUS) || KeyClick(KEY_SUBTRACT)) minus[field] = !minus[field];

		if (KeyClick(KEY_BACK))
		{
			if (!now.empty()) now.erase(now.length() - 1);
			else minus[field] = false;
		}

		if (KeyClick(KEY_TAB) && IsActive()) field = (field + 1) % count;
	}

	bool GrabNumber::IsActive() const
	{
		for (int i = 0; i < count; i++)
		{
			if (!text[i].empty() || minus[i]) return true;
		}

		return false;
	}

	float GrabNumber::Get(int index, float empty) const
	{
		if (!IsTyped(index)) return empty;

		const float value = (float)atof(text[index].c_str());

		return minus[index] ? -value : value;
	}

	std::string GrabNumber::GetText(int index) const
	{
		return (minus[index] ? "-" : "") + text[index] + (index == field ? "_" : "");
	}
}
