// Report about the visuals of the location: the page

namespace GOTHIC_ENGINE {

	void CreateHtmlReport(CString path)
	{

		const CString header = "<!DOCTYPE html><html><head><title>Vobs visuals report</title>\
<style type=\"text/css\" media=\"screen\">\
body{font-family:'Segoe UI',Arial,sans-serif;background:#f5f5f5;color:#222222;padding:10px;overflow-y:scroll;}\
html{scrollbar-gutter: stable;}\
h1{font-size:24px;margin:20px 0;color:#2c3e50}\
p{font-size:18px;margin:15px 0}\
.page-container{max-width:1920px;margin:0 auto;width:100%}\
table{width:100%;border-collapse:collapse;background:white;border:2px solid #444;margin:14px 0}\
th{background:#E1E15D;color:#222;font-weight:bold;padding:6px;border:1px solid #444;text-align:left;cursor:pointer;user-select:none;white-space:nowrap}\
td{padding:4px;border:1px solid #444}\
.table_report tr:nth-child(even){background-color:#E4E4E4}\
.table_report tr:nth-child(odd){background-color:#ffffff}\
tr.warning{background-color:#e17a42!important}\
tr.warning td{background-color:#e17a42;color:#222;border:1px solid #444}\
tr.error{background-color:#ff4444!important}\
tr.error td{background-color:#ff4444;color:#222;border:1px solid #444}\
.texture_word_orange{color:#FF6E00;font-weight:bold}\
.texture_word_red{color:#FF001E;font-weight:bold}\
td.high-poly{color:#E5044F;font-weight:bold}\
.report-time{background:#2897FF;padding:15px;border:2px solid #444444;margin:20px 0;color:white;font-size:22px;font-weight:bold;text-align:center}\
.tabs{width:100%;margin-top:10px}.tabs input{display:none}.tabs-labels{display:flex;flex-wrap:wrap;border-bottom:2px solid #444;margin-bottom:10px}.tabs-labels label{padding:10px 15px;cursor:pointer;background:#ddd;border:1px solid #444;border-bottom:none;margin-right:5px;font-weight:700}.tabs-labels label:hover{background:#ccc}.tab{display:none;background:#fff;padding:10px;border:2px solid #444}#tab1:checked~.tabs-labels label[for=tab1],#tab2:checked~.tabs-labels label[for=tab2],#tab3:checked~.tabs-labels label[for=tab3],#tab4:checked~.tabs-labels label[for=tab4],#tab5:checked~.tabs-labels label[for=tab5]{background:#fff;border-bottom:2px solid #fff;text-decoration:underline}#tab1:checked~#content1,#tab2:checked~#content2,#tab3:checked~#content3,#tab4:checked~#content4,#tab5:checked~#content5{display:block}\
</style></head><body>";

		const CString endFile = R"(</div><script>document.querySelectorAll('.table_report').forEach(t=>t.querySelectorAll('th').forEach((h,i)=>{h.dataset.o=h.innerHTML;h.innerHTML+=' &#8597;';h.onclick=()=>{let b=t.tBodies[0],d=h.d=!h.d,r=[...b.rows].filter(x=>!x.querySelector('th'));t.querySelectorAll('th').forEach(x=>x.innerHTML=x.dataset.o+' &#8597;');h.innerHTML=h.dataset.o+(d?' &#9650;':' &#9660;');r.sort((a,c)=>{let x=a.cells[i].innerText.trim(),y=c.cells[i].innerText.trim(),nx=Number(x),ny=Number(y),v=x!==''&&y!==''&&!isNaN(nx)&&!isNaN(ny)?nx-ny:x.localeCompare(y,undefined,{numeric:true,sensitivity:'base'});return d?v:-v});r.forEach(x=>b.appendChild(x))}}))</script></body></html>)";

		std::ofstream outfile;
		outfile.open(path, std::ios_base::trunc);


		outfile << header;


		int pos = path.SearchReverse("\\");

		CString result;

		if (pos != -1)
		{
			result = path.Copy(pos + 1, path.Length() - (pos + 1));
		}
		else
		{
			result = path; // если слеша нет
		}

		outfile << "<div class=\"page-container\"><div class = \"report-time\">Report generated: " + GetTimeForReport() + " | " + result + "</div>";

		outfile << R"(
<div class="tabs">

<input type="radio" name="tabs" id="tab1" checked>
<input type="radio" name="tabs" id="tab2">
<input type="radio" name="tabs" id="tab3">
<input type="radio" name="tabs" id="tab4">
<input type="radio" name="tabs" id="tab5">

<div class="tabs-labels">
<label for="tab1">Warnings (Visuals)</label>
<label for="tab2">Warnings (Textures)</label>
<label for="tab3">Visuals</label>
<label for="tab4">Location mesh</label>
<label for="tab5">Items</label>
</div>
)";


