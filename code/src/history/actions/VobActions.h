// The changes of single vobs. The change of a group is next to the group: MultiSelect_Transform.cpp

namespace GOTHIC_ENGINE {

	class EditAction : public HistoryAction
	{
	public:
		EditAction(zCVob* newVob, const VobState& newBefore, const VobState& newAfter) : vob(newVob), before(newBefore), after(newAfter) {}

		bool Undo() override { return Set(before); }
		bool Redo() override { return Set(after); }
		const char* GetName() const override { return before.IsSameContent(after) ? "HISTORY_MOVE" : "HISTORY_EDIT"; }
		zCVob* GetVob() const override { return vob.Get(); }

	private:
		KeptVob vob;
		VobState before;
		VobState after;

		bool Set(const VobState& state)
		{
			if (!vob.IsInWorld()) return false;

			state.Restore(vob.Get());
			return true;
		}
	};

	class CreateAction : public HistoryAction
	{
	public:
		explicit CreateAction(zCVob* vob) : branch(vob) {}

		bool Undo() override { return branch.Remove(); }
		bool Redo() override { return branch.Return(); }
		const char* GetName() const override { return "HISTORY_CREATE"; }
		zCVob* GetVob() const override { return branch.GetRoot(); }

	private:
		VobBranch branch;
	};

	class RemoveAction : public HistoryAction
	{
	public:
		explicit RemoveAction(zCVob* vob) : branch(vob) { branch.Remember(); }

		bool Undo() override { return branch.Return(); }
		bool Redo() override { return branch.Remove(); }
		const char* GetName() const override { return "HISTORY_REMOVE"; }
		zCVob* GetVob() const override { return branch.GetRoot(); }

	private:
		VobBranch branch;
	};

	class ParentAction : public HistoryAction
	{
	public:
		ParentAction(zCVob* newVob, zCVob* oldParent) : vob(newVob), before(oldParent), after(newVob->GetParentVob()) {}

		bool Undo() override { return Set(before); }
		bool Redo() override { return Set(after); }
		const char* GetName() const override { return "HISTORY_PARENT"; }
		zCVob* GetVob() const override { return vob.Get(); }

	private:
		KeptVob vob;
		KeptVob before;
		KeptVob after;

		bool Set(const KeptVob& parent);
	};

	// A way between two waypoints
	class WayAction : public HistoryAction
	{
	public:
		WayAction(zCVob* newFirst, zCVob* newSecond, bool newMade) : first(newFirst), second(newSecond), made(newMade) {}

		bool Undo() override { return Set(!made); }
		bool Redo() override { return Set(made); }
		const char* GetName() const override { return "HISTORY_WAY"; }
		zCVob* GetVob() const override { return first.Get(); }

	private:
		KeptVob first;
		KeptVob second;
		bool made;

		bool Set(bool exists);
	};
}
