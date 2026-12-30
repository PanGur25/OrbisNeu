// The names which the game expects for the folders of its resources, and which of them a misspelled folder means

namespace GOTHIC_ENGINE {

	class FolderNames
	{
	public:
		// The folders which the game looks for inside of "parent", a path from _WORK\DATA in capital letters. "" is _WORK\DATA itself
		static std::vector<std::string> ExpectedIn(const std::string& parent);

		// The expected name which "name" is a misspelling of, or an empty text. Both are in capital letters
		static std::string Guess(const std::string& name, const std::vector<std::string>& expected);

	private:
		static std::string OnlyLetters(const std::string& name);
		static int Mistakes(const std::string& a, const std::string& b);
	};
}
