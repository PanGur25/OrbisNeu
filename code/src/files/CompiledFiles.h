// The engine compiles a model or a texture once and later reads only the compiled file, even if the source has changed.
// Here it is told that such a file is not there, so it compiles the source again.

namespace GOTHIC_ENGINE {

	class CompiledFiles
	{
	public:
		CompiledFiles();

		// What the engine makes out of this source: \_WORK\DATA\MESHES\X.3DS -> \_WORK\DATA\MESHES\_COMPILED\X.MRM
		static std::vector<std::string> MadeFrom(const std::string& source);

		// The source has changed: what was compiled before is not valid any more
		void SourceChanged(const std::string& source);

		// "disk" is the place of the compiled file on the disk
		bool IsOutdated(const std::string& path, const std::string& disk) const;

		// Files which the engine writes itself are not news for the editor
		void Written(const std::string& disk);
		bool IsOwn(const std::string& disk);

	private:
		std::map<std::string, FILETIME> outdated; // path -> since when
		std::map<std::string, DWORD> written;     // path on the disk -> when
		mutable CRITICAL_SECTION lock;            // textures are loaded by another thread
	};

	extern CompiledFiles compiledFiles;
}
