// A vob with everything under it, which leaves the world and comes back

namespace GOTHIC_ENGINE {

	class VobBranch
	{
	public:
		explicit VobBranch(zCVob* vob) : root(vob) {}

		zCVob* GetRoot() const { return root.Get(); }

		void Remember(); // before the vob leaves the world
		bool Remove();
		bool Return();

	private:
		struct Member
		{
			KeptVob vob;
			KeptVob parent;
			zMAT4 trafo; // coming into the world rounds the place a little
			zTBBox3D box;
		};

		KeptVob root;
		std::vector<Member> members; // parents go before their children
		std::vector<KeptVob> ways;   // a waypoint: what it was connected with
		int waterDepth;
		int underWater;

		void RememberBranch(zCTree<zCVob>* node);
		void RememberWays(zCVobWaypoint* vob);
		bool AddMembers() const;
		static void ShowInTree(zCTree<zCVob>* node);
		void ReturnWaypoint(zCVobWaypoint* vob) const;
	};
}
