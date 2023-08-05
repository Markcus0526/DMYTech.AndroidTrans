#pragma once

class CPhoneImageManager
{
public:
	CPhoneImageManager(void);
	~CPhoneImageManager(void);

	static UINT getPhoneImageResourceID ( LPCTSTR i_szPhoneType, 
		LPCTSTR i_szPhoneVendor=_T("none"), LPCTSTR i_szPhoneModel=_T("none") );

private:
	static void loadPhoneImages();

private:
	static bool g_bInited;

	static CMap<CString, LPCTSTR, UINT, UINT> g_mapPhoneImages;
};

