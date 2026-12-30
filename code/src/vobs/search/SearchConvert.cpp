// Search for vobs: conversion to another class

namespace GOTHIC_ENGINE {

	// Split an ASCII_PROPS dump into lines ('\r' is dropped)
	static void SplitArchiveLines(const std::string& buf, std::vector<std::string>& lines)
	{
		lines.clear();
		std::string line;

		for (size_t i = 0; i < buf.size(); i++)
		{
			if (buf[i] == '\n')
			{
				lines.push_back(line);
				line.clear();
			}
			else if (buf[i] != '\r')
			{
				line += buf[i];
			}
		}

		if (!line.empty())
		{
			lines.push_back(line);
		}
	}

	// Property line format: "<indent>name=type:value"
	// Returns false for structural lines (chunk headers, group markers, etc.)
	static bool ParseArchivePropLine(const std::string& line, std::string& name, size_t& valueStart)
	{
		if (line.empty() || line[0] == '[')
		{
			return false;
		}

		size_t eq = line.find('=');
		if (eq == std::string::npos)
		{
			return false;
		}

		size_t colon = line.find(':', eq);
		if (colon == std::string::npos)
		{
			return false;
		}

		std::string type = line.substr(eq + 1, colon - eq - 1);
		if (type == "groupBegin" || type == "groupEnd")
		{
			return false;
		}

		name = line.substr(0, eq);

		// drop leading indent
		size_t start = name.find_first_not_of(" \t");
		if (start == std::string::npos)
		{
			return false;
		}

		name = name.substr(start);
		valueStart = colon + 1;

		return true;
	}

	// Fill name -> value map from a dump; the first occurrence of a name wins
	static void BuildArchiveValueMap(const std::vector<std::string>& lines, std::map<std::string, std::string>& values)
	{
		values.clear();

		for (size_t i = 0; i < lines.size(); i++)
		{
			std::string name;
			size_t valueStart = 0;

			if (!ParseArchivePropLine(lines[i], name, valueStart))
			{
				continue;
			}

			if (values.find(name) == values.end())
			{
				values[name] = lines[i].substr(valueStart);
			}
		}
	}

	void VobSearch::DoConvert(CString prop)
	{
		currentConvertNewVob = NULL;

		bool debug = false; // debug output to console
		const bool dbg = debug && convertDbgCount < CONVERT_DBG_LIMIT;
		convertDbgCount++;

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: enter. cur_vob_convert=" << (int)cur_vob_convert
				<< " prop.len=" << prop.Length() << endl;

		// target class not selected -> nothing to convert to
		if (!cur_vob_convert)
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - cur_vob_convert == NULL (no target class)" << endl;
			return;
		}

		zCClassDef* targetClass = cur_vob_convert->GetClassDef();
		if (!targetClass || targetClass->IsAbstractClass())
		{
			if (dbg)
			{
				cmd << "[CONVERT] SearchDoConvert: EXIT - targetClass=" << (int)targetClass;
				if (targetClass) cmd << " abstract=" << (int)targetClass->IsAbstractClass();
				cmd << endl;
			}
			return;
		}

