// Counting the vertices of a file of 3D Studio before it is loaded

namespace GOTHIC_ENGINE {

	int MeshProgress::all = 0;
	int MeshProgress::done = 0;

	void MeshProgress::Begin(const zSTRING& fileName)
	{
		all = 0;
		done = 0;

		if (!worldFiles.isLoadingMeshNow && !worldFiles.isMergingMeshNow) return; // the mesh of a vob

		zFILE* file = zfactory->CreateZFile(fileName);

		if (file->Exists())
		{
			file->Open(false);
			all = CountVertices(file, file->Size());
			file->Close();
		}

		delete file;
	}

	// The file consists of chunks: a number (2 bytes), the length together with these 6 bytes, the content.
	// The content can be chunks again
	int MeshProgress::CountVertices(zFILE* file, long end)
	{
		enum { MAIN = 0x4D4D, EDITOR = 0x3D3D, OBJECT = 0x4000, TRIANGLES = 0x4100, VERTICES = 0x4110 };

		const long HEADER = 6;
		int count = 0;

		while (file->Pos() + HEADER <= end)
		{
			const long begin = file->Pos();
			unsigned short id = 0;
			unsigned long length = 0;

			file->Read(&id, sizeof(id));
			file->Read(&length, sizeof(length));

			if (length < (unsigned long)HEADER || length > (unsigned long)(end - begin)) break; // a damaged file

			const long chunkEnd = begin + (long)length;

			if (id == VERTICES)
			{
				unsigned short vertices = 0;
				file->Read(&vertices, sizeof(vertices));
				count += vertices;
			}
			else if (id == OBJECT)
			{
				char letter = 0;
				do file->Read(&letter, 1); while (letter && file->Pos() < chunkEnd); // the name
				count += CountVertices(file, chunkEnd);
			}
			else if (id == MAIN || id == EDITOR || id == TRIANGLES)
			{
				count += CountVertices(file, chunkEnd);
			}

			file->Seek(chunkEnd);
		}

		return count;
	}

	void MeshProgress::VertexAdded()
	{
		if (all > 0 && (++done & 63) == 0) Progress::Percent(95 * min(done, all) / all);
	}

	void MeshProgress::VerticesDone()
	{
		if (all > 0) Progress::Percent(95);
	}

	void MeshProgress::NormalsBegin()
	{
		if (all > 0) Progress::Percent(97);
	}

	void MeshProgress::End()
	{
		all = 0;
	}

#if ENGINE != Engine_G2A // for Gothic 2 see Load3DS_FastVertices.cpp
	HOOK Ivk_zCMesh_AddVertexSmart_Progress AS(&zCMesh::AddVertexSmart, &zCMesh::AddVertexSmart_Progress);
	zCVertex* zCMesh::AddVertexSmart_Progress(zVEC3& position)
	{
		MeshProgress::VertexAdded();
		return THISCALL(Ivk_zCMesh_AddVertexSmart_Progress)(position);
	}
#endif
}
