// See SceneFiles.h

namespace GOTHIC_ENGINE {

	std::string SceneFiles::BaseName(const std::string& path)
	{
		const std::string file = path.substr(path.find_last_of('\\') + 1);
		return file.substr(0, file.find_last_of('.'));
	}

	void SceneFiles::Add(const std::string& path)
	{
		const std::string file = ToCapitals(path);
		const size_t dot = file.find_last_of('.');

		if (dot == std::string::npos) return;

		const std::string ending = file.substr(dot + 1);
		std::string name = BaseName(file);

		if (ending == "TGA" || ending == "TEX")
		{
			if (ending == "TEX" && name.length() > 2 && name[name.length() - 2] == '-') name.erase(name.length() - 2); // STONE-C.TEX

			textures.insert(name + ".TGA");
		}
		else if (ending == "3DS" || ending == "MRM") models.insert(name);
		else if (ending == "WAV") sounds = true;
		else if (ending == "ASC" || ending == "MDS" || ending == "MSB" || ending == "MDL" || ending == "MDM" || ending == "MDH" || ending == "MMS" || ending == "MMB" || ending == "MAN")
		{
			models.insert(ending == "MAN" ? name.substr(0, name.find('-')) : name); // HUMANS-T_JUMP.MAN
			animations = true;
		}
	}

	std::string SceneFiles::ModelOf(zCVob* vob) const
	{
		if (vob->GetVobType() == zVOB_TYPE_LEVEL_COMPONENT) return ""; // the mesh of the world is compiled out of it

		std::string visual = missingVisuals.Get(vob);

		if (visual.empty() && vob->GetVisual())
		{
			if (vob->GetVisual()->CastTo<zCDecal>() || vob->GetVisual()->CastTo<zCParticleFX>()) return "";

			visual = ToCapitals(vob->GetVisual()->GetVisualName().ToChar());
		}

		return models.count(BaseName(visual)) ? visual : "";
	}

	bool SceneFiles::AreUsed() const
	{
		if (!theApp.IsAWorldLoaded()) return false;

		for (auto it = textures.begin(); it != textures.end(); ++it)
		{
			zSTRING name = it->c_str();
			if (zCTexture::SearchName(name)) return true;
		}

		if (models.empty()) return false;

		zCArray<zCVob*> vobs;
		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, vobs, NULL);

		for (int i = 0; i < vobs.GetNum(); i++)
			if (!ModelOf(vobs[i]).empty()) return true;

		return false;
	}

	void SceneFiles::ForgetName(zSTRING& name, const std::set<std::string>& names)
	{
		if (!name.IsEmpty() && names.count(BaseName(ToCapitals(name.ToChar())))) name = "";
	}

	// The engine finds what it has already read by the name. Without a name the old thing stays with its owner until that
	// one gets another, and everybody else gets a new one from the file
	void SceneFiles::ForgetModels() const
	{
		zCArray<zCObject*>& meshes = zCProgMeshProto::classDef->objectList;

		for (int i = 0; i < meshes.GetNum(); i++)
			if (meshes[i] && models.count(BaseName(ToCapitals(meshes[i]->GetObjectName().ToChar())))) meshes[i]->SetObjectName("");

		for (zCModelPrototype* model = zCModelPrototype::s_modelRoot; model; model = model->next) ForgetName(model->modelProtoFileName, models);
		for (zCMorphMeshProto* morph = zCMorphMeshProto::morphRoot; morph; morph = morph->next) ForgetName(morph->morphProtoName, models);

		if (animations) ForgetNames(zCModelMeshLib::classDef);
	}

	// A texture is an object with a name, its picture is read when somebody needs it. The same for a missing file
	void SceneFiles::ForgetTextures() const
	{
		for (auto it = textures.begin(); it != textures.end(); ++it)
		{
			zSTRING name = it->c_str();
			if (zCTexture* texture = zCTexture::SearchName(name)) texture->CacheOut();
		}
	}

	int SceneFiles::Refresh() const
	{
		ForgetTextures();

		if (sounds && zsound)
		{
			zsound->StopAllSounds();
			ForgetNames(zCSoundFX::classDef);
		}

		if (models.empty()) return 0;

		zCArray<zCVob*> vobs;
		std::vector<std::pair<zCVob*, std::string>> owners;

		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, vobs, NULL);

		for (int i = 0; i < vobs.GetNum(); i++)
		{
			const std::string visual = ModelOf(vobs[i]);
			if (!visual.empty()) owners.push_back(std::make_pair(vobs[i], visual));
		}

		ForgetModels();
		int count = 0;

		for (size_t i = 0; i < owners.size(); i++)
		{
			zCVob* const vob = owners[i].first;
			zCVisual* const visual = zCVisual::LoadVisual(owners[i].second.c_str());

			if (!visual) continue; // the file is gone: the old look is better than none

			const bool wasMissing = !vob->GetVisual();
			const auto shown = vob->showVisual;

			vob->SetVisual(visual);
			visual->Release();
			if (!wasMissing) vob->showVisual = shown;

			missingVisuals.Check(vob, "");
			count++;
		}

		return count;
	}
}
