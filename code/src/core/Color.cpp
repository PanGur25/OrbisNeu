// A colour as four numbers and as one DWORD

namespace GOTHIC_ENGINE {

	// packing RGBA colors in ulong (4 bytes)
	unsigned long RGBA2DWORD(int iR, int iG, int iB, int iA)
	{
		return ((iA * 256 + iR) * 256 + iG) * 256 + iB;
	}

	// decomposition of 4 bytes into RGBA components
	RGBA DWORD2RGBA(unsigned long dwColor)
	{
		RGBA tmp;

		tmp.B = dwColor % 256; dwColor /= 256;
		tmp.G = dwColor % 256; dwColor /= 256;
		tmp.R = dwColor % 256; dwColor /= 256;
		tmp.Alpha = dwColor % 256;

		return tmp;
	}
}
