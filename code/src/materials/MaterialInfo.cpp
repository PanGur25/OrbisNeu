// Text about a material and its texture

namespace GOTHIC_ENGINE {

	zSTRING GetTextureSizeInfo(zCMaterial* mat, bool& bigtexture)
	{
		zSTRING sPixelsInfo;

		if (mat && mat->texture)
		{
			int sizeX = mat->texture->GetTextureInfo().sizeX;
			int sizeY = mat->texture->GetTextureInfo().sizeY;


			sPixelsInfo = Z sizeX
				+ "x" + Z sizeY
				;

			if (sizeX > 1024 || sizeY > 1024)
			{
				bigtexture = true;
			}
		}

		return sPixelsInfo;
	}

	zSTRING GetMaterialInfoAsString(zCMaterial* mat)
	{
		bool isBigTexture = false;

		zSTRING textureSizeInfoStr = A GetTextureSizeInfo(mat, isBigTexture);

		zSTRING text = "Mat: " + mat->GetName()
			+ " | Texture: " + mat->texture->GetObjectName()
			+ " | " + textureSizeInfoStr
			+ " | noCollDet: " + Z mat->noCollDet
			+ " | MatGroup: " + Z mat->GetMatGroupString()
			;

		return text;
	}
}
