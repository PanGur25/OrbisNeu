// Two prepared sets of keys: the old control of SpacerNET and the one as in Blender. A set is only written over the keys of the
// user, who can change each of them afterwards; nobody remembers which set it was. Only the keys which differ are here, all the
// others, undo and redo among them, stay as they are.

namespace GOTHIC_ENGINE {

	enum KeySet
	{
		KEYS_OLD,
		KEYS_ALTERNATIVE
	};

	struct KeySetEntry
	{
		const char* key;
		const char* value[2]; // KeySet
	};

	class KeySets
	{
	public:
		static const KeySetEntry* GetEntries(int& count);

		// The default of this key, it is the one of the old control; NULL if the key is not in the sets
		static const char* GetDefault(const CString& key);

		static void WriteToIni(KeySet set);
	};
}
