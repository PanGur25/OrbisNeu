// How far the loading of a mesh is (a file of 3D Studio). The vertices take the most time: the engine compares every
// new one with those it has already

namespace GOTHIC_ENGINE {

	class MeshProgress
	{
	public:
		// From the file it is known how many vertices will come
		static void Begin(const zSTRING& fileName);
		static void VertexAdded();
		static void VerticesDone(); // the box, the normals and the light of the vertices are left
		static void NormalsBegin();
		static void End();

	private:
		static int all;
		static int done;

		static int CountVertices(zFILE* file, long end);
	};
}
