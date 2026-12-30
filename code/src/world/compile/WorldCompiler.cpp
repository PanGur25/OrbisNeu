// Commands of the interface: compile the light and the world

namespace GOTHIC_ENGINE {

	WorldCompiler worldCompiler;

	void WorldCompiler::DoCompileLight(int type, int radius)
	{
		Progress progress("PROGRESS_COMPILE_LIGHT");

		zTBBox3D* bbox = 0;

		if (!ogame->world || !ogame->world->IsCompiled())
		{
			cmd << "World is not compiled!" << endl;
			return;
		}

		if (dynLightCompile && lightEditor.vobLightSelected)
		{
			bbox = new zTBBox3D;
			float x, y, z;
			zCVobLight *light = lightEditor.vobLightSelected;
			light->GetPositionWorld(x, y, z);
			bbox->maxs = light->GetBBox3DWorld().maxs;
			bbox->mins = light->GetBBox3DWorld().mins;
		}
		else if (radius > 0)
		{
			bbox = new zTBBox3D;
			float x, y, z;
			ogame->GetCameraVob()->GetPositionWorld(x, y, z);
			bbox->maxs = zVEC3(x + 1, y + 1, z + 1);
			bbox->mins = zVEC3(x - 1, y - 1, z - 1);
			bbox->Scale(radius);
		}

		globalTimeDebug.Start();

		if (type == CompileLightMod::VertexOnly)
		{
			//MessageBox(0, ToStr radius, 0, 0);
			ogame->GetWorld()->SetWorldRenderMode(zWLD_RENDER_MODE_VERT_LIGHT);
			ogame->GetWorld()->GenerateStaticWorldLighting(zCWorld::zWLD_LIGHT_VERTLIGHT_ONLY, bbox);
		}
		else
		{
			int level = type;

			if (dynLightCompile) level = 1;

			switch (level)
			{
			case 0:
			case 1:

				ogame->GetWorld()->SetWorldRenderMode(zWLD_RENDER_MODE_LIGHTMAPS);
				ogame->GetWorld()->GenerateStaticWorldLighting(zCWorld::zWLD_LIGHT_VERTLIGHT_LIGHTMAPS_LOW_QUAL, bbox);

				break;
			case 2:

				ogame->GetWorld()->SetWorldRenderMode(zWLD_RENDER_MODE_LIGHTMAPS);
				ogame->GetWorld()->GenerateStaticWorldLighting(zCWorld::zWLD_LIGHT_VERTLIGHT_LIGHTMAPS_MID_QUAL, bbox);
				break;
			case 3:
			default:

				ogame->GetWorld()->GenerateStaticWorldLighting(zCWorld::zWLD_LIGHT_VERTLIGHT_LIGHTMAPS_HI_QUAL, bbox);
				break;
			};

		}

		worldChanges.Set(true);

		if (bbox)
		{
			delete bbox; 
			bbox = nullptr;
		}

		globalTimeDebug.Stop();
	}


	/* Search for leaks in the mesh of the level. It was never connected to the interface, see TODO.md

	static zCArray<zCPolygon*> leakPolygons;

	static void CollectLeakPolygons()
	{
		leakPolygons.EmptyList();
		ogame->GetWorld()->bspTree.FindLeaks(leakPolygons);

		cmd << "Leaks found: " << leakPolygons.GetNumInList() << endl;
	}

	// after the world was drawn
	static void DrawLeakPolygons()
	{
		for (int i = 0; i < leakPolygons.GetNumInList(); i++) leakPolygons[i]->DrawWire(zCOLOR(255, 0, 0));
	}
	*/

	void WorldCompiler::DoCompileWorld(int type)
	{
		if (!ogame->GetWorld())// || ogame->GetWorld()->IsCompiled())
		{
			return;
		}

		Progress progress("PROGRESS_COMPILE_WORLD");

		theApp.SetSelectedVob(NULL, "DoCompileWorld");

		float value = 1.0f;

		zCWorld* world = ogame->GetWorld();
		worldFiles.treeIsReady = false;
		world->DisposeStaticWorld();
		materialsForCompiling.PutBack();

		globalTimeDebug.Start();

		if (type == 0)
		{
			world->CompileWorld(zBSP_MODE_INDOOR, value, FALSE, 0, NULL);
		}
		else
		{
			world->CompileWorld(zBSP_MODE_OUTDOOR, value, FALSE, 0, NULL);
		}

		globalTimeDebug.Stop();

		worldFiles.WorldAfterLoad();

		print.PrintRed(GetLang("UNION_WORLD_ONCOMPILE"));
	}
}
