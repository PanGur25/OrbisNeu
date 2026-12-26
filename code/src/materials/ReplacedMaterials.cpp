// Properties of materials which were not used, because a compiled world has its own

namespace GOTHIC_ENGINE {

	ReplacedMaterials materialsForCompiling;
	ReplacedMaterials materialsOfLibrary;

	void ReplacedMaterials::Remember(zCMaterial* material, const MaterialRecord& replaced)
	{
		Entry& entry = entries[material->GetObjectName().ToChar()];

		entry.replaced = replaced;
		entry.used = MaterialRecord(material);
	}

	MaterialRecord& ReplacedMaterials::Remembered(zCMaterial* material)
	{
		const std::string name = material->GetObjectName().ToChar();

		if (!entries.count(name)) Remember(material, MaterialRecord(material));

		return entries[name].replaced;
	}

	void ReplacedMaterials::WorldIsLoaded()
	{
		for (auto& item : entries)
		{
			zSTRING name = item.first.c_str();
			zCMaterial* material = zCMaterial::SearchName(name);

			if (material) item.second.used = MaterialRecord(material);
		}
	}

	void ReplacedMaterials::Forget(zCMaterial* material)
	{
		entries.erase(material->GetObjectName().ToChar());
	}

	void ReplacedMaterials::Swap()
	{
		for (auto& item : entries)
		{
			zSTRING name = item.first.c_str();
			zCMaterial* material = zCMaterial::SearchName(name);
			Entry& entry = item.second;

			if (!material || !(MaterialRecord(material) == entry.used)) continue;

			entry.replaced.WriteTo(material);
			std::swap(entry.replaced, entry.used);
			entry.used = MaterialRecord(material);
		}
	}

	void ReplacedMaterials::PutBack()
	{
		Swap();
		Clear();
	}
}