		outfile << "<div class='tab' id='content1'>";

		// WARNING VISUALS
		outfile << "<p><b>Warning visuals table</b></p><table id=\"table_report_warn\" class=\"table_report\">\
<tr><th>Visual name</th><th>Amount</th><th>Polygons</th><th>Problem type</th></tr>";


		for (auto& it : pListReport)
		{
			if (!it.isLocationMesh && it.foundType <= VDF_FILE_TYPE_WORK) // not found OR only in WORK
			{
				if (it.foundType == VDF_FILE_TYPE_NOT_FOUND)
				{
					outfile << "<tr class=\"error\">";
				}
				else
				{
					outfile << "<tr class=\"warning\">";
				}

				outfile << "<td>" << it.visualName.Upper() << "</td>";
				outfile << "<td>" << it.amount << "</td>";

				if (it.polygons >= 2000)
				{
					outfile << "<td class='high-poly'>" << it.polygons << "</td>";
				}
				else {
					outfile << "<td>" << it.polygons << "</td>";
				}

				outfile << "<td>" << it.GetProblemType() << "</td>";

				outfile << "</tr>";
			}
		}

		outfile << "</table>";
		outfile << "</div>";

		outfile << "<div class='tab' id='content2'>";
		// WARNING MESH LOCATION
		outfile << "<p><b>Warning location (mesh) textures table</b></p><table id=\"table_report_mesh_warn\" class=\"table_report\"><tr><th>Material name</th><th>Texture name TGA</th><th>Texture name TEX</th><th>Size</th><th>Problem type</th></tr>";


		for (auto& it : pListReport)
		{
			if (it.isLocationMesh && it.foundType <= VDF_FILE_TYPE_WORK) // not found OR only in WORK
			{
				if (it.foundType == VDF_FILE_TYPE_NOT_FOUND)
				{
					outfile << "<tr class=\"error\">";
				}
				else
				{
					outfile << "<tr class=\"warning\">";
				}

				outfile << "<td>" << it.materialsList[0]->GetObjectName() << "</td>";
				outfile << "<td>" << it.texturesList[0].textureNameTGA << "</td>";
				outfile << "<td>" << it.texturesList[0].textureNameTEX << "</td>";

				if (it.foundType == VDF_FILE_TYPE_NOT_FOUND)
				{
					outfile << "<td>-</td>";
				}
				else
				{
					outfile << "<td>" << it.texturesList[0].textureSizeInfoStr << "</td>";
				}

				outfile << "<td>" << it.GetProblemType() << "</td>";

				outfile << "</tr>";
			}
		}

		outfile << "</table>";
		outfile << "</div>";
		// USUAL VOBS

		outfile << "<div class='tab' id='content3'>";
		outfile << "<p><b>Usual visuals table</b></p><table id=\"table_report_visuals\" class=\"table_report\">\
<tr><th>Visual name</th><th>Amount</th><th>Polygons</th><th>_WORK/VDF</th><th>VDF name</th><th>Material | Texture | Size</th>";


