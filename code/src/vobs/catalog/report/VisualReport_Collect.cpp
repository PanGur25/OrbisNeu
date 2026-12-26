// Report about the visuals of the location: search for visuals and textures

namespace GOTHIC_ENGINE {

	void GatherLocationUniqVisualsList()
	{
		static const zSTRING INVISIBLE_FILEPREFIX = "INVISIBLE_";
		zCArray<zCVob*> result;


		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, result, 0);

		std::unordered_map<std::string, VisualReportEntry> visualMap;

		//Gathering vobs by its visuals
		int num = result.GetNumInList();

		for (int i = 0; i < num; i++)
		{
			auto pVob = result.GetSafe(i);

			if (pVob && pVob->visual && !pVob->visual->GetObjectName().HasWord(INVISIBLE_FILEPREFIX))
			{
				if (pVob->IsPFX() || dynamic_cast<zCVobLevelCompo*>(pVob)) continue;

				if (IsSpacerVob(pVob))
				{
					continue;
				}

				std::string visualName = pVob->visual->GetVisualName().ToChar();
				CString checkNameEmpty = pVob->visual->GetVisualName();

				if (checkNameEmpty.Length() == 0 || checkNameEmpty == ' ' || checkNameEmpty.Shrink().Length() == 0)
				{
					continue;
				}

				


				auto it = visualMap.find(visualName);

				if (it != visualMap.end())
				{
					it->second.amount++;
					continue;
				}


				


				VisualReportEntry entry;


				entry.amount = 1;
				entry.pVob = pVob;
				entry.visualName = A pVob->visual->GetVisualName();

				zSTRING checkName = GetRealFileName(pVob->visual->GetVisualName());

				char* checkNameReal = checkName.ToChar();

				bool hasVirtual = (vdf_fexists(const_cast<char*>(checkNameReal), VDF_VIRTUAL) & VDF_VIRTUAL) == VDF_VIRTUAL;
				bool hasPhysical = (vdf_fexists(const_cast<char*>(checkNameReal), VDF_PHYSICAL) & VDF_PHYSICAL) == VDF_PHYSICAL;

				
				entry.foundType = VDF_FILE_TYPE_NOT_FOUND;

				if (hasVirtual)
				{
					entry.foundType = VDF_FILE_TYPE_VDF;

					char* volumeNamePtr = NULL;

					long length = vdf_getvolumename(checkNameReal, volumeNamePtr);

					if (volumeNamePtr && length > 0)
					{
						entry.vdfName = A volumeNamePtr;
						delete[] volumeNamePtr;
					}

					if (IsEditorArchive(entry.vdfName))
					{
						continue;
					}
				}

				if (hasPhysical)
					entry.foundType = (entry.foundType == VDF_FILE_TYPE_VDF) ? VDF_FILE_TYPE_BOTH : VDF_FILE_TYPE_WORK;


				if (pVob)
				{
					ExtractVisualInfo(pVob->GetVisual(), entry);
				}

				visualMap[visualName] = entry;
			}
		}


