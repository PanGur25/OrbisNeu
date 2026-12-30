// Report about the visuals of the location: data and start

#include <iostream>
#include <iomanip>

namespace GOTHIC_ENGINE {

	// The own models of the editor, they are not for the catalog
	static bool IsEditorArchive(CString name)
	{
#if ENGINE == Engine_G1A
		return !_stricmp(name.ToChar(), "OrbisNeu.vdf"); // the launcher of the Sequel, see scripts/package.py
#else
		return !_stricmp(name.ToChar(), "OrbisNeu.mod");
#endif
	}
	// Add your code here . . .

	struct VisualReportTextureInfo
	{
		CString textureNameTGA;
		CString textureNameTEX;

		CString textureSizeInfoStr;
		bool isBigTexture;
		zCMaterial* material;

		VisualReportTextureInfo::VisualReportTextureInfo()
		{
			isBigTexture = false;
			material = NULL;
		}

		void FillInfo(zCMaterial* mat)
		{
			if (!mat) return;

			material = mat;

			textureNameTGA = A mat->texture->GetObjectName();

			// TGA -> TEX renaming
			zSTRING temp = textureNameTGA;
			temp = temp.Replace(".TGA", "");
			temp += "-C";
			temp += ".TEX";
			textureNameTEX = A temp;
			
			textureSizeInfoStr = A GetTextureSizeInfo(mat, isBigTexture);
		}
	};

	enum VisualReportFileType
	{
		VDF_FILE_TYPE_NOT_FOUND = 0,
		VDF_FILE_TYPE_WORK = 1,
		VDF_FILE_TYPE_VDF = 2,
		VDF_FILE_TYPE_BOTH = 3,
	};

	// generates HMTL report about used models in the current location
	struct VisualReportEntry
	{
		int amount;
		VisualReportFileType foundType;
		CString vdfName;
		CString visualName;
		std::vector<VisualReportTextureInfo> texturesList;
		std::vector<zCMaterial*> materialsList;
		zCVob* pVob;
		int polygons;
		bool isLocationMesh;

		VisualReportEntry::VisualReportEntry()
		{
			amount = 0;
			polygons = 0;
			foundType = VDF_FILE_TYPE_NOT_FOUND;
			pVob = false;
			isLocationMesh = false;
			vdfName = "-";
		}

		zSTRING GetFileTypeFound()
		{
			switch (foundType)
			{
			case VDF_FILE_TYPE_VDF:       return "VDF";
			case VDF_FILE_TYPE_WORK:      return "_WORK";
			case VDF_FILE_TYPE_BOTH:      return "_WORK/VDF";
			default:                      return "NOT FOUND";
			}
		}


		zSTRING GetProblemType()
		{
			switch (foundType)
			{
			case VDF_FILE_TYPE_VDF:       return "-";
			case VDF_FILE_TYPE_WORK:      return "FILE ONLY IN _WORK";
			default:                      return "FILE NOT FOUND";
			}
		}
		
		void PrintData()
		{
			if (isLocationMesh)
			{
				cmd << "[MESH]: " << " -> " << GetFileTypeFound() << " | " << endl;

			
				for (auto& it : texturesList)
				{
					cmd << "\t" << it.material->GetName() << " -> " << it.textureNameTEX << " " << it.textureSizeInfoStr;
				}

				cmd << endl;
			}
			else
			{
				cmd << "[" << visualName << "] -> " << GetFileTypeFound() << " | Amount: " << amount << " | Polygons: " << polygons << endl;

				for (auto& it : texturesList)
				{
					cmd << "\t" << it.material->GetName() << " -> " << it.textureNameTEX << " | " << it.textureSizeInfoStr << endl;;
				}

				cmd << endl;
			}
			
		}
	};

	struct VisualReportEntryItem
	{
		zSTRING name;
		int count;
		bool inContainer = false;
		zVEC3 coords;
		zSTRING contName;
	};

	void CreateHtmlReport(CString path);
	void GetLocationMeshTexturesList();
	void GatherLocationUniqVisualsList();
	void ExtractVisualInfo(zCVisual* visual, VisualReportEntry& reportInfo);


	//=========================================================================
	std::vector<VisualReportEntry> pListReport;

	void VisualCatalog::GenerateLocationReport(CString path)
	{

		pListReport.clear();
		pListReport.reserve(10000);

		// Gathers vobs unique visuals
		GatherLocationUniqVisualsList();

		// Gathers info from location mesh
		GetLocationMeshTexturesList();

		// Creates html report about everything
		CreateHtmlReport(path);
	}

	zSTRING GetRealFileName(zSTRING originVisualName)
	{
		zSTRING searchName = originVisualName;

		if (originVisualName.EndWith(".TGA"))
		{
			searchName = searchName.Replace(".TGA", "");
			searchName += "-C.TEX";
		}
		else if (originVisualName.EndWith(".ASC"))
		{
			searchName = searchName.Replace(".ASC", ".MDL");
		}
		else if (originVisualName.EndWith(".MDS"))
		{
			searchName = searchName.Replace(".MDS", ".MSB");
		}
		else if (originVisualName.EndWith(".MMS"))
		{
			searchName = searchName.Replace(".MMS", ".MMB");
		}
		else if (originVisualName.EndWith(".3DS"))
		{
			searchName = searchName.Replace(".3DS", ".MRM");
		}

		return searchName;
	}
}
