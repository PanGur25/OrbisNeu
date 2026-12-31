// What the keys do with the whole group: removing, copies, another parent, the ground

namespace GOTHIC_ENGINE {

	class GroupEdit
	{
	public:
		void Remove();    // asks first
		bool Duplicate(); // the copies lie in the same places and become the group

		void Copy(bool cut);
		bool HasCopied() const; // and nothing else has been copied since
		void Paste();
		void Forget() { copied.clear(); }

		void PutOnFloor(bool ignoreBox);
		void AlignToGround();
		void PutNearCamera();

	private:
		std::vector<KeptVob> copied;
		bool isCut;

		static std::vector<zCVob*> CopyInPlace(const std::vector<zCVob*>& vobs, zCVob* parent, bool sameParent);
		static void CopyWays(const std::vector<zCVob*>& vobs, const std::vector<zCVob*>& copies);
		static void MoveToCamera(bool keepHeight);
		std::vector<zCVob*> GetCopied() const;
		void PasteCopies(zCVob* parent);
		void PasteCut(zCVob* parent);
	};

	extern GroupEdit groupEdit;
}