		std::vector<VisualReportEntry*> usualVisuals;
		for (auto& it : pListReport)
		{
			if (!it.isLocationMesh && it.foundType >= VDF_FILE_TYPE_VDF)
			{
				usualVisuals.push_back(&it);
			}
		}
		std::sort(usualVisuals.begin(), usualVisuals.end(),
			[](const VisualReportEntry* a, const VisualReportEntry* b) {

				std::string sa = a->visualName;
				std::string sb = b->visualName;

				std::transform(sa.begin(), sa.end(), sa.begin(), ::tolower);
				std::transform(sb.begin(), sb.end(), sb.begin(), ::tolower);
				return sa < sb;
			});

		for (auto& it : usualVisuals)
		{
			if (!it->isLocationMesh && it->foundType >= VDF_FILE_TYPE_VDF) // only good visuals
			{
				outfile << "<tr>";
				outfile << "<td>" << it->visualName << "</td>";
				outfile << "<td>" << it->amount << "</td>";

				if (it->polygons >= 3000)
				{
					outfile << "<td class='high-poly'>" << it->polygons << "</td>";
				}
				else {
					outfile << "<td>" << it->polygons << "</td>";
				}

				outfile << "<td>" << it->GetFileTypeFound() << "</td>";
				outfile << "<td>" << it->vdfName << "</td>";

				/*
				outfile << "<td>" << it.materialsList[0]->GetObjectName() << "</td>";
				outfile << "<td>" << it.texturesList[0].textureNameTGA << "</td>";
				outfile << "<td>" << it.texturesList[0].textureNameTEX << "</td>";

				outfile << "<td>" << it.texturesList[0].textureSizeInfoStr << "</td>";
				*/

				int count = it->texturesList.size();

				outfile << "<td>";

				for (int i = 0; i < count; i++)
				{
					auto& entry = it->texturesList[i];

					if (entry.material)
					{
						if (entry.isBigTexture)
						{
							outfile << entry.material->GetObjectName()
								<< " | "
								<< entry.textureNameTGA
								<< " | <span style='color:#E5044F; font-weight:bold;'>"
								<< entry.textureSizeInfoStr
								<< "</span>"
								;
						}
						else
						{
							outfile << entry.material->GetObjectName()
								<< " | "
								<< entry.textureNameTGA
								<< " | "
								<< entry.textureSizeInfoStr
								;
						}

					}

					if (count > 1)
					{
						outfile << "<br>";
					}
				}



				outfile << "</td></tr>";



			}
		}


		outfile << "</table>";
		outfile << "</div>";


		outfile << "<div class='tab' id='content4'>";
		// USUAL MESH LOCATION
		outfile << "<p><b>Normal location (mesh) textures table</b></p><table id=\"table_report_mesh\" class=\"table_report\"><tr><th>Material name</th><th>Texture name TGA</th>\
<th>Texture name TEX</th>\
<th>Size</th><th>_WORK/VDF</th><th>VDF name</th>\
</tr>";


		std::vector<VisualReportEntry*> usualMeshes;
		for (auto& it : pListReport)
		{
			if (it.isLocationMesh && it.foundType >= VDF_FILE_TYPE_VDF)
			{
				usualMeshes.push_back(&it);
			}
		}
		std::sort(usualMeshes.begin(), usualMeshes.end(),
			[](const VisualReportEntry* a, const VisualReportEntry* b) {


				std::string sa = a->materialsList[0]->GetObjectName();
				std::string sb = b->materialsList[0]->GetObjectName();

				std::transform(sa.begin(), sa.end(), sa.begin(), ::tolower);
				std::transform(sb.begin(), sb.end(), sb.begin(), ::tolower);
				return sa < sb;
			});

