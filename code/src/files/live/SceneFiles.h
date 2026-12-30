// New files for what is on the scene already: the models, textures and animations with these names are read again. The
// world itself stays as it is, with everything that is not saved.

namespace GOTHIC_ENGINE {

	class SceneFiles
	{
	public:
		// The path of a file which has changed. Other kinds of files are ignored
		void Add(const std::string& path);

		bool IsEmpty() const { return textures.empty() && models.empty(); }

		// Does the open world use any of them or miss a model with such a name
		bool AreUsed() const;

		// Returns how many vobs have got a model
		int Refresh() const;

	private:
		std::set<std::string> textures; // STONE.TGA
		std::set<std::string> models;   // without the ending: the engine has several files for one model
		bool animations;
		bool sounds;

		static std::string BaseName(const std::string& path);
		static void ForgetName(zSTRING& name, const std::set<std::string>& names);

		std::string ModelOf(zCVob* vob) const; // empty: the vob is not touched
		void ForgetModels() const;
		void ForgetTextures() const;

	public:
		SceneFiles() : animations(false), sounds(false) {}
	};
}
