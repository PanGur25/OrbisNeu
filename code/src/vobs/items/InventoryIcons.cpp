// Pictures of items as they look in the inventory

namespace GOTHIC_ENGINE {

	void MarkAlhpa()
	{
		static bool init = false;

		if (init) return;

		zCMaterial *mat = zNEW(zCMaterial("Occluder_Poly_Mat"));
		mat->color = zCOLOR(255, 255, 255);

		auto bspTree = ogame->GetWorld()->bspTree;

		bspTree.mesh->CreateListsFromArrays();

		for (int i = 0; i<bspTree.mesh->numPoly; i++) {
			zCPolygon *poly = bspTree.mesh->Poly(i);
			if (poly->flags.occluder || poly->flags.ghostOccluder) {

				poly->SetMaterial(mat);
			};
		};

		init = true;

	}

	zCTexture* GetScreenTex(zSTRING name)
	{
		zCTexConGeneric* texCon = reinterpret_cast<zCTexConGeneric*>(zrenderer->CreateTextureConvert());
		zrenderer->Vid_GetFrontBufferCopy(*texCon);
		zCTextureInfo texInfo = texCon->GetTextureInfo();

		texInfo.texFormat = zRND_TEX_FORMAT_RGB_565;
		texInfo.numMipMap = 1;
		texInfo.sizeX = 256;
		texInfo.sizeY = 256;
		texInfo.refSizeX = 256;
		texInfo.refSizeY = 256;
		texCon->SetDetailTextureMode(FALSE);
		texCon->ConvertTextureFormat(texInfo);

		zCTexture* tex = zrenderer->CreateTexture();
		zCTextureExchange::CopyContents(texCon, tex);

		texCon->SaveToFileFormat(name + "-C.TEX");

		return tex;
	}

	void CreateInvIcons()
	{
		if (zKeyToggled(KEY_F1)) {
			zinput->ClearKeyBuffer();

			zSTRING scriptClassName = "C_Item";

			zCView* dtp_item = NULL;

			if (!scriptClassName.IsEmpty())
			{

				int pos, typ, anz, c, classindex;
				// zSTRING* s;

				CString f1, f2, f3;
				classindex = parser->GetIndex(scriptClassName);
				if (classindex != -1)
				{
					parser->GetSymbolInfo(classindex, typ, anz);
					pos = parser->GetInstance(classindex, 0);

					int count = 0;

					while (pos >= 0)
					{
						zSTRING s = parser->GetSymbolInfo(pos, typ, c);
						pos = parser->GetInstance(classindex, pos + 1);

						auto vob = dynamic_cast<zCVob*>(zCObject::CreateNewInstance("oCItem"));
						if (!vob) return;

						if (dynamic_cast<oCItem*>(vob))
							dynamic_cast<oCItem*>(vob)->InitByScript(parser->GetIndex(s), 1);
						else zRELEASE(vob);
						if (!dtp_item)
							dtp_item = new zCView(0, 0, 8191, 8191, VIEW_VIEWPORT);
						zrenderer->Vid_Clear(zCOLOR(100, 100, 100, 255), 3);


						if (dynamic_cast<oCItem*>(vob))
							dynamic_cast<oCItem*>(vob)->oCItem::RenderItem(ogame->GetWorld(), dtp_item, 0.0);

						GetScreenTex(dynamic_cast<oCItem*>(vob)->GetInstanceName());

						count += 1;

						if (count >= 20)
						{
							//break;
						}
					}


				}

			};
		};

	}
}
