// See FolderNames.h

namespace GOTHIC_ENGINE {

	std::vector<std::string> FolderNames::ExpectedIn(const std::string& parent)
	{
		static const struct { const char* parent; const char* names; } known[] = {
			{ "",                 "ANIMS MESHES TEXTURES WORLDS SOUND SCRIPTS PRESETS MUSIC VIDEO" },
			{ "ANIMS",            "_COMPILED" },
			{ "MESHES",           "_COMPILED" },
			{ "TEXTURES",         "_COMPILED" },
			{ "SCRIPTS",          "_COMPILED CONTENT SYSTEM" },
			{ "SCRIPTS\\CONTENT", "CUTSCENE" },
			{ "SOUND",            "SFX SPEECH" } };

		std::vector<std::string> names;

		for (int i = 0; i < sizeof(known) / sizeof(known[0]); i++)
		{
			if (parent != known[i].parent) continue;

			std::istringstream stream(known[i].names);
			for (std::string name; stream >> name;) names.push_back(name);
		}

		return names;
	}

	std::string FolderNames::OnlyLetters(const std::string& name)
	{
		std::string letters;

		for (size_t i = 0; i < name.length(); i++)
			if (!strchr(" _-.", name[i])) letters += name[i];

		return letters;
	}

	// How many letters are wrong, missing, extra or swapped with the next one
	int FolderNames::Mistakes(const std::string& a, const std::string& b)
	{
		std::vector<std::vector<int>> cost(a.length() + 1, std::vector<int>(b.length() + 1));

		for (size_t i = 0; i <= a.length(); i++)
		{
			for (size_t k = 0; k <= b.length(); k++)
			{
				if (!i || !k)
				{
					cost[i][k] = i + k;
					continue;
				}

				cost[i][k] = min(min(cost[i - 1][k], cost[i][k - 1]) + 1, cost[i - 1][k - 1] + (a[i - 1] != b[k - 1]));

				if (i > 1 && k > 1 && a[i - 1] == b[k - 2] && a[i - 2] == b[k - 1]) cost[i][k] = min(cost[i][k], cost[i - 2][k - 2] + 1);
			}
		}

		return cost[a.length()][b.length()];
	}

	std::string FolderNames::Guess(const std::string& name, const std::vector<std::string>& expected)
	{
		const std::string letters = OnlyLetters(name);
		std::string best;
		int fewest = INT_MAX;

		for (size_t i = 0; i < expected.size(); i++)
		{
			const std::string& wanted = expected[i];

			// "Scripts_DE", "Meshes2": another folder on purpose, not a mistake
			if (name.length() > wanted.length() && !name.compare(0, wanted.length(), wanted) && strchr(" _-.0123456789", name[wanted.length()])) continue;

			const std::string right = OnlyLetters(wanted);
			const int allowed = right.length() < 4 ? 0 : right.length() < 6 ? 1 : 2;
			const int mistakes = Mistakes(letters, right);

			if (mistakes > allowed || mistakes > fewest) continue;

			best = mistakes == fewest ? "" : wanted; // fits two of them: no guess
			fewest = mistakes;
		}

		return best;
	}
}