		// forbidden target class -> refuse conversion
		if (IsConvertForbiddenClass(targetClass))
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - target class forbidden: "
					<< targetClass->GetClassName_().ToChar() << endl;
			return;
		}

		// forbidden source vob class -> refuse conversion (safety net; the
		// Convert branch of SearchFillVobClass already skips such vobs)
		if (currentConvertVob && IsConvertForbiddenClass(currentConvertVob->_GetClassDef()))
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - source vob class forbidden" << endl;
			return;
		}

		zCVob* newVob = (zCVob*)zCObject::CreateNewInstance(targetClass->GetClassName_());
		if (!newVob)
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - CreateNewInstance(" << targetClass->GetClassName_().ToChar() << ") == NULL" << endl;
			return;
		}

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: target=" << targetClass->GetClassName_().ToChar()
				<< " newVob=" << (int)newVob << endl;

		// property dump of the new vob (target class structure)
		zCArchiver* archW = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
		archW->SetStringEOL(zSTRING("\n"));
		archW->WriteObject(newVob);
		zSTRING newBuf;
		archW->GetBufferString(newBuf);
		archW->Close();
		zRELEASE(archW);

		std::vector<std::string> newLines;
		SplitArchiveLines(newBuf.ToChar(), newLines);

		// values from the old vob dump (with overrides from the UI)
		std::vector<std::string> oldLines;
		SplitArchiveLines(prop.ToChar(), oldLines);

		std::map<std::string, std::string> oldValues;
		BuildArchiveValueMap(oldLines, oldValues);

		// transfer values by name into the target class structure
		std::string result;

		for (size_t i = 0; i < newLines.size(); i++)
		{
			std::string line = newLines[i];
			std::string name;
			size_t valueStart = 0;

			if (ParseArchivePropLine(line, name, valueStart))
			{
				auto it = oldValues.find(name);

				if (it != oldValues.end())
				{
					line = line.substr(0, valueStart) + it->second;
				}
			}

			result += line + "\n";
		}

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: transfer oldValues=" << (int)oldValues.size()
				<< " newLines=" << (int)newLines.size() << " result.len=" << (int)result.length() << endl;

		zCBuffer zbuf((void*)result.c_str(), (unsigned long)result.length());

		zCArchiver* arch = zarcFactory->CreateArchiverRead(&zbuf, 0);
		arch->SetStringEOL(zSTRING("\n"));
		arch->ReadObject(newVob);
		arch->Close();
		zRELEASE(arch);

		// Visual property transfer (zCDecal etc.): the old dump contains the
		// nested visual (zCVob::Archive -> WriteObject("visual", ...)), but the
		// new vob structure has no visual, so the visual is recreated by name
		// with default values. Merge by name from the old dump into the
		// already created visual.
		if (currentConvertVob && currentConvertVob->GetVisual() && newVob->GetVisual())
		{
			zCArchiver* archNewVis = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
			archNewVis->SetStringEOL(zSTRING("\n"));
			archNewVis->WriteObject(newVob->GetVisual());
			zSTRING newVisBuf;
			archNewVis->GetBufferString(newVisBuf);
			archNewVis->Close();
			zRELEASE(archNewVis);

			std::vector<std::string> newVisLines;
			SplitArchiveLines(newVisBuf.ToChar(), newVisLines);

			std::string visResult;

			for (size_t i = 0; i < newVisLines.size(); i++)
			{
				std::string line = newVisLines[i];
				std::string name;
				size_t valueStart = 0;

				if (ParseArchivePropLine(line, name, valueStart))
				{
					auto it = oldValues.find(name);

					if (it != oldValues.end())
					{
						line = line.substr(0, valueStart) + it->second;
					}
				}

				visResult += line + "\n";
			}

			zCBuffer zbufVis((void*)visResult.c_str(), (unsigned long)visResult.length());

			zCArchiver* archVis = zarcFactory->CreateArchiverRead(&zbufVis, 0);
			archVis->SetStringEOL(zSTRING("\n"));
			archVis->ReadObject(newVob->GetVisual());
			archVis->Close();
			zRELEASE(archVis);

			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: visual transfer done. visual="
					<< (int)newVob->GetVisual() << endl;
		}

		currentConvertNewVob = newVob; // creation ref; the world will take its own

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: DONE currentConvertNewVob=" << (int)currentConvertNewVob << endl;
	}

	bool VobSearch::HandleConvert(zCVob*& vob)
	{
		static auto convert = (compareVobs)GetProcAddress(theApp.module, "ConvertVobs");

		if (!vob) return false;

		bool debug = false; // debug output to console
		bool timing = false; // timing output to console (diagnosing slow conversion)
		const bool dbg = debug && convertDbgCount < CONVERT_DBG_LIMIT;

		DWORD t0 = GetTickCount();

		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: vob=" << (int)vob
				<< " class=" << vob->_GetClassDef()->GetClassName_().ToChar() << endl;

		zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
		arch->SetStringEOL(zSTRING("\n"));
		arch->WriteObject(vob);
		zSTRING archBuffer;
		arch->GetBufferString(archBuffer);

		Stack_PushString(archBuffer);

		arch->Close();
		zRELEASE(arch);

		DWORD tDump = GetTickCount();

		currentConvertVob = vob;
		currentConvertNewVob = NULL;

		// the UI applies the overrides and returns the result
		// via Extern_AddConvertVob -> SearchDoConvert
		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: ConvertVobs ptr=" << (int)convert << endl;
		convert();

		DWORD tUi = GetTickCount();

		bool result = false;

		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: after convert() currentConvertNewVob="
				<< (int)currentConvertNewVob << endl;

		if (currentConvertNewVob)
		{
			ExchangeConvertVobs(vob, currentConvertNewVob);
			zRELEASE(currentConvertNewVob);
			result = true;
		}

		DWORD tExchange = GetTickCount();

		currentConvertVob = NULL;

		if (timing)
			cmd << "[CONVERT] SearchHandleConvert: vob=" << (int)vob
				<< " dumpMs=" << (tDump - t0)
				<< " uiMs=" << (tUi - tDump)
				<< " exchangeMs=" << (tExchange - tUi)
				<< " totalMs=" << (tExchange - t0) << endl;

		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: result=" << (int)result << endl;

		return result;
	}

	// Replaces the vob with newVob in the world tree: same parent,
	// children, trafo and collisions move to the new vob
	void VobSearch::ExchangeConvertVobs(zCVob* vob, zCVob* newVob)
	{
		bool debug = false; // debug output to console
		bool timing = false; // timing output to console (diagnosing slow conversion)

		DWORD t0 = GetTickCount();

		if (debug)
			cmd << "[XFER] Exchange: old=" << (int)vob << " new=" << (int)newVob << endl;

		if (!vob || !newVob || !vob->globalVobTreeNode)
		{
			if (debug)
				cmd << "[XFER] Exchange: EXIT early (old=" << (int)vob
					<< " new=" << (int)newVob << " node=" << (vob ? (int)vob->globalVobTreeNode : 0) << endl;
			return;
		}

		zCWorld* wld = vob->GetHomeWorld();
		if (!wld)
		{
			if (debug)
				cmd << "[XFER] Exchange: EXIT no world. old=" << (int)vob << endl;
			return;
		}

		zCTree<zCVob>* parentNode = vob->globalVobTreeNode->GetParent();

		if (debug)
			cmd << "[XFER] Exchange: old=" << (int)vob << " parentNode=" << (int)parentNode
				<< " parentVob=" << (parentNode && parentNode->GetData() ? (int)parentNode->GetData() : 0)
				<< " children=" << (vob->globalVobTreeNode->GetFirstChild() ? "yes" : "no") << endl;

		worldChanges.Set(true);

		// insert the new vob in place of the old one
		if (parentNode)
		{
			wld->AddVobAsChild(newVob, parentNode);
		}
		else
		{
			wld->AddVob(newVob);
		}

		if (!newVob->globalVobTreeNode)
		{
			return; // not inserted; the old vob stays
		}

		DWORD tAdd = GetTickCount();

		// OnCreateVob (UI tree, restorator, events) was already called by the
		// zCBspTree::AddVob hook on AddVobAsChild/AddVob - do not call it again

		// move the children from the old vob to the new one (engine + UI sync)
		static auto updateParentRemoveNode = (updateParentVobRemoveNode)GetProcAddress(theApp.module, "UpdateParentRemoveNode");

		zCTree<zCVob>* iNode = vob->globalVobTreeNode->GetFirstChild();
		while (iNode)
		{
			zCTree<zCVob>* nextNode = iNode->GetNextChild();
			zCVob* childVob = iNode->GetData();

			if (childVob)
			{
				if (debug)
					cmd << "[XFER] Exchange: move child=" << (int)childVob
						<< " class=" << childVob->_GetClassDef()->GetClassName_().ToChar() << endl;

				wld->MoveVobSubtreeTo(childVob, newVob->globalVobTreeNode);
				history.OnParentChange(childVob, vob);

				if (updateParentRemoveNode)
				{
					updateParentRemoveNode((uint)childVob);
				}

				GetChildrenUpdateParent(childVob->globalVobTreeNode);
			}

			iNode = nextNode;
		}

		DWORD tChildren = GetTickCount();

		// delete the old vob (already without children)
		if (debug)
			cmd << "[XFER] Exchange: RemoveVob old=" << (int)vob << endl;

		vobRemover.RemoveVob(vob, false);

		if (timing)
			cmd << "[XFER] Exchange: old=" << (int)vob
				<< " addMs=" << (tAdd - t0)
				<< " childrenMs=" << (tChildren - tAdd)
				<< " removeMs=" << (GetTickCount() - tChildren)
				<< " totalMs=" << (GetTickCount() - t0) << endl;
	}
}
