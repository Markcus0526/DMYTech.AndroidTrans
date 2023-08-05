#include "StdAfx.h"
#include "PhoneImageManager.h"

#include "resource.h"


bool CPhoneImageManager::g_bInited = false;
CMap<CString, LPCTSTR, UINT, UINT> CPhoneImageManager::g_mapPhoneImages;

CPhoneImageManager::CPhoneImageManager(void)
{
}


CPhoneImageManager::~CPhoneImageManager(void)
{
}

void CPhoneImageManager::loadPhoneImages()
{
	g_mapPhoneImages.InitHashTable(100, TRUE);

	g_mapPhoneImages[_T("android-htc-none")] = IDB_HTC;
	g_mapPhoneImages[_T("android-lg-none")] = IDB_LG;
	g_mapPhoneImages[_T("android-motorola-none")] = IDB_MOTOROLA; // ?
	g_mapPhoneImages[_T("android-sony-none")] = IDB_SONY;
	g_mapPhoneImages[_T("android-symbian-none")] = IDB_SYMBIAN; // ?
	g_mapPhoneImages[_T("android-bodafone-none")] = IDB_VODAFONE;
	g_mapPhoneImages[_T("android-samsung-none")] = IDB_SAMSUNG;
	g_mapPhoneImages[_T("android-huawei-none")] = IDB_HUAWEI;
	g_mapPhoneImages[_T("android-nokia-none")] = IDB_NOKIA; // ?
	g_mapPhoneImages[_T("android-coolpad-none")] = IDB_COOLPAD;
	g_mapPhoneImages[_T("android-lenovo-none")] = IDB_LENOVO;
	g_mapPhoneImages[_T("android-teclast-none")] = IDB_TECLAST;
	g_mapPhoneImages[_T("android-meizu-none")] = IDB_MEIZU;
	g_mapPhoneImages[_T("android-xiaomi-none")] = IDB_XIAOMI;
	g_mapPhoneImages[_T("android-zte-none")] = IDB_ZTE;
	g_mapPhoneImages[_T("android-google-none")] = IDB_GOOGLE;
	g_mapPhoneImages[_T("android-none-none")] = IDB_ANDROID;

	g_mapPhoneImages[_T("ios-apple-iphone 4")] = IDB_IPHONE4;
	g_mapPhoneImages[_T("ios-apple-iphone 4s")] = IDB_IPHONE4;
	g_mapPhoneImages[_T("ios-apple-iphone 4c")] = IDB_IPHONE4;
	g_mapPhoneImages[_T("ios-apple-iphone 5")] = IDB_IPHONE5;
	g_mapPhoneImages[_T("ios-apple-iphone 5s")] = IDB_IPHONE5;
	g_mapPhoneImages[_T("ios-apple-iphone 5c")] = IDB_IPHONE5;
	g_mapPhoneImages[_T("ios-apple-iphone 6")] = IDB_IPHONE6;
	g_mapPhoneImages[_T("ios-apple-ipad")] = IDB_IPAD;
	g_mapPhoneImages[_T("ios-apple-ipod")] = IDB_IPOD;
	g_mapPhoneImages[_T("ios-apple-none")] = IDB_IPHONE;

	g_mapPhoneImages[_T("blackberry-none-none")] = IDB_BLACKBERRY;

	g_bInited = true;
}

UINT CPhoneImageManager::getPhoneImageResourceID ( LPCTSTR i_szPhoneType, 
	LPCTSTR i_szPhoneVendor, LPCTSTR i_szPhoneModel )
{
	CString szKey;

	if ( g_bInited == false ) {
		loadPhoneImages();
	}

	UINT nRetVal;

	szKey.Format(_T("%s-%s-%s"), i_szPhoneType, i_szPhoneVendor, i_szPhoneModel);
	nRetVal = g_mapPhoneImages[szKey];
	if ( nRetVal > 0 ) {
		return nRetVal;
	}

	szKey.Format(_T("%s-%s-none"), i_szPhoneType, i_szPhoneVendor);
	nRetVal = g_mapPhoneImages[szKey];
	if ( nRetVal > 0 ) {
		return nRetVal;
	}

	szKey.Format(_T("%s-none-none"), i_szPhoneType);
	nRetVal = g_mapPhoneImages[szKey];
	if ( nRetVal > 0 ) {
		return nRetVal;
	}

	return IDB_MISPHONE;
}
