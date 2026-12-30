namespace GOTHIC_ENGINE {

  // The editor takes files from _work first and only the missing ones from *.vdf. Otherwise a saved world is
  // opened from worlds.vdf in its old state. The exceptions:
  //   - fonts go to the archives first: they belong to the interface, _work may have old ones without the
  //     national letters
  //   - files of a mod which is on win too: _work has the scripts of the game itself, not the ones of the mod. Only
  //     worlds are taken from _work, this is where the editor saves them
  //   - the models and textures of the helpers go to the archives first: _work has the old ones of the Spacer
  //     with the same names, and the archive of the editor is newer than all others
  //   - a damaged file is replaced by its copy from the archives. Without a copy the file is treated as
  //     missing and the info window tells about it: the engine stops with an assertion on such files
  // The option -vdfs:physicalfirst of Gothic 1 and 2 has no such exceptions, and the Sequel has no option.

  static CRITICAL_SECTION damagedLock; // textures are loaded by another thread
  static std::vector<std::string> damagedKnown, damagedNew;

  // Compiled models and animations are a chain of chunks (WORD id, DWORD size, data), which must end exactly
  // at the end of the file. Returns the id of the first chunk, or 0 if the format is not checked
  static WORD GetChunkId(const char* ext)
  {
	  static const struct { const char* ext; WORD id; } list[] = {
		  { "MRM", 0xB100 }, { "MSH", 0xB000 }, { "MDM", 0xD000 }, { "MDH", 0xD100 },
		  { "MDL", 0xD100 }, { "MMB", 0xE000 }, { "MAN", 0xA000 } };

	  for (int i = 0; i < sizeof(list) / sizeof(list[0]); i++)
		  if (!_stricmp(ext, list[i].ext)) return list[i].id;
	  return 0;
  }

  // Compiled files have the ending of their kind: SPACER_ZCVOB-C.TEX
  static bool IsHelper(const char* name)
  {
	  static const char* const begins[] = { "INVISIBLE_", "SPACER_", "COLOR_" };

	  for (int i = 0; i < sizeof(begins) / sizeof(begins[0]); i++)
		  if (!_strnicmp(name, begins[i], strlen(begins[i]))) return true;

	  return !_stricmp(name, "WAYPOINT") || !_stricmp(name, "WAYPOINT.MRM");
  }

  static bool IsDamagedOnDisk(char* path, const char* ext)
  {
	  WORD id = GetChunkId(ext);
	  bool texture = !_stricmp(ext, "TEX");

	  if (!id && !texture) return false;

	  long handle = vdf_fopen(path, VDF_PHYSICAL);
	  if (handle < 0) return false; // not on the disk

	  long size = vdf_ffilesize(handle);
	  BYTE head[6];
	  bool good = size > (long)sizeof(head);

	  if (texture)
	  {
		  good = good && vdf_fread(handle, (HBuffer)head, 4) == 4 && !memcmp(head, "ZTEX", 4);
	  }
	  else for (long pos = 0; good && pos < size; )
	  {
		  long left = size - pos - (long)sizeof(head); // size of the data after this header

		  good = left >= 0 && vdf_fseek(handle, pos) >= 0 && vdf_fread(handle, (HBuffer)head, 6) == 6
			  && (pos > 0 || *(WORD*)head == id) && *(DWORD*)(head + 2) <= (DWORD)left;

		  if (good) pos += (long)sizeof(head) + *(long*)(head + 2);
	  }

	  vdf_fclose(handle);
	  return !good;
  }

  static void AddDamaged(const char* path)
  {
	  EnterCriticalSection(&damagedLock);
	  if (std::find(damagedKnown.begin(), damagedKnown.end(), path) == damagedKnown.end())
	  {
		  damagedKnown.push_back(path);
		  damagedNew.push_back(path);
	  }
	  LeaveCriticalSection(&damagedLock);
  }

  // Not printed at once: the file may be opened while the stack of the interface is in use
  static void PrintDamaged()
  {
	  std::vector<std::string> list;

	  EnterCriticalSection(&damagedLock);
	  list.swap(damagedNew);
	  LeaveCriticalSection(&damagedLock);

	  for (size_t i = 0; i < list.size(); i++)
		  PrintInfoWinMessage(zSTRING(GetLang("MSG_DAMAGED_FILE")) + ": " + list[i].c_str(), "#FF0000");
  }

  // zFILE_VDFS::Exists and Open get the mode from the virtual GetMode, it is replaced in the vtable
  static long __fastcall GetMode_DiskFirst(zFILE_VDFS* file)
  {
	  long mode = *(long*)((BYTE*)file + 0x90);

	  if (mode != (VDF_VIRTUAL | VDF_PHYSICAL)) return mode;

	  const char* name = file->filename.ToChar();
	  const char* ext = file->ext.ToChar();

	  if (name && (!_strnicmp(name, "FONT_", 5) || IsHelper(name))) return mode;
	  if (ext && *ext == '.') ext++;

	  if (ext && *ext)
	  {
		  zSTRING path = file->GetFullPath();

		  if (_stricmp(ext, "ZEN") && mods.Has(path.ToChar())) return mode;

		  if (IsDamagedOnDisk(path.ToChar(), ext))
		  {
			  if (!(vdf_fexists(path.ToChar(), VDF_VIRTUAL) & VDF_VIRTUAL)) AddDamaged(path.ToChar());
			  return VDF_VIRTUAL;
		  }
	  }

	  return mode | VDF_PHYSICALFIRST;
  }

  static void SetDiskFirst()
  {
	  InitializeCriticalSection(&damagedLock);

#if ENGINE == Engine_G1
	  DWORD* slot = (DWORD*)0x007D1734;
	  const DWORD original = 0x0043F230;
#elif ENGINE == Engine_G1A
	  DWORD* slot = (DWORD*)0x0081470C;
	  const DWORD original = 0x00444620;
#elif ENGINE == Engine_G2A
	  DWORD* slot = (DWORD*)0x0082F81C;
	  const DWORD original = 0x00443140;
#endif
	  DWORD protect;

	  if (*slot != original || !VirtualProtect(slot, sizeof(DWORD), PAGE_READWRITE, &protect))
	  {
		  MessageBox(0, "Worlds will be opened from worlds.vdf, not from _work.\nDo not save over a world which is in the archive.", "OrbisNeu", MB_ICONWARNING);
		  return;
	  }

	  *slot = (DWORD)&GetMode_DiskFirst;
	  VirtualProtect(slot, sizeof(DWORD), protect, &protect);
  }
}
