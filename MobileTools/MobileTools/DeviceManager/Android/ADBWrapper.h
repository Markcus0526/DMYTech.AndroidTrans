#ifndef ADB_WRAPPER_H
#define ADB_WRAPPER_H

typedef char* (*adb_list_devices_t) ();
typedef char* (*adb_screen_image_t) (const char* hardwareid, const char* bmppath);
typedef char* (*adb_get_device_vendor_t) (const char* hardwareid);
typedef char* (*adb_get_device_model_t) (const char* hardwareid);
typedef void (*adb_reboot_device_t) (const char* hardwareid);
typedef char* (*adb_get_freespace_t) (const char* hardwareid);
typedef void (*adb_test_server_t) ();
typedef int (*adb_install_apk_t) (const char* hardwareid, const char* apkname, const char* vcode, const char* vname, 
	const char* package, int location, const char* localapk_path);	//Modified by CSC
typedef int (*adb_uninstall_apk_t) (const char* hardwareid, const char* apkname, const char* package_name, bool bReportStatus);
typedef int (*adb_start_agent_t) (const char* hardwareid, const char* apkagent_file, int apkagent_versioncode, 
	const char* agent_package, const char *launch_activity);
typedef int (*adb_forward_tcp_t) (const char* hardwareid, int localport, int remote_port);
typedef int (*adb_get_install_location_t) (const char* hardwareid);
typedef int (*adb_set_install_location_t) (const char* hardwareid, int install_location);

class CADBWrapper
{
private:
	static HMODULE m_hDll;

	static adb_list_devices_t m_padb_list_devices;
	static adb_screen_image_t m_padb_screen_image;
	static adb_get_device_vendor_t m_padb_get_device_vendor;
	static adb_get_device_model_t m_padb_get_device_model;
	static adb_reboot_device_t m_padb_reboot_device;
	static adb_get_freespace_t m_padb_get_freespace;
	static adb_test_server_t m_padb_test_server;
	static adb_install_apk_t m_padb_install_apk;
	static adb_uninstall_apk_t m_padb_uninstall_apk;
	static adb_start_agent_t m_padb_start_agent;
	static adb_forward_tcp_t m_padb_forward_tcp;
	static adb_get_install_location_t m_padb_get_install_location;
	static adb_set_install_location_t m_padb_set_install_location;

public:
	// Try to load the ADBWrapper.dll
	// returns 
	//     0 success: all symbols were loaded
	//     1 fail: library was not found
	//     2 fail: some symbols are NULL
	static int loadADBWrapper();
	static void freeADBWrapper();

public:
	static bool getDeviceIDList ( CStringList &o_arrDeviceIDs );
	static CString getScreenImage ( LPCTSTR i_szHardwareID, LPCTSTR i_szBmpPath );
	static CString getDeviceVendor ( LPCTSTR i_szHardwareID );
	static CString getDeviceModel ( LPCTSTR i_szHardwareID );
	static void rebootDevice ( LPCTSTR i_szHardwareID );
	static CString getFreeSpace ( LPCTSTR i_szHardwareID );
	static void testServer ();
	static int installApk ( LPCTSTR i_szHardwareID, LPCTSTR i_szApkName, LPCTSTR i_szVcode, LPCTSTR i_szVname, 
		LPCTSTR _szPackage, int i_nLocation, LPCTSTR i_szLocalApkPath );
	static int uninstallApk ( LPCTSTR i_szHardwareID, LPCTSTR i_szApkName, LPCTSTR i_szPackageName, 
		bool i_bReportStatus );

	// start the agent app, if there is no one, install it.
	// return 0:success, 1:install failed
	// because of ac_*() functions returns greater than 0 value on fail, returned 1 not -1.
	static int startAgent ( LPCTSTR i_szHardwareID, LPCTSTR i_szAgentFile, int i_nAgentVersion, 
		LPCTSTR i_szAgentPackage, LPCTSTR i_szLaunchActivity);
	static int forwardTcp ( LPCTSTR i_szHardwareID, int i_nPcPort );
	static int getInstallLocation ( LPCTSTR i_szHardwareID );
	static int setInstallLocation ( LPCTSTR i_szHardwareID, int i_nLocation );
};



#endif
