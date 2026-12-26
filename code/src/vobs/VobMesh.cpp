// The mesh of a vob, its export to a file

namespace GOTHIC_ENGINE {

	void GetChildrenVobMesh(zCTree<zCVob>* node, zCVob* pickedVob, zCMesh* pMesh)
	{
		zCVob* vobChild = node->GetData();

		if (vobChild)
		{
			if (vobChild->visual)
			{
				
#if ENGINE < Engine_G2
				zCProgMeshProto* pProgMeshChild = vobChild->visual->CastTo<zCProgMeshProto>();
				if (pProgMeshChild)
				{
					zCMesh* pMeshChild = pProgMeshChild->GetMesh_G1(0);

					if (pMeshChild)
					{
						cmd << "Merge: " << vobChild->GetObjectName() << endl;

						pMesh->MergeMesh(pMeshChild, vobChild->trafoObjToWorld);
					}

				}
				
#else
				// ďűňŕĺěń˙ ďđĺîáđŕçîâŕňü âčçóŕë â "ďđîă ěĺř ďđîňî"
				zCProgMeshProto* pProgMeshChild = vobChild->visual->CastTo<zCProgMeshProto>();
				if (pProgMeshChild)
				{
					zCMesh* pMeshChild = pProgMeshChild->GetMesh(0);

					if (pMeshChild)
					{
						cmd << "Merge: " << vobChild->GetObjectName() << endl;

						pMesh->MergeMesh(pMeshChild, vobChild->trafoObjToWorld);
					}

				}
#endif
			}

		}

		node = node->GetFirstChild();

		while (node != NULL)
		{
			GetChildrenVobMesh(node, pickedVob, pMesh);
			node = node->GetNextChild();
		}
	}

	void SaveProgMeshToFile(zCVob* pVob, bool includeChildren, CString name)
	{

		cmd << "SaveProgMeshToFile: " << pVob->GetVobName() 
			<< " includeChildren: " << (int)includeChildren 
			<< " name: " << name
			<< endl;

		if (!pVob || !pVob->visual || pVob->CastTo<zCVobLevelCompo>())
		{
			print.PrintRed(GetLang("ACTION_FORBIDDEN"));
			return;
		}



		// FIXME_G1 SUPPORT GetMesh
		//print.PrintRed("NO G1 SUPPORT!");
		//return;


		zCProgMeshProto* pProgMesh = pVob->visual->CastTo<zCProgMeshProto>();

		if (!pProgMesh)
		{
			print.PrintRed(GetLang("VOB_VISUAL_SAVE_FAIL"));
			return;
		}
			

#if ENGINE <= Engine_G1A
		zCMesh* pMesh = pProgMesh->GetMesh_G1(0);
#else
		zCMesh* pMesh = pProgMesh->GetMesh(0);
#endif // DEBUG


		if (!pMesh || name.Length() == 0)
		{
			print.PrintRed(GetLang("VOB_VISUAL_SAVE_FAIL"));
			return;
		}
		

		pMesh->TransformAllVerts(pVob->trafoObjToWorld, FALSE);

		if (includeChildren)
		{
			if (pVob->globalVobTreeNode)
			{
				GetChildrenVobMesh(pVob->globalVobTreeNode, pVob, pMesh);
			}
		}

		zoptions->ChangeDir(DIR_MESHES);

		cmd << "try to save" << endl;


		zSTRING fileName = name;

		fileName.Replace(".3DS", ".MSH");

		if (!fileName.Contains(".MSH"))
		{
			fileName = fileName + ".MSH";
		}


		pMesh->SaveMSH(fileName);

		print.PrintGreen(GetLang("VOB_VISUAL_SAVE_SUCCESS"));

		cmd << "Try to remove..." << endl;

		pMesh->DeleteAll();
		zRELEASE(pMesh);


	}

#if ENGINE <= Engine_G1A
	zCMesh* zCProgMeshProto::GetMesh_G1(const int a_iLODIndex)
	{
		zCMesh* mesh = zNEW(zCMesh);
		int numPoly = 0;

		for (int n = 0; n < numSubMeshes; n++) numPoly += subMeshList[n].triList.GetNum();

		//zCMesh::S_InitVertexMergeCache(mesh);

		mesh->AllocPolys(numPoly);
		mesh->AllocVerts(numPoly * 3);

		for (int i = 0; i < numSubMeshes; i++)
		{
			for (int p = 0; p < subMeshList[i].triList.GetNum(); p++)
			{
				zPOINT3 a, b, c;
				zVEC2	f, g, h;
				a = posList[subMeshList[i].wedgeList[subMeshList[i].triList[p].wedge[0]].position];
				b = posList[subMeshList[i].wedgeList[subMeshList[i].triList[p].wedge[1]].position];
				c = posList[subMeshList[i].wedgeList[subMeshList[i].triList[p].wedge[2]].position];
				f = subMeshList[i].wedgeList[subMeshList[i].triList[p].wedge[0]].texUV;
				g = subMeshList[i].wedgeList[subMeshList[i].triList[p].wedge[1]].texUV;
				h = subMeshList[i].wedgeList[subMeshList[i].triList[p].wedge[2]].texUV;
				zCPolygon* newPoly = mesh->AddPoly();
				newPoly->AddVertex(mesh->AddVertexSmart(a));
				newPoly->AddVertex(mesh->AddVertexSmart(b));
				newPoly->AddVertex(mesh->AddVertexSmart(c));
				zERR_ASSERT(newPoly);
				newPoly->SetMapping(0, f);
				newPoly->SetMapping(1, g);
				newPoly->SetMapping(2, h);
				newPoly->polyPlane = subMeshList[i].triPlaneList[subMeshList[i].triPlaneIndexList[p]];
				newPoly->SetMaterial(subMeshList[i].material);

			};
		}

		mesh->meshName = this->GetObjectName();
		//zCMesh::S_DeleteVertexMergeCache();

		return mesh;
	}
#endif
}
