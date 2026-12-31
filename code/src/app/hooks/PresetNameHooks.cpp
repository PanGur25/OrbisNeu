// Engine hooks: names of the presets which vobs were made from
//
// The engine reads the field presetName of a vob and forgets it at once, but writes it when the world is saved. So one saving
// was enough to erase all the names. Here the name goes to its vob as soon as it has been read.

namespace GOTHIC_ENGINE {

	// One archiver is for text and binary worlds, the other one for the format BinSafe
#if ENGINE == Engine_G1
	#define GENERIC_READ_STRING		0x00516900
	#define BINSAFE_READ_STRING		0x00510690
#elif ENGINE == Engine_G1A
	#define GENERIC_READ_STRING		0x0052C270
	#define BINSAFE_READ_STRING		0x005258D0
#elif ENGINE == Engine_G2A
	#define GENERIC_READ_STRING		0x00527540
	#define BINSAFE_READ_STRING		0x00520AD0
#endif

	static zCVob* s_vobWaitingForPreset = NULL;

	// While it lives, the vob is the one being read
	class PresetNameReader
	{
	public:
		explicit PresetNameReader(zCVob* vob) : outer(s_vobWaitingForPreset) { s_vobWaitingForPreset = vob; }
		~PresetNameReader() { s_vobWaitingForPreset = outer; }

	private:
		zCVob* const outer;
	};

	static void KeepPresetName(const char* field, const zSTRING& name)
	{
		if (!s_vobWaitingForPreset || !field || strcmp(field, "presetName") != 0) return;

		zCVob* const vob = s_vobWaitingForPreset;
		s_vobWaitingForPreset = NULL; // light presets have a field with the same name

		// without a name the vob stays as the engine makes it
		if (!vob->vobPresetName && const_cast<zSTRING&>(name).Length() == 0) return;

		vob->SetVobPresetName(name);
	}

	// Both return the text through a hidden pointer, which goes before the name of the field
	typedef zSTRING* (__fastcall* ReadStringFunc)(zCArchiver*, zSTRING*, const char*);

	zSTRING* __fastcall Generic_ReadString_Union(zCArchiver* arc, zSTRING* result, const char* field);
	CInvoke <ReadStringFunc> Ivk_Generic_ReadString(GENERIC_READ_STRING, Generic_ReadString_Union, IVK_AUTO);

	zSTRING* __fastcall Generic_ReadString_Union(zCArchiver* arc, zSTRING* result, const char* field)
	{
		zSTRING* const text = Ivk_Generic_ReadString(arc, result, field);

		KeepPresetName(field, *result);
		return text;
	}

	zSTRING* __fastcall BinSafe_ReadString_Union(zCArchiver* arc, zSTRING* result, const char* field);
	CInvoke <ReadStringFunc> Ivk_BinSafe_ReadString(BINSAFE_READ_STRING, BinSafe_ReadString_Union, IVK_AUTO);

	zSTRING* __fastcall BinSafe_ReadString_Union(zCArchiver* arc, zSTRING* result, const char* field)
	{
		zSTRING* const text = Ivk_BinSafe_ReadString(arc, result, field);

		KeepPresetName(field, *result);
		return text;
	}

	#undef GENERIC_READ_STRING
	#undef BINSAFE_READ_STRING
}
