#pragma once

class CDeviceTempl;
class CDllsWrapper;
class CMyBackupPackageManager;

#define MOBILE_TRANS_TITLE		_T("Mobile Transfer")

#define ADB_PORT				5037
#define OUR_ADB_PROCESS_NAME	_T("mtadb.exe")

// adb forward
#define APKAGENT_PORT							25047
#define PCPORT_MIN								51200
#define PCPORT_MAX								52000

// start agent
#define APKAGENT_FILENAME						_T("ChuanShuAgent.apk")
#define APKAGENT_FILEPATH						(CGlobal::getWorkingPath()+APKAGENT_FILENAME)
#define APKAGENT_VERSIONCODE					1
#define APKAGENT_PACKAGENAME					_T("com.damy.android.chuanshuagent")
#define APKAGENT_LAUNCH_ACTIVITY				_T(".ui.MainActivity")

// packet
#define PKT_SIZE								32768 //byte
#define ISN										1
#define FEN										10000000
#define PCPART_ID_STR							"SJCS"
#define PROTO_MAJOR_VER							1
#define PROTO_MINOR_VER							0

// Task -> UI message types
#define MSG_DEVICE_ADDED						(WM_USER+100)
#define MSG_DEVICE_REMOVED						(WM_USER+101)

#define MSG_CONTACT_COUNT						(WM_USER+102)
#define MSG_SMS_COUNT							(WM_USER+103)
#define MSG_CALLLOG_COUNT						(WM_USER+104)
#define MSG_PHOTO_COUNT							(WM_USER+105)
#define MSG_MUSIC_COUNT							(WM_USER+106)
#define MSG_VIDEO_COUNT							(WM_USER+107)
#define MSG_APP_COUNT							(WM_USER+108)
#define MSG_CONNECT_SUCCESS						(WM_USER+109)
#define MSG_CONNECT_FAIL						(WM_USER+110)
#define MSG_BACKUP_PROGRESS						(WM_USER+111)
#define MSG_RESTORE_PROGRESS					(WM_USER+112)

#define MSG_SCAN_DELETED_FILES_PROGRESS			(WM_USER+113)

#define MSG_ERASE_APPS_PROGRESS					(WM_USER+114)
#define MSG_ERASE_MUSIC_VIDEOS_PROGRESS			(WM_USER+115)
#define MSG_ERASE_PHOTOS_PROGRESS				(WM_USER+116)
#define MSG_ERASE_OTHERS_PROGRESS				(WM_USER+117)
#define MSG_ERASE_SYSTEM_DATA_PROGRESS			(WM_USER+118)

#define MSG_ANDROID_USBMODE						(WM_USER+200)
#define MSG_ANDROID_OFFLINE						(WM_USER+201)

// Backup item identifiers
#define BACKUP_ITEM_CONTACTS					0x0001
#define BACKUP_ITEM_SMS							0x0002
#define BACKUP_ITEM_CALLLOGS					0x0004
#define BACKUP_ITEM_PHOTOS						0x0008
#define BACKUP_ITEM_MUSIC						0x0010
#define BACKUP_ITEM_VIDEOS						0x0020
#define BACKUP_ITEM_APPS						0x0040

#define BACKUP_ITEM_NONE						0x0000
#define BACKUP_ITEM_ALL							0x007F

#define ITEM_COUNT						7


class CGlobal
{
public:
	CGlobal(void);
	~CGlobal(void);

	static DWORD g_nOtherAdbProcID;
	static CString g_szOtherAdbProcPath;

	// devices list and lock
	static CMap<CString, LPCTSTR, CDeviceTempl*, CDeviceTempl*> g_arrDevices;
	static CCriticalSection g_lockDevices;

	static BOOL g_bExit;
	static CCriticalSection g_lockExitFlag;

	static CDllsWrapper *g_pKDeviceDlls;

	static CMyBackupPackageManager *g_pMyBackupPackageManager;

	static CString getWorkingPath();

	static CString g_szCurBackupPackage;

private:
	static CString g_szWorkingPath;
};