		for (auto& it : usualMeshes)
		{
			if (it->isLocationMesh && it->foundType >= VDF_FILE_TYPE_VDF) // only good textures
			{

				outfile << "<td>" << it->materialsList[0]->GetObjectName() << "</td>";
				outfile << "<td>" << it->texturesList[0].textureNameTGA << "</td>";
				outfile << "<td>" << it->texturesList[0].textureNameTEX << "</td>";


				if (it->texturesList[0].isBigTexture)
				{
					outfile
						<< "<td><span style='color:#E5044F; font-weight:bold;'>"
						<< it->texturesList[0].textureSizeInfoStr
						<< "</span>"
						;
				}
				else
				{
					outfile << "<td>" << it->texturesList[0].textureSizeInfoStr << "</td>";
				}


				outfile << "<td>" << it->GetFileTypeFound() << "</td>";

				outfile << "<td>" << it->vdfName << "</td>";

				outfile << "</tr>";
			}
		}

		outfile << "</table>";
		outfile << "</div>";

		//=============================================================================================
		zCArray<zCVob*> resultArray;


		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, resultArray, 0);

		zCArray<VisualReportEntryItem*> searchItems;

		int num = resultArray.GetNumInList();

		const zSTRING zSTR_SKIP = "\r\t ";

		for (int i = 0; i < num; i++)
		{
			auto pVob = resultArray.GetSafe(i);

			if (pVob)
			{
				if (auto pItem = pVob->CastTo<oCItem>())
				{
					auto pEntry = new VisualReportEntryItem();
					pEntry->count = 1;
					pEntry->name = pItem->GetInstanceName();
					pEntry->inContainer = false;
					pEntry->coords = pItem->GetPositionWorld();
					searchItems.InsertEnd(pEntry);
				}

				if (auto pCont = pVob->CastTo<oCMobContainer>())
				{
					if (pCont->contains.Length() > 0)
					{
						zSTRING info;
						zSTRING s = pCont->contains;

						int wordnr = 1;
						// Get Instance Name
						do {
							info = s.PickWord(wordnr, ",", zSTR_SKIP);
							if (!info.IsEmpty()) {
								// Create these Objects
								zSTRING name = info.PickWord(1, ":", zSTR_SKIP);
								int num = info.PickWord(3, ":", zSTR_SKIP).ToInt();
								if (num <= 0) num = 1;

								int index = parser->GetIndex(name);
								if (index >= 0 && parser->MatchClass(index, oCItem::classDef->scriptClassName))
								{
									auto pEntry = new VisualReportEntryItem();
									pEntry->count = 1;
									pEntry->name = name;
									pEntry->inContainer = true;
									pEntry->contName = pCont->GetObjectName();
									pEntry->coords = pCont->GetPositionWorld();
									searchItems.InsertEnd(pEntry);
								}
							}
							wordnr += 2;

						} while (!info.IsEmpty());
					}
				}


			}
		}

		outfile << "<div class='tab' id='content5'>";
		outfile << "<p><b>Items table</b></p><table id=\"table_report_items\" class=\"table_report\"><tr><th>Item instance</th><th>Coords</th><th>In container</th></tr>";

		for (int i = 0; i < searchItems.GetNum(); i++)
		{
			auto entry = searchItems.GetSafe(i);

			if (entry)
			{
				outfile << "<tr>";
				outfile << "<td>" << entry->name << "</td>";
				outfile << "<td>" << entry->coords.ToString() << "</td>";

				if (entry->inContainer)
				{
					if (entry->contName.Length() > 0)
					{
						outfile << "<td>" << entry->contName << "</td>";
					}
					else
					{
						outfile << "<td>" << "yes" << "</td>";
					}

				}
				else
				{
					outfile << "<td>" << "-" << "</td>";
				}


				outfile << "</tr>";
			}
		}

		outfile << "</table>";
		outfile << "</div>";

		searchItems.DeleteListDatas();

		//====================================================================================================
		outfile << endFile;

		pListReport.clear();
		outfile.close();

	}
}
