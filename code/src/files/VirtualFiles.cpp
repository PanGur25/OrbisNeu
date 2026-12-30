// Search of files on the disk and in the *.vdf archives

namespace GOTHIC_ENGINE {

	void CreateFileList()
	{
		char** fileList = nullptr;

		uint numInList = Vdfs32::vdf_filelist_virtual(fileList);


		for (uint i = 0; i < numInList; i++)
		{
			if (fileList[i])
			{
				objectLists.modelsStrVDF.InsertEnd(zSTRING(fileList[i]));
			}
			
		}

		const std::vector<std::string> modFiles = mods.GetFiles();

		for (size_t i = 0; i < modFiles.size(); i++) objectLists.modelsStrVDF.InsertEnd(zSTRING(modFiles[i].c_str()));

		//cmd << "FileList: " << numInList << endl;

		if (fileList)
		{
			for (uint i = 0; i < numInList; i++)
			{
				delete[] fileList[i];
			}

			delete[] fileList;
		}


		char** fileListWork = nullptr;

		numInList = Vdfs32::vdf_filelist_physical(fileListWork);

		//cmd << "fileListWork: " << numInList << endl;

		for (uint i = 0; i < numInList; i++)
		{
			if (fileListWork[i])
			{
				objectLists.modelsStrWORK.InsertEnd(zSTRING(fileListWork[i]));
			}
		}

		if (fileListWork)
		{
			for (uint i = 0; i < numInList; i++)
			{
				delete[] fileListWork[i];
			}
			delete[] fileListWork;
		}

	}

	zSTRING GetFileExtension(zSTRING name)
	{
		std::string filename(name);
		std::string::size_type idx;

		idx = filename.rfind('.');

		if (idx != std::string::npos)
		{
			std::string extension = filename.substr(idx + 1);

			return zSTRING(extension.c_str()).Upper();
		}
		else
		{
			return "";
		}
	}

	bool IsVirtualFile(CString path)
	{
		path = path.Replace("/", "\\");

		Array<string> pathes = (A path).Split("\\");

		int workPos = path.Search("\\_WORK\\", 0, true);


		path = "_WORK\\" + path.Copy(workPos, path.Length() - workPos);

		//cmd << "path =  " << path << endl;

		CString fileName = pathes[pathes.GetNum() - 1];

		//cmd << "Checking for " << fileName << endl;


		char matches[2048];
		vdf_searchfile(fileName.ToChar(), matches);
		Array<string> names = (A matches).Split("|");

		for (uint i = 0; i < names.GetNum(); i++) {

			if (names[i].Length() == 0)
			{
				continue;
			}
			//cmd << names[i] << endl;

			bool_t isVirtual = vdf_fexists(names[i].ToChar(), VDF_VIRTUAL);
			bool_t isPhysical = vdf_fexists(names[i].ToChar(), VDF_PHYSICAL);

			
			//cmd << isVirtual << endl;
			//cmd << isPhysical << endl;
			

			if (isVirtual && !isPhysical && names[i] == path) // a file on the disk goes first, see DiskFirst.cpp
			{
				//cmd << "WARNING VIRTUAL!" << endl;
				return true;
			}
			
			
			
		}

		return false;
	}

	int Union_FileExists(CString searchName)
	{
		CString checkName = searchName;

		if (checkName.Length() == 0 || checkName == " " || checkName.Shrink().Length() == 0)
		{
			return 0;
		}

		bool foundVirtual = false;

		auto result = vdf_fexists(searchName.ToChar(), VDF_DEFAULT);

		if ((result & VDF_VIRTUAL) == VDF_VIRTUAL)
		{
			foundVirtual = true;
			return 2;
		}


		result = vdf_fexists(searchName.ToChar(), VDF_PHYSICAL);

		if ((result & VDF_PHYSICAL) == VDF_PHYSICAL)
		{
			return 1;
		}

		if (result == 0 && !foundVirtual)
		{
			return 0;

		}

		return 0;
	
	}

	bool FileExists(const std::string& filename) {
		std::ifstream file(filename.c_str());
		return file.good();
	}
}
