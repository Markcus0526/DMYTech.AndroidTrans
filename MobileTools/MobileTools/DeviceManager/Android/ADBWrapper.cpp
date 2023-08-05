#include "StdAfx.h"
#include "ADBWrapper.h"

#include "MiscUtils.h"
#include "Global.h"

HMODULE CADBWrapper::m_hDll = NULL;

adb_list_devices_t CADBWrapper::m_padb_list_devices = NULL;
adb_screen_image_t CADBWrapper::m_padb_screen_image = NULL;
adb_get_device_vendor_t CADBWrapper::m_padb_get_device_vendor = NULL;
adb_get_device_model_t CADBWrapper::m_padb_get_device_model = NULL;
adb_reboot_device_t CADBWrapper::m_padb_reboot_device = NULL;
adb_get_freespace_t CADBWrapper::m_padb_get_freespace = NULL;
adb_test_server_t CADBWrapper::m_padb_test_server = NULL;
adb_install_apk_t CADBWrapper::m_padb_install_apk = NULL;
adb_uninstall_apk_t CADBWrapper::m_padb_uninstall_apk = NULL;
adb_start_agent_t CADBWrapper::m_padb_start_agent = NULL;
adb_forward_tcp_t CADBWrapper::m_padb_forward_tcp = NULL;
adb_get_install_location_t CADBWrapper::m_padb_get_install_location = NULL;
adb_set_install_location_t CADBWrapper::m_padb_set_install_location = NULL;

int CADBWrapper::loadADBWrapper()
{
	if ( m_hDll != NULL ) {
		return 0; // success
	}

	m_hDll = LoadLibrary(_T("ADBWrapper.dll"));

	if ( m_hDll == NULL ) {
		return 1; // library not found
	}

	bool b_ok = true;

	b_ok &= NULL != (m_padb_list_devices = (adb_list_devices_t) GetProcAddress (m_hDll, "adb_list_devices"));
	b_ok &= NULL != (m_padb_screen_image = (adb_screen_image_t) GetProcAddress (m_hDll, "adb_screen_image"));
	b_ok &= NULL != (m_padb_get_device_vendor = (adb_get_device_vendor_t) GetProcAddress (m_hDll, "adb_get_device_vendor"));
	b_ok &= NULL != (m_padb_get_device_model = (adb_get_device_model_t) GetProcAddress (m_hDll, "adb_get_device_model"));
	b_ok &= NULL != (m_padb_reboot_device = (adb_reboot_device_t) GetProcAddress (m_hDll, "adb_reboot_device"));
	b_ok &= NULL != (m_padb_get_freespace = (adb_get_freespace_t) GetProcAddress (m_hDll, "adb_get_freespace"));
	b_ok &= NULL != (m_padb_test_server = (adb_test_server_t) GetProcAddress (m_hDll, "adb_test_server"));
	b_ok &= NULL != (m_padb_install_apk = (adb_install_apk_t) GetProcAddress (m_hDll, "adb_install_apk"));
	b_ok &= NULL != (m_padb_uninstall_apk = (adb_uninstall_apk_t) GetProcAddress (m_hDll, "adb_uninstall_apk"));
	b_ok &= NULL != (m_padb_start_agent = (adb_start_agent_t) GetProcAddress (m_hDll, "adb_start_agent"));
	b_ok &= NULL != (m_padb_forward_tcp = (adb_forward_tcp_t) GetProcAddress (m_hDll, "adb_forward_tcp"));
	b_ok &= NULL != (m_padb_get_install_location = (adb_get_install_location_t) GetProcAddress (m_hDll, "adb_get_install_location"));
	b_ok &= NULL != (m_padb_set_install_location = (adb_set_install_location_t) GetProcAddress (m_hDll, "adb_set_install_location"));

	return (b_ok ? 0 : 2);
}

void CADBWrapper::freeADBWrapper()
{
	if ( m_hDll != NULL ) {
		FreeLibrary(m_hDll);
	}
}

bool CADBWrapper::getDeviceIDList ( CStringList &o_arrDeviceIDs )
{
	CString szDevices;
	bool bRet = true;

	if ( m_padb_list_devices != NULL ) {
		char* devices = m_padb_list_devices();
		if (devices == NULL)
			return false;

		szDevices = devices;

#if 1
		CStringList arrDeviceIDLines, arrOneDevice;

		bRet = CMiscUtils::splitString(szDevices, CString("\r\n"), arrDeviceIDLines);
		if ( bRet == false ) {
			return true;
		}

		//Process (show) the items in the list.
		for( POSITION pos = arrDeviceIDLines.GetHeadPosition(); pos != NULL; )
		{
			arrOneDevice.RemoveAll();
			CMiscUtils::splitString(arrDeviceIDLines.GetNext( pos ), CString("\t "), arrOneDevice);
			
			if ( arrOneDevice.GetTail().Compare(_T("offline")) == 0 ) 
			{
				AfxGetApp()->m_pMainWnd->PostMessage(MSG_ANDROID_OFFLINE, 0, 0);
			}
			else
			{
				o_arrDeviceIDs.AddTail(arrOneDevice.GetHead());
			}
		}

#else
		int nLen, nID = 0;
		nLen = szDevices.GetLength();

		while ( CMiscUtils::getSubString(szOneDevice, szDevices, nLen, nID, '\n', '\\') ) {
			if ( szOneDevice.IsEmpty() == false ) {
				CString *pszNewStr = new CString(szOneDevice);
				o_arrDeviceIDs.AddTail(*pszNewStr);
			}
			nID ++;
		}

		return (nID>0);
#endif
	}

	return true;
}

