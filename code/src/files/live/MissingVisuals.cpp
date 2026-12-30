// See MissingVisuals.h

namespace GOTHIC_ENGINE {

	// Instead of a model which was not found, a loaded vob gets an empty one without a name. For a mesh of the level the
	// engine then says a number: "#52"
	static bool HasLook(zCVob* vob)
	{
		if (!vob->GetVisual()) return false;

		const std::string name = vob->GetVisual()->GetVisualName().ToChar();
		return !name.empty() && name[0] != '#';
	}

	void MissingVisuals::Check(zCVob* vob, const zSTRING& visual)
	{
		if (HasLook(vob))
		{
			Forget(vob);
			return;
		}

		names[vob] = zSTRING(visual).Upper().ToChar();
	}

	std::string MissingVisuals::Get(zCVob* vob) const
	{
		const auto found = names.find(vob);

		return found == names.end() || HasLook(vob) ? "" : found->second;
	}

	// One for all: it is never drawn, and it has a name only while a vob is written
	zCProgMeshProto* NameForArchive::GetStandIn()
	{
		static zCProgMeshProto* const standIn = new zCProgMeshProto();
		return standIn;
	}

	NameForArchive::NameForArchive(zCVob* vob) : vob(vob), visual(vob->visual), named(false), replaced(false)
	{
		const std::string name = missingVisuals.Get(vob);

		if (name.empty()) return;

		// the empty one of the vob is better, it has the right class
		if (visual)
		{
			visual->SetObjectName(name.c_str());
			named = visual->GetVisualName() == name.c_str();
			if (named) return;

			visual->SetObjectName("");
		}

		GetStandIn()->SetObjectName(name.c_str());
		vob->visual = GetStandIn();
		replaced = true;
	}

	NameForArchive::~NameForArchive()
	{
		if (named) visual->SetObjectName("");
		if (!replaced) return;

		vob->visual = visual;
		GetStandIn()->SetObjectName("");
	}

	// Another vob can get the address of a deleted one
	void __fastcall DeleteVob_Union(zCVob* vob, void* vt);
	CInvoke <void(__thiscall*) (zCVob*)> Ivk_DeleteVob(MultiZenDef(0x005D32A0, 0x005F2490, 0, 0x005FE470), DeleteVob_Union, IVK_AUTO);

	void __fastcall DeleteVob_Union(zCVob* vob, void* vt)
	{
		if (!theApp.isExit) missingVisuals.Forget(vob);

		Ivk_DeleteVob(vob);
	}
}
