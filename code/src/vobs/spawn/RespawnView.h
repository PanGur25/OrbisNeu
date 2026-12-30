// Which people and monsters the scripts place at the points of the world

namespace GOTHIC_ENGINE {

	class RespawnView
	{
	public:
		static const int MIN_RADIUS = 2000, MAX_RADIUS = 25000, USUAL_RADIUS = 7500;

		int radius = USUAL_RADIUS;

		void Clear();
		void ClearFunctions();
		void AddFunction(zSTRING function);
		void Collect(); // calls the functions of the scripts
		void Render();

		void AddMonster(const zSTRING& point, const CString& monster);

		// the functions can change the time of the world
		void RememberTime();
		void ReturnTime();

	private:
		bool active = false;
		int hour = 0, minute = 0;
		zCArray<zSTRING> functions;
		Common::Map<CString, RespawnEntry*> people; // by the name of the point

		void PrintAt(const zVEC3& place, const CString& text) const;
	};

	extern RespawnView respawnView;
}