CString CADBWrapper::getScreenImage ( LPCTSTR i_szHardwareID, LPCTSTR i_szBmpPath )
{
	// Convert to UTF8
	// http://stackoverflow.com/questions/859304/convert-cstring-to-const-char
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);
	CT2A utf8Param2(i_szBmpPath, CP_UTF8);

	if ( m_padb_screen_image != NULL ) {
		return CString(m_padb_screen_image(utf8Param1.m_psz, utf8Param2.m_psz));
	}

	return CString("");
}

CString CADBWrapper::getDeviceVendor ( LPCTSTR i_szHardwareID )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_get_device_vendor != NULL ) {
		char *cszDeviceVendor = m_padb_get_device_vendor(utf8Param1);
		CStringW szDeviceVendorW = CA2W((char*)cszDeviceVendor, CP_UTF8);
		CString szDeviceVendor = CW2T(szDeviceVendorW);

		return szDeviceVendor;
	}

	return CString("");
}

CString CADBWrapper::getDeviceModel ( LPCTSTR i_szHardwareID )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_get_device_model != NULL ) {
		char *cszDeviceModel = m_padb_get_device_model(utf8Param1);
		CStringW szDeviceModelW = CA2W((char*)cszDeviceModel, CP_UTF8);
		CString szDeviceModel = CW2T(szDeviceModelW);

		return szDeviceModel;
	}

	return CString("");
}

void CADBWrapper::rebootDevice ( LPCTSTR i_szHardwareID )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_reboot_device != NULL ) {
		m_padb_reboot_device(utf8Param1);
	}
}

CString CADBWrapper::getFreeSpace ( LPCTSTR i_szHardwareID )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_get_freespace != NULL ) {
		return CString(m_padb_get_freespace(utf8Param1));
	}

	return CString("");
}

void CADBWrapper::testServer ()
{
	if ( m_padb_test_server != NULL ) {
		m_padb_test_server();
	}
}

int CADBWrapper::installApk ( LPCTSTR i_szHardwareID, LPCTSTR i_szApkName, LPCTSTR i_szVcode, 
	LPCTSTR i_szVname, LPCTSTR i_szPackage, int i_nLocation, LPCTSTR i_szLocalApkPath )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);
	CT2A utf8Param2(i_szApkName, CP_UTF8);
	CT2A utf8Param3(i_szVcode, CP_UTF8);
	CT2A utf8Param4(i_szVname, CP_UTF8);
	CT2A utf8Param5(i_szPackage, CP_UTF8);
	CT2A utf8Param6(i_szLocalApkPath, CP_UTF8);

	if ( m_padb_install_apk != NULL ) {
		return m_padb_install_apk(utf8Param1, utf8Param2, utf8Param3, utf8Param4, utf8Param5, i_nLocation, utf8Param6);
	}

	return -1;
}

int CADBWrapper::uninstallApk ( LPCTSTR i_szHardwareID, LPCTSTR i_szApkName, LPCTSTR i_szPackageName, 
	bool i_bReportStatus )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);
	CT2A utf8Param2(i_szApkName, CP_UTF8);
	CT2A utf8Param3(i_szPackageName, CP_UTF8);

	if ( m_padb_uninstall_apk != NULL ) {
		return m_padb_uninstall_apk(utf8Param1, utf8Param2, utf8Param3, i_bReportStatus);
	}

	return -1;
}

int CADBWrapper::startAgent ( LPCTSTR i_szHardwareID, LPCTSTR i_szAgentFile, int i_nAgentVersion, 
	LPCTSTR i_szAgentPackage, LPCTSTR i_szLaunchActivity)
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);
	CT2A utf8Param2(i_szAgentFile, CP_UTF8);
	CT2A utf8Param3(i_szAgentPackage, CP_UTF8);
	CT2A utf8Param4(i_szLaunchActivity, CP_UTF8);

	if ( m_padb_start_agent != NULL ) {
		return m_padb_start_agent(utf8Param1, utf8Param2, i_nAgentVersion, utf8Param3, utf8Param4);
	}

	return -1;
}

int CADBWrapper::forwardTcp ( LPCTSTR i_szHardwareID, int i_nPcPort )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_forward_tcp != NULL ) {
		return m_padb_forward_tcp(utf8Param1, i_nPcPort, APKAGENT_PORT);
	}

	return -1;
}

int CADBWrapper::getInstallLocation ( LPCTSTR i_szHardwareID )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_get_install_location != NULL ) {
		return m_padb_get_install_location(utf8Param1);
	}

	return -1;
}

int CADBWrapper::setInstallLocation ( LPCTSTR i_szHardwareID, int i_nLocation )
{
	CT2A utf8Param1(i_szHardwareID, CP_UTF8);

	if ( m_padb_set_install_location != NULL ) {
		return m_padb_set_install_location(utf8Param1, i_nLocation);
	}

	return -1;
}

