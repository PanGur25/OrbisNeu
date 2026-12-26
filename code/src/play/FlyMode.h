// Flying with the hero through walls, F1 in the game

namespace GOTHIC_ENGINE {

	class FlyMode
	{
	public:
		FlyMode() : active(false) {}

		bool IsActive() const { return active; }
		void Switch(bool on);
		void Loop();

	private:
		bool active;

		static void Fly(const zVEC3& direction);
	};

	FlyMode Fly;
}
