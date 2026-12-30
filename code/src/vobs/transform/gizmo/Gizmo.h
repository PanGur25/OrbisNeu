// Transform gizmo for the selected vob

namespace GOTHIC_ENGINE {

	struct Gizmo
	{
		void Update();
		void Render();
		void Toggle();
		bool IsCaptured();
		bool AreMoveKeysBlocked();
	};

	extern Gizmo gizmo;
}