		for (auto& pair : visualMap)
		{
			pListReport.push_back(pair.second);
		}
	}

	void GetLocationMeshTexturesList()
	{
		zCPolygon**& trisList = ogame->GetWorld()->bspTree.treePolyList;
		int numPolys = ogame->GetWorld()->bspTree.numPolys;

		std::unordered_set<zCMaterial*> checkedMaterials;
		std::unordered_set<std::string> uniqueTextures;

		for (int i = 0; i < numPolys; i++)
		{
			zCPolygon* poly = trisList[i];
			if (poly->flags.ghostOccluder != 0) continue;

			zCMaterial* mat = poly->material;

			// Пропускаем если нет материала или текстуры
			if (!mat || !mat->texture) continue;

			// Проверяем не обрабатывали ли уже этот материал
			if (checkedMaterials.find(mat) != checkedMaterials.end())
				continue;

			checkedMaterials.insert(mat);

			// Получаем имя текстуры и формируем имя для проверки
			std::string texName = A mat->texture->GetObjectName();

			// Проверяем есть ли текстура вообще в uniqueTextures
			if (uniqueTextures.find(texName) != uniqueTextures.end())
				continue;

			uniqueTextures.insert(texName);

			// Формируем имя для проверки физического файла
			zSTRING checkName = GetRealFileName(mat->texture->GetObjectName()).ToChar();
			char* checkNameReal = checkName.ToChar();

			//cmd << "MeshCheckName: '" << checkName << "'" << endl;


			CString checkNameEmpty = checkName;

			if (checkNameEmpty.Length() == 0 || checkNameEmpty == ' ' || checkNameEmpty.Shrink().Length() == 0)
			{
				continue;
			}

			// Проверяем наличие текстуры
			bool hasVirtual = (vdf_fexists(const_cast<char*>(checkNameReal), VDF_VIRTUAL) & VDF_VIRTUAL) == VDF_VIRTUAL;
			bool hasPhysical = (vdf_fexists(const_cast<char*>(checkNameReal), VDF_PHYSICAL) & VDF_PHYSICAL) == VDF_PHYSICAL;

			VisualReportEntry entry;
			
			entry.isLocationMesh = true;
			entry.foundType = VDF_FILE_TYPE_NOT_FOUND;

			if (hasVirtual)
			{
				entry.foundType = VDF_FILE_TYPE_VDF;


				char* volumeNamePtr = NULL;

				long length = vdf_getvolumename(checkNameReal, volumeNamePtr);

				if (volumeNamePtr && length > 0)
				{
					entry.vdfName = A volumeNamePtr;
					delete[] volumeNamePtr;
				}

				if (IsEditorArchive(entry.vdfName))
				{
					continue;
				}
			
			}
				
			if (hasPhysical)
				entry.foundType = (entry.foundType == VDF_FILE_TYPE_VDF) ? VDF_FILE_TYPE_BOTH : VDF_FILE_TYPE_WORK;


			VisualReportTextureInfo texInfo;
			texInfo.FillInfo(mat);
			entry.texturesList.push_back(texInfo);
			entry.materialsList.push_back(mat);


				
			pListReport.push_back(entry);
		}


		/*
		for (auto& it : pListReport)
		{
			it.PrintData();
			
		}
		*/
	}

	void ExtractVisualInfo(zCVisual* visual, VisualReportEntry& reportInfo)
	{
		if (!visual)
		{
			return;
		}


		// TGA Decal
		if (auto pDecal = visual->CastTo<zCDecal>())
		{
			auto mat = pDecal->decalMaterial;

			if (mat && mat->texture)
			{
				VisualReportTextureInfo info;
				info.FillInfo(mat);

				reportInfo.texturesList.push_back(info);
				reportInfo.materialsList.push_back(mat);
				reportInfo.polygons = 2;
			}
		}

		// 3DS
		if (auto pProgMesh = visual->CastTo<zCProgMeshProto>())
		{
			//cmd << "mesh! " << curVob->GetVobName() << " visual: " << visual->GetVisualName() << endl;

			reportInfo.polygons += pProgMesh->GetNumTri();

			for (int i = 0; i < pProgMesh->numSubMeshes; i++)
			{

				auto mat = pProgMesh->subMeshList[i].material;

				if (mat && mat->texture)
				{
					//cmd << mat->texture->GetObjectName() << endl;
					VisualReportTextureInfo info;
					info.FillInfo(mat);

					reportInfo.texturesList.push_back(info);
					reportInfo.materialsList.push_back(mat);
				}
			}

			//cmd << "===========" << endl;
		}

		// MMS
		if (auto pMorph = visual->CastTo<zCMorphMesh>())
		{

			if (pMorph->morphMesh)
			{
				for (int i = 0; i < pMorph->morphMesh->numSubMeshes; i++)
				{


					auto mat = pMorph->morphMesh->subMeshList[i].material;

					if (mat && mat->texture)
					{
						VisualReportTextureInfo info;
						info.FillInfo(mat);

						reportInfo.texturesList.push_back(info);
						reportInfo.materialsList.push_back(mat);
					}
				}
			}

		}

		// ASC/MDS
		if (auto pModel = visual->CastTo<zCModel>())
		{
			for (int i = 0; i < pModel->meshSoftSkinList.GetNum(); i++)
			{
				for (int n = 0; n < pModel->meshSoftSkinList[i]->numSubMeshes; n++)
				{
					if (!pModel->meshSoftSkinList[i]) 
					{
						continue;
					}

					auto mat = pModel->meshSoftSkinList[i]->subMeshList[n].material;

					if (mat && mat->texture)
					{
						VisualReportTextureInfo info;
						info.FillInfo(mat);

						reportInfo.texturesList.push_back(info);
						reportInfo.materialsList.push_back(mat);
					}
					//cmd << pModel->meshSoftSkinList[i]->subMeshList[n].material->GetObjectName() << endl;
				}
			}

			// search in all the nodes
			for (int i = 0; i < pModel->nodeList.GetNum(); i++)
			{
				if (!pModel->nodeList[i])
				{
					continue;
				}

				// если нет визуала узла
				if (!pModel->nodeList[i]->nodeVisual)
					continue;

				ExtractVisualInfo(pModel->nodeList[i]->nodeVisual, reportInfo);
			}
		}
	}
}
