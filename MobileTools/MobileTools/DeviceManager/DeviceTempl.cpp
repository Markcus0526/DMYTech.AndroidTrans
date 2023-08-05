#include "StdAfx.h"
#include "DeviceTempl.h"
#include "PhoneImageManager.h"


CDeviceTempl::CDeviceTempl(void)
{
	m_pGetCountsInfoTask = NULL;
	m_pBackupTask = NULL;

	m_nContactsCount = -1;
	m_nSmsCount = -1;
	m_nCallLogsCount = -1;
	m_nPhotosCount = -1;
	m_nMusicsCount = -1;
	m_nVideosCount = -1;
	m_nAppsCount = -1;
}


CDeviceTempl::~CDeviceTempl(void)
{
}

UINT CDeviceTempl::getDeviceImageResID()
{
	CString szType, szVendor, szModel;

	switch ( m_deviceType ) {
	case DEVICE_ANDROID:
		szType = _T("android");
		break;

	case DEVICE_IOS:
		szType = _T("ios");
		break;

	case DEVICE_UNKNOWN:
		szType = _T("none");
		break;
	}
	
	szVendor = getVendor();
	szModel = getModel();

	return CPhoneImageManager::getPhoneImageResourceID(szType.MakeLower(), szVendor.MakeLower(), szModel.MakeLower());
}

int CDeviceTempl::getOldContactsCount()
{
	return (m_nContactsCount<0 ? 0 : m_nContactsCount);
}

int CDeviceTempl::getOldSmsCount()
{
	return (m_nSmsCount<0 ? 0 : m_nSmsCount);
}

int CDeviceTempl::getOldCallLogsCount()
{
	return (m_nCallLogsCount<0 ? 0 : m_nCallLogsCount);
}

int CDeviceTempl::getOldPhotosCount()
{
	return (m_nPhotosCount<0 ? 0 : m_nPhotosCount);
}

int CDeviceTempl::getOldMusicCount()
{
	return (m_nMusicsCount<0 ? 0 : m_nMusicsCount);
}

int CDeviceTempl::getOldVideosCount()
{
	return (m_nVideosCount<0 ? 0 : m_nVideosCount);
}

int CDeviceTempl::getOldAppsCount()
{
	return (m_nAppsCount<0 ? 0 : m_nAppsCount);
}

