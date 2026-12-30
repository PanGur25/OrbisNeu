// One change of the world which can be taken back and made again

namespace GOTHIC_ENGINE {

	// Keeps a vob alive while the history knows it: a removed vob comes back as the same object, so everything which was
	// recorded about it before stays right
	class KeptVob
	{
	public:
		explicit KeptVob(zCVob* newVob = NULL) : vob(newVob) { if (vob) vob->AddRef(); }
		KeptVob(const KeptVob& other) : vob(other.vob) { if (vob) vob->AddRef(); }
		~KeptVob() { if (vob) vob->Release(); }

		KeptVob& operator=(const KeptVob& other)
		{
			if (other.vob) other.vob->AddRef();
			if (vob) vob->Release();
			vob = other.vob;
			return *this;
		}

		zCVob* Get() const { return vob; }
		bool IsInWorld() const { return vob && vob->globalVobTreeNode && vob->GetHomeWorld() == ogame->GetWorld(); }

	private:
		zCVob* vob;
	};

	// The engine or the editor makes these itself: effects of items, helpers, previews
	bool IsTemporaryVob(zCVob* vob);

	// The engine rounds the numbers a little when it sets them
	inline void SetExactTrafo(zCVob* vob, const zMAT4& trafo)
	{
		vob->SetTrafoObjToWorld(zMAT4(trafo));
		vob->trafoObjToWorld = trafo;
	}

	class HistoryAction
	{
	public:
		virtual ~HistoryAction() {}

		// False: the world has changed in a way the history does not know
		virtual bool Undo() = 0;
		virtual bool Redo() = 0;

		virtual const char* GetName() const = 0; // a key of the texts
		virtual zCVob* GetVob() const = 0;       // it gets selected afterwards, if it is in the world
	};
}
