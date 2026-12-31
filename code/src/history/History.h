// Undo and redo of what is done with the vobs. Creating, removing and moving in the tree are recorded where they happen. All
// the changes of a single vob, no matter which tool makes them, are found by comparing: EditWatch.

namespace GOTHIC_ENGINE {

	// Looks at one vob and notices that it has become another one
	class EditWatch
	{
	public:
		EditWatch() : vob(NULL), changed(false), changeFrame(0), quietSince(0) {}

		zCVob* GetVob() const { return vob; }
		void Start(zCVob* newVob);
		void Stop();
		void Loop(int frame);         // finds the changes of the place
		void MarkChanged(int frame);  // something may have been changed
		bool IsChanged() const { return changed; }
		bool IsFinished() const;      // the change is over: neither the mouse nor the keys go on with it

		// The change since the start or the last call, or NULL
		HistoryAction* Take();
		int GetChangeFrame() const { return changeFrame; }

	private:
		zCVob* vob;
		VobState before;
		zMAT4 lastTrafo;
		zTBBox3D lastBox;
		bool changed;
		int changeFrame;
		DWORD quietSince;
	};

	class History
	{
	public:
		History() : groupVersion(0), groupFrame(-1), frame(0), working(false) {}

		void Loop();
		void ReadKeys();
		void Clear(); // the world goes away

		bool Undo() { return Go(undone, done, false); }
		bool Redo() { return Go(done, undone, true); }
		bool CanUndo() const { return !done.empty(); }

		// What is recorded in one frame is one step, for example a group which is removed
		void Push(HistoryAction* action);

		void OnCreate(zCVob* vob);
		void OnRemove(zCVob* vob); // before it
		void OnParentChange(zCVob* vob, zCVob* oldParent);
		void OnWorldChange();
		void BeforeEdit(zCVob* vob); // for a vob which is not the selected one

		// The next change of these vobs belongs to their creation
		void JoinNextEdit(const std::vector<zCVob*>& vobs);

		// What is recorded in this frame belongs to a group: undo and redo select it again
		void MarkAsGroup() { groupFrame = frame; }

		bool IsRecording() const;
		bool IsWorking() const { return working; } // a step is being taken back or made again

	private:
		struct Step
		{
			int frame;
			bool ofGroup;
			std::vector<HistoryAction*> actions;
		};

		std::vector<Step> done;
		std::vector<Step> undone;
		EditWatch watch;            // of the selected vob
		std::list<EditWatch> others; // of the rest of the group
		int groupVersion;
		int groupFrame;
		std::vector<KeptVob> joined;
		int frame;
		bool working;

		void Add(HistoryAction* action, int actionFrame);
		void TakeEdit();
		bool TakeEdit(EditWatch& one, int editFrame);
		void WatchGroup();
		void StopWatching();
		void ShowGroup(const Step& step) const;
		bool Go(std::vector<Step>& to, std::vector<Step>& from, bool forward);
		void ShowResult(const Step& step, bool forward);
		static void Free(Step& step);
		static void Free(std::vector<Step>& steps);
	};

	extern History history;
}
