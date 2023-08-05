#include "stdafx.h"
#include <sys/types.h>
#include <sys/stat.h>
#include<errno.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<direct.h>
#include <ctime>
#include "itdb_mgr.h"
#include <Wia.h>

//#include<time.h>

#if DEV_TEST
#include <vld.h>
#endif

#include "CommonData.h"
#include "MobileDeviceWrapper.h"
#include "pys.h"

plist_t AssertList = NULL;
#define MIN_DATA_FREE_SPACE				100 * 1024 * 1024	//100MB

char strMonth[12][5]={"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};

DWORD WINAPI LoadToDeviceThread(_In_  LPVOID lpParameter)
{
	CMobileDeviceWrapper *pDeviceWrapper = (CMobileDeviceWrapper*)lpParameter;
	if ( pDeviceWrapper )
	{
		pDeviceWrapper->LoadToDevice(pDeviceWrapper->m_loadSqlPath);
	}

	return 0;
}

DWORD WINAPI ReadFromDeviceThread(_In_  LPVOID lpParameter)
{
	CMobileDeviceWrapper *pDeviceWrapper = (CMobileDeviceWrapper*)lpParameter;
	if ( pDeviceWrapper )
	{
		pDeviceWrapper->ReadFromDevice(pDeviceWrapper->m_loadSqlPath, pDeviceWrapper->m_dataPath);
	}

	return 0;
}

DWORD WINAPI MobileSyncThreadProc(_In_  LPVOID lpParameter)
{
	((CMobileDeviceWrapper*)lpParameter)->MobileSyncThreadFunc();
	return 0;
}

DWORD WINAPI InstallationThreadProc(_In_  LPVOID lpParameter)
{
	((CMobileDeviceWrapper*)lpParameter)->InstallationThreadFunc();
	return 0;
}

DWORD WINAPI SpringBoardThreadProc(_In_  LPVOID lpParameter)
{
	((CMobileDeviceWrapper*)lpParameter)->SpringBoardThreadFunc();
	return 0;
}

int CMobileDeviceWrapper::MobileSyncThreadFunc()
{
	return SockThreadFunc(m_sk_mobile, true);
}

int CMobileDeviceWrapper::InstallationThreadFunc()
{
	return SockThreadFunc(m_sk_installation, true);
}

int CMobileDeviceWrapper::SpringBoardThreadFunc()
{
	return SockThreadFunc(m_sk_springboard, true);
}

CMobileDeviceWrapper::CMobileDeviceWrapper()
{
	char strUtf8[MAX_STR];
	char* appDataPath = NULL;
	size_t length = 0;
	InitObjects();
	memset(this, 0, sizeof(CMobileDeviceWrapper));
	_dupenv_s(&appDataPath, &length, APPDATA_STR);

	if (!appDataPath)
		return;

	if ( get_utf8_from_ansi(appDataPath, strUtf8) )
	{
		SAFE_DELETE(appDataPath);
		appDataPath = strdup(strUtf8);
	}


	//g_pDllsWrapper = new CDllWrapper();
	m_Msg = (char *)calloc(1, MAX_STR);
	m_ErrorMsg = (char *)calloc(1, MAX_STR);
	m_StatusText = (char *)calloc(1, MAX_STR);
	m_SubStatusText = (char *)calloc(1, MAX_STR);
	m_DeviceIDChar = (char *)malloc(MAX_DEVICEID_LEN);
	
	//make path strings
	m_WorkPath = (char *)malloc(MAX_FNAME);
	strcpy_s(m_WorkPath, MAX_FNAME, appDataPath);
	strcat_s(m_WorkPath, MAX_FNAME, APP_PATH);

	m_TempFolderPath = (char *)malloc(MAX_FNAME);
	strcpy_s(m_TempFolderPath, MAX_FNAME, m_WorkPath);
	strcat_s(m_TempFolderPath, MAX_FNAME, TEMP_PATH);

	m_BackupFolderPath = (char *)malloc(MAX_FNAME);
	strcpy_s(m_BackupFolderPath, MAX_FNAME, m_WorkPath);
	strcat_s(m_BackupFolderPath, MAX_FNAME, BACKUP_PATH);

	m_ExtractFolderPath = (char *)malloc(MAX_FNAME);
	strcpy_s(m_ExtractFolderPath, MAX_FNAME, m_TempFolderPath);
	strcat_s(m_ExtractFolderPath, MAX_FNAME, EXTRACT_PATH);

	m_ExtractRandomFolderPath = (char *)malloc(MAX_FNAME);
	strcpy_s(m_ExtractRandomFolderPath, MAX_FNAME, m_TempFolderPath);
	strcat_s(m_ExtractRandomFolderPath, MAX_FNAME, EXTRACT_PATH);

	m_ITunesBackupFolderPath = (char *)malloc(MAX_FNAME);
	strcpy_s(m_ITunesBackupFolderPath, MAX_FNAME, appDataPath);
	strcat_s(m_ITunesBackupFolderPath, MAX_FNAME, ITUNES_BACKUP_PATH);

	//make new directories
	_mkdir(m_WorkPath);
	_mkdir(m_BackupFolderPath);
	if (isLocalDirectory(m_TempFolderPath))
	{
		removeLocalPathRecursively(m_TempFolderPath);
	}
	_mkdir(m_TempFolderPath);
	_mkdir(m_ExtractFolderPath);
	SAFE_DELETE(appDataPath);

	//juj added
	m_ServiceNotificationCallback = NULL;

	apps = NULL;
	contacts = NULL;
	notes = NULL;
	calendar = NULL;
	sms = NULL;
	callhis = NULL;
	musics = NULL;
	videos = NULL;
	photos = NULL;
	cameras = NULL;
	playlists = NULL;
	voicememos = NULL;

	GdiplusStartupInput gdiplusStartupInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);

	m_sk_atc = NULL;
	m_sk_installation = NULL;
	m_sk_springboard = NULL;
	m_sk_mobile = NULL;

	m_pItdbManagerByML = NULL;
	m_pRItdbManager = NULL;
	m_pMediaDBMgr = NULL;

	m_bExistVoiceMemo = false;

	InitializeCriticalSection(&m_csSock);
	
	m_arrayPlistRecv = new std::vector<plist_t>;
//	m_hThread = CreateThread(NULL, 0, SockThreadProc, (LPVOID)this, 0, NULL);	
	
	m_rjwTest = -1;
	//EnterCriticalSection(&m_csSock);
}

CMobileDeviceWrapper::~CMobileDeviceWrapper(void)
{
	//EnterCriticalSection(&m_csSock);
	LeaveCriticalSection(&m_csSock);

	DeleteCriticalSection(&m_csSock);

	if (m_WorkPath)					free(m_WorkPath);
	if (m_TempFolderPath)			free(m_TempFolderPath);
	if (m_BackupFolderPath)			free(m_BackupFolderPath);
	if (m_ExtractFolderPath)		free(m_ExtractFolderPath);
	if (m_ITunesBackupFolderPath)	free(m_ITunesBackupFolderPath);
	if (m_Msg)						free(m_Msg);
	if (m_ErrorMsg)					free(m_ErrorMsg);
	if (m_StatusText)				free(m_StatusText);
	if (m_SubStatusText)			free(m_SubStatusText);
	if (m_DeviceIDChar)				free(m_DeviceIDChar);
	if (m_Lang)						free(m_Lang);
	if (m_DeviceModelDetail)		free(m_DeviceModelDetail);
	if (m_DeviceModel)				free(m_DeviceModel);
	if (m_DeviceName)				free(m_DeviceName);
	if (m_DeviceClass)				free(m_DeviceClass);
	if (m_DeviceModelNumber)		free(m_DeviceModelNumber);
	if (m_DevicePhoneNumber)		free(m_DevicePhoneNumber);
	if (m_DeviceProductType)		free(m_DeviceProductType);
	if (m_DeviceFirmwareVersion)	free(m_DeviceFirmwareVersion);
	if (m_DeviceSerial)				free(m_DeviceSerial);
	if (m_DeviceWifiAddress)		free(m_DeviceWifiAddress);
	if (m_DeviceUniqueDeviceId)		free(m_DeviceUniqueDeviceId);
	if (var_0xa4)					free(var_0xa4);
	if (m_DeviceBuildVersion)		free(m_DeviceBuildVersion);
	if (var_0xac)					free(var_0xac);
	if (var_0xb0)					free(var_0xb0);
	if (m_DeviceID && g_pDllsWrapper)	g_pDllsWrapper->CFRelease(m_DeviceID);
	//if (g_pDllsWrapper)				delete g_pDllsWrapper;

	//added by juj.
	SAFE_DELETE(contacts);
	SAFE_DELETE(notes);
	SAFE_DELETE(calendar);
	SAFE_DELETE(sms);
	SAFE_DELETE(callhis);
	SAFE_DELETE(musics);
	SAFE_DELETE(videos);
	SAFE_DELETE(voicememos);
	SAFE_DELETE(photos);
	SAFE_DELETE(playlists);

	SAFE_DELETE(m_pRItdbManager);
	SAFE_DELETE(m_pItdbManagerByML);

	SAFE_FREE(m_DeviceHardwareModel);
	SAFE_FREE(m_DeviceColor);
	SAFE_FREE(m_DeviceRegionInfo);
	SAFE_FREE(m_DeviceCpuArchitecture);
	SAFE_FREE(m_DeviceBluetoothAddress);
	SAFE_FREE(m_DeviceFirmwareVersion1);
	SAFE_FREE(m_DeviceActivationState);
	SAFE_FREE(m_DeviceMLBSerialNumber);
	SAFE_FREE(m_DeviceTimeZone);	
	SAFE_FREE(m_DeviceKeyBoard);
	SAFE_FREE(m_ExtractRandomFolderPath);

	SAFE_FREE(m_ProtocolVersion);
	SAFE_FREE(m_DeviceSimStatus);
	SAFE_FREE(m_DeviceSupportedDeviceFamilies);
	SAFE_FREE(m_DeviceSDIOProductInfo);
	SAFE_FREE(m_UniqueChipID);

	SAFE_FREE(m_PhoneNumber);
	
	SAFE_FREE(m_IMEI);					
	SAFE_FREE(m_ICCID);
	SAFE_FREE(m_IMSI);
	SAFE_FREE(m_MobileSubscriberCountryCode);
	SAFE_FREE(m_MobileSubscriberNetworkCode);

	SAFE_FREE(m_BaseBandVersion);
	SAFE_FREE(m_BaseBandBootloaderVersion);
	SAFE_FREE(m_BaseBandChipID);
	SAFE_FREE(m_BaseBandGoldCertID);

	SAFE_DELETE(m_pMediaDBMgr);
	SAFE_DELETE(m_pItdbManagerByML);
	SAFE_DELETE(m_pRItdbManager);

	FinishServiceAtc();
	FinishServiceMobileSync();
	FinishServiceInstallation();

	SAFE_DELETE(m_arrayPlistRecv);


	GdiplusShutdown(m_gdiplusToken);
}

bool CMobileDeviceWrapper::StartServiceMobileSync()
{
	if ( !m_sk_mobile )
		m_sk_mobile = StartServices(SYNC_SERVICE, NULL);

	if (m_sk_mobile)
	{
		//LeaveCriticalSection(&m_csSock);
		return true;
	}
	
	return false;
}

bool CMobileDeviceWrapper::FinishServiceMobileSync()
{
	KillSockThread();
	if ( m_sk_mobile )
	{
		closesocket(m_sk_mobile);
		m_sk_mobile = NULL;
	}

	//EnterCriticalSection(&m_csSock);
	return true;
}


bool CMobileDeviceWrapper::StartServiceInstallation()
{
	if (m_sk_installation == NULL)
		m_sk_installation = StartServices(IOS_INSTALLATION_PROXY, NULL);

	return (m_sk_installation != NULL);
}

bool CMobileDeviceWrapper::FinishServiceInstallation()
{
	KillSockThread();

	if (m_sk_installation)
	{
		closesocket(m_sk_installation);
		m_sk_installation = NULL;
	}
	return true;
}



bool CMobileDeviceWrapper::StartServiceSpringBoard()
{
	if (m_sk_springboard == NULL)
		m_sk_springboard = StartServices(IOS_SPRINGBOARD_PROXY, NULL);

	return (m_sk_springboard != NULL);
}

bool CMobileDeviceWrapper::FinishServiceSpringBoard()
{
	KillSockThread();

	if (m_sk_springboard)
	{
		closesocket(m_sk_springboard);
		m_sk_springboard = NULL;
	}
	return true;
}


bool CMobileDeviceWrapper::StartServiceAtc()
{
	if (m_sk_atc == NULL)
	{
// 		timeval tm;
// 		tm.tv_sec = 3;
// 		tm.tv_usec = 0;
		m_sk_atc = StartServices(ATC_SERVICE_NAME, NULL);
// 		setsockopt(m_sk_atc, SOL_SOCKET, SO_RCVTIMEO, (char*)&tm, sizeof(tm));
	}

	return (m_sk_atc != NULL);
}

bool CMobileDeviceWrapper::FinishServiceAtc()
{
	KillSockThread();

	if (m_sk_atc)
	{
		closesocket(m_sk_atc);
		m_sk_atc = NULL;
	}
	return true;
}

void CMobileDeviceWrapper::InitObjects()
{
	m_WorkPath = NULL;					
	m_TempFolderPath = NULL;	
	m_BackupFolderPath = NULL;			
	m_ExtractFolderPath = NULL;		
	m_ITunesBackupFolderPath = NULL;
	m_Msg = NULL;						
	m_ErrorMsg = NULL;					
	m_StatusText = NULL;				
	m_SubStatusText = NULL;					
	m_DeviceIDChar = NULL;				
	m_Lang = NULL;						
	m_DeviceModelDetail = NULL;		
	m_DeviceModel = NULL;				
	m_DeviceName = NULL;				
	m_DeviceClass = NULL;				
	m_DeviceModelNumber = NULL;		
	m_DevicePhoneNumber = NULL;		
	m_DeviceProductType = NULL;		
	m_DeviceFirmwareVersion = NULL;	
	m_DeviceSerial = NULL;				
	m_DeviceWifiAddress = NULL;		
	m_DeviceUniqueDeviceId = NULL;		
	var_0xa4 = NULL;					
	m_DeviceBuildVersion = NULL;		
	var_0xac = NULL;					
	var_0xb0 = NULL;					
	m_DeviceID = NULL;
	//g_pDllsWrapper = NULL;	

	m_ProtocolVersion = NULL;
	m_DeviceSimStatus = NULL;
	m_DeviceSupportedDeviceFamilies = NULL;
	m_DeviceSDIOProductInfo = NULL;
	m_UniqueChipID = NULL;

	m_PhoneNumber = NULL;
	m_IMEI = NULL;					
	m_ICCID = NULL;
	m_IMSI = NULL;
	m_MobileSubscriberCountryCode = NULL;
	m_MobileSubscriberNetworkCode = NULL;

	m_BaseBandVersion = NULL;
	m_BaseBandBootloaderVersion = NULL;
	m_BaseBandChipID = NULL;
	m_BaseBandGoldCertID = NULL;

	m_LibraryID = 0;
	m_GrappaCKey = 0;
}

bool CMobileDeviceWrapper::initIOSHelper()
{
	//backupDevice();
	return true;
}

bool CMobileDeviceWrapper::connectToDevice(bool connectAFC)
{
	bool bRet = true;

	if (m_Device == NULL)
		return false;

	setErrorCode(ERRCODE_NONE);
	//g_pDllsWrapper->AMDeviceDisconnect(m_Device);
	if (g_pDllsWrapper->AMDeviceConnect(m_Device))
	{
		setErrorCode(ERRCODE_NUM2);
	}
	else
	{
		//if (g_pDllsWrapper->AMDeviceConnect(m_Device))
		//	return false;

		if (!g_pDllsWrapper->AMDeviceIsPaired(m_Device))
		{
			g_pDllsWrapper->AMDevicePair(m_Device);
			if (!g_pDllsWrapper->AMDeviceIsPaired(m_Device))	//rjw
				setErrorCode(ERRCODE_NUM3);
		}
		
		if (ERRCODE_NONE == getErrorCode() && g_pDllsWrapper->AMDeviceValidatePairing(m_Device))
		{
			g_pDllsWrapper->AMDevicePair(m_Device);
			if (g_pDllsWrapper->AMDeviceValidatePairing(m_Device))
				setErrorCode(ERRCODE_NUM4);
		}

		if (ERRCODE_NONE == getErrorCode())
		if ( !g_pDllsWrapper->AMDeviceValidatePairing(m_Device) )
		{
			if (g_pDllsWrapper->AMDeviceStartSession(m_Device))
			{
				setErrorCode(ERRCODE_NUM5);
			}
			else
			{
				g_pDllsWrapper->AMDeviceStopSession(m_Device);
				setDeviceProductVersion();

				//if ( 1 )//  m_DeviceMajorVersion <= DEVICE_VERSION_6)
				if ( m_DeviceMajorVersion <= DEVICE_VERSION_7)
				{
					m_DeviceID=g_pDllsWrapper->AMDeviceCopyDeviceIdentifier(m_Device);
					g_pDllsWrapper->CFStringGetCString(m_DeviceID, m_DeviceIDChar, 100, 0x8000100);


					setDeviceProperties();


					if (!m_Handle)
					{
						g_pDllsWrapper->AMDeviceStartSession(m_Device);
						g_pDllsWrapper->AMDeviceSecureStartService(m_Device, 
							g_pDllsWrapper->__CFStringMakeConstantString(IOS_SERVICE_NOTIFIC_PROXY), NULL, &m_Handle);
						g_pDllsWrapper->AMDeviceStopSession(m_Device);
						if (m_Handle)
						{
							g_pDllsWrapper->AMDSecureObserveNotification(m_Handle, 
								g_pDllsWrapper->__CFStringMakeConstantString(AMD_NOTIFY_NAME));

							if (m_ServiceNotificationCallback)
								g_pDllsWrapper->AMDSecureListenForNotifications(m_Handle, 
									m_ServiceNotificationCallback, NULL);
						}
					}
					if (connectAFC)
					{	
						if (!connectToAFC())
						{
							setErrorCode(ERRCODE_NUM7);
						}
						else
						{
							setDeviceModel();
							if (!isConnected())
								setConnected(true);
						}
					}
				}
				else
				{
					//strcpy_s(str, MAX_STR, "Connection failed : iPhone OS /iOS (");
					//strcat_s(str, MAX_STR, m_DeviceFirmwareVersion);
					//strcat_s(str, MAX_STR, ") not supported.");
					setErrorCode(ERRCODE_NUM6);
				}
			}
		}
	}

	g_pDllsWrapper->Load_iTunesDll();

	
	return (ERRCODE_NONE == getErrorCode()) ? true : false;
}

void CMobileDeviceWrapper::InstallationProxyService()
{
	HSOCKET sock = StartServices(IOS_INSTALLATION_PROXY, NULL);
	if ( !sock )	return;

	plist_t pList = NULL;
	MakePlist_CommandBrowserOption(&pList);

	SendMsgMobile(sock, pList, 1);
	plist_safe_free(pList);

	for ( int i = 0; i < 2; i++){
		RecvMsgMobile(sock, &pList, true);
		plist_safe_free(pList);
	}
// 	RecvMsgMobile(sock, &pList, true);
// 	plist_safe_free(pList);

	closesocket(sock);
}

bool CMobileDeviceWrapper::MakePlist_CommandBrowserOption(plist_t *pl)
{
	*pl = plist_new_dict();
	plist_t pDict_ClientOptions = plist_new_dict();

	plist_dict_insert_item(*pl, "Command", plist_new_string("Browse"));
	plist_dict_insert_item(*pl, "ClientOptions", pDict_ClientOptions);
	plist_dict_insert_item(pDict_ClientOptions, "ApplicationType", plist_new_string("User"));
	return true;
}

void CMobileDeviceWrapper::disconnectFromDevice(bool sendNotification)
{
	if (isConnected())
	{
		if (isConnectedToAFC())
		{
			g_pDllsWrapper->AFCConnectionClose(m_AfcConnection);
			setConnectedToAFC(false);
		}

		closeSyncConn();
		g_pDllsWrapper->AMDeviceDisconnect(m_Device);
		g_pDllsWrapper->AMDeviceRelease(m_Device);
		m_bJailBroken = false;
		m_bBackupRefresh = false;
		m_Device = NULL;
	}

	if (sendNotification)
		setConnected(false);
}

bool CMobileDeviceWrapper::connectToAFC()
{
	bool bRet = true;

	if (isConnectedToAFC())
		return true;

	var_0x44 = NULL;
	m_bJailBroken = false;

	if (g_pDllsWrapper->AMDeviceStartSession(m_Device))
	{
		connectToDevice(false);
		g_pDllsWrapper->AMDeviceStartSession(m_Device);
	}

	if (!m_bConnectedUserMobile)
	{
		__CFString *aa = g_pDllsWrapper->__CFStringMakeConstantString(AFC_SERVICE2_NAME);
		var_0x44 = (void*)StartServices(AFC_SERVICE2_NAME, NULL);
		if (!var_0x44)
		{
			var_0x44 = (void*)StartServices(AFC_SERVICE_NAME, NULL);
			if (!var_0x44)
			{
				setErrorCode(ERRCODE_NUM8);
				bRet =false;
			}
			else
			{
				var_0x38 = true;
				var_0x39 = false;
			}
		}
		else
		{
			var_0x44 = (void*)StartServices(AFC_SERVICE_NAME, NULL);
			m_bJailBroken = true;
			var_0x38 = false;
			var_0x39 = true;
		}
	}
	else
	{
		if (!g_pDllsWrapper->AMDeviceStartService(m_Device, 
			g_pDllsWrapper->__CFStringMakeConstantString(AFC_SERVICE2_NAME), &var_0x44))
			m_bJailBroken = true;
		else if (g_pDllsWrapper->AMDeviceStartService(m_Device, 
			g_pDllsWrapper->__CFStringMakeConstantString(AFC_SERVICE_NAME), &var_0x44))
		{
			setErrorCode(ERRCODE_NUM8);
			bRet = false;
		}
		else
		{
			var_0x38 = true;
			var_0x39 = false;
		}
	}

	if (bRet)
	{
		g_pDllsWrapper->AMDeviceStopSession(m_Device);
		if (g_pDllsWrapper->AFCConnectionOpen(var_0x44, 0, &m_AfcConnection))
		{
			setErrorCode(ERRCODE_NUM9);
			bRet = false;
		}
		else
			setConnectedToAFC(true);
	}
	
	return bRet;
}

bool CMobileDeviceWrapper::subscribeToNotifications(void(*deviceNotificationCallback)(am_device_notification_callback_info*, int))
{
	am_device_notification* device_notification = NULL;
	if ((g_pDllsWrapper->AMDeviceNotificationSubscribe)
		(deviceNotificationCallback, 0, 0, 0, &device_notification) == NULL)
		return TRUE;
	
	setErrorCode(ERRCODE_NUM1);
	return FALSE;
}

void CMobileDeviceWrapper::setServiceNotificationCallback(void	(*serviceNotificationCallback)(__CFString*, void*))
{
	if (serviceNotificationCallback)
		m_ServiceNotificationCallback = serviceNotificationCallback;
}

void CMobileDeviceWrapper::setErrorCode(int err_code)
{
	m_ErrorCode = err_code;
}

void CMobileDeviceWrapper::setErrorMessage(char* str)
{
	safe_strcpy(m_ErrorMsg, str);
}

char* CMobileDeviceWrapper::getDeviceClass(void)
{
	return m_DeviceClass;
}

char* CMobileDeviceWrapper::getDeviceModel(void)
{
	return m_DeviceModel;
}

char* CMobileDeviceWrapper::getDeviceModelDetail(void)
{
	return m_DeviceModelDetail;
}

char* CMobileDeviceWrapper::getDeviceName(void)
{
	return m_DeviceName;
}

char* CMobileDeviceWrapper::getDeviceSerial(void)
{
	return m_DeviceSerial;	
}


int CMobileDeviceWrapper::getErrorCode(void)
{
	return m_ErrorCode;
}


char* CMobileDeviceWrapper::getErrorMessage(void)
{
	return m_ErrorMsg;
}

char* CMobileDeviceWrapper::getFirmwareVersion(void)
{
	return m_DeviceFirmwareVersion;
}


char* CMobileDeviceWrapper::getProductVersion(void)
{
	return m_DeviceFirmwareVersion;
}


char* CMobileDeviceWrapper::getProductType(void)
{
	return m_DeviceProductType;
}

int CMobileDeviceWrapper::getProductMajorVersion(void)
{
	return m_DeviceMajorVersion != 0 ? m_DeviceMajorVersion : -1;
}


void CMobileDeviceWrapper::setDeviceProperties(void)
{
	g_pDllsWrapper->AMDeviceStartSession(m_Device);
	
	//AllFindService();

	setDeviceProperty(DEVICE_NAME_PROP, &m_DeviceName);
	setDeviceProperty(DEVICE_CLASS_PROP, &m_DeviceClass);
	setDeviceProperty(MODEL_NUM_PROP, &m_DeviceModelNumber);
	setDeviceProperty(PHONE_NUM_PROP, &m_DevicePhoneNumber);
	setDeviceProperty(PRODUCT_TYPE_PROP, &m_DeviceProductType);
	setDeviceProperty(BUILD_VER_PROP, &m_DeviceBuildVersion);
	setDeviceProperty(WIFI_ADDR_PROP, &m_DeviceWifiAddress);
	setDeviceProperty(UNI_DEVID_PROP, &m_DeviceUniqueDeviceId);
	setDeviceProperty(SN_PROP, &m_DeviceSerial);
	
	if ( m_DeviceMajorVersion >= DEVICE_VERSION_7 && strstr(m_DeviceClass, "iPhone") )
		m_bExistVoiceMemo = true;

	SAFE_FREE(m_UniqueChipID);
	m_UniqueChipID = new char[20];
	_i64toa( getInt64FromCFString(getCFValue("UniqueChipID", NULL)), m_UniqueChipID, 10);
	
	//---------------------  Device Information  ---------------------
	//Battery
	m_nBatteryCurrentCapacity	= getIntegerFromCFString(getCFValue("BatteryCurrentCapacity","com.apple.mobile.battery"));	
	m_bBatteryIsCharging		= getBooleanFromCFString(getCFValue("BatteryIsCharging","com.apple.mobile.battery"));
	//---------------------- Capacity Information -----------------------
	m_TotalSystemCapacity		= getIntegerFromCFString(getCFValue("TotalSystemCapacity","com.apple.disk_usage"));
	m_TotalSystemAvaiable		= getIntegerFromCFString(getCFValue("TotalSystemAvailable","com.apple.disk_usage"));
	
	// --------------------- System Information ----------------------
	//Model
	m_DeviceHardwareModel		= getStringFromCFString(getCFValue("HardwareModel",NULL));
	m_DeviceColor				= getStringFromCFString(getCFValue("DeviceColor",NULL));	
	m_DeviceRegionInfo			= getStringFromCFString(getCFValue("RegionInfo",NULL));
	m_DeviceCpuArchitecture		= getStringFromCFString(getCFValue("CPUArchitecture",NULL));
	m_DeviceBluetoothAddress	= getStringFromCFString(getCFValue("BluetoothAddress",NULL));
	m_DeviceFirmwareVersion1	= getStringFromCFString(getCFValue("FirmwareVersion",NULL));
	m_DeviceActivationState		= getStringFromCFString(getCFValue("ActivationState",NULL));
	m_DeviceMLBSerialNumber		= getStringFromCFString(getCFValue("MLBSerialNumber", NULL));
	m_bPasswordProtected		= getBooleanFromCFString(getCFValue("PasswordProtected", NULL));
	m_bProductionSOC			= getBooleanFromCFString(getCFValue("MLBSerialNumber", NULL));
	m_DeviceTimeZone			= getStringFromCFString(getCFValue("TimeZone", NULL) );
	//m_DeviceKeyBoard			= getStringFromCFString(getCFValue("Keyboard","com.apple.international"));


	m_bActivationStateAcknowlegded = getBooleanFromCFString(getCFValue("ActivationStateAcknowledged", NULL));
	m_bProductionSOC = getBooleanFromCFString(getCFValue("ProductionSOC", NULL));
	m_ProtocolVersion = getStringFromCFString(getCFValue("ProtocolVersion",NULL));
	m_DeviceSDIOProductInfo = getStringFromCFString(getCFValue("SDIOProductInfo", NULL));
	m_DeviceSimStatus = getStringFromCFString(getCFValue("SIMStatus",NULL));
	m_DeviceSupportedDeviceFamilies = getNumArrayFromCFString(getCFValue("SupportedDeviceFamilies", NULL));
	
	m_bUses24HourClock =  getBooleanFromCFString(getCFValue("Uses24HourClock", NULL));	
	m_biTunesHasConnected = getBooleanFromCFString(getCFValue("iTunesHasConnected", NULL));

	
	m_PhoneNumber = getStringFromCFString(getCFValue("PhoneNumber", NULL));
	m_IMEI =  getStringFromCFString(getCFValue("InternationalMobileEquipmentIdentity", NULL));
	m_ICCID = getStringFromCFString(getCFValue("IntegratedCircuitCardIdentity", NULL));;
	m_IMSI =  getStringFromCFString(getCFValue("InternationalMobileSubscriberIdentity", NULL));
	m_MobileSubscriberCountryCode =  getStringFromCFString(getCFValue("MobileSubscriberCountryCode", NULL));
	m_MobileSubscriberNetworkCode = getStringFromCFString(getCFValue("MobileSubscriberNetworkCode", NULL));

	m_BaseBandVersion =  getStringFromCFString(getCFValue("BasebandVersion", NULL));
	m_BaseBandBootloaderVersion = getStringFromCFString(getCFValue("BasebandBootloaderVersion", NULL));
	m_BaseBandChipID =  getStringFromCFString(getCFValue("BasebandChipId", NULL));
	m_BaseBandGoldCertID = getStringFromCFString(getCFValue("BasebandGoldCertId", NULL));

	g_pDllsWrapper->AMDeviceStopSession(m_Device);
}

void CMobileDeviceWrapper::setDeviceProperty(char *key, char **value)
{
	SAFE_FREE(*value);

	if ( !readStringValue(key, value))
	{
		*value = NULL;
	}
}

bool CMobileDeviceWrapper::readStringValue(char* key, char** value)
{
	bool ret_flag;
	int value_len, value_len_1;
	__CFDictionary *value_str;
	__CFString  *key_str;
	
	key_str = g_pDllsWrapper->CFStringCreateWithCString(0, key, 0x8000100);
	if (key_str)
	{
		value_str = (__CFDictionary*)g_pDllsWrapper->AMDeviceCopyValue(m_Device, 0, key_str);
		g_pDllsWrapper->CFRelease(key_str);
		if (value_str)
		{
			value_len = g_pDllsWrapper->CFStringGetMaximumSizeForEncoding(
				g_pDllsWrapper->CFStringGetLength(value_str), 0x8000100);
			value_len_1 = value_len + 1;
			*value = (char *)malloc(value_len_1);

			if (g_pDllsWrapper->CFStringGetCString((__CFStringRef)value_str, *value, value_len_1, 0x8000100))
			{
				ret_flag = true;
			}
			else
			{
				free(value);
				*value = NULL;
				ret_flag = false;
			}
		}
		else
		{
			*value = NULL;
			ret_flag = false;
		}
	}
	else
	{
		ret_flag = false;
	}
	return ret_flag;
}

bool CMobileDeviceWrapper::isConnected(void)
{	
	return m_bConnected;	
}

void CMobileDeviceWrapper::setDeviceProductVersion(void)
{
	char product_version[3];
	if (m_DeviceFirmwareVersion)
	{
		free(m_DeviceFirmwareVersion);
		m_DeviceFirmwareVersion = NULL;
	}
	if ( readStringValue(PRODUCT_VER_PROP, &m_DeviceFirmwareVersion))
	{
		product_version[0] = 0;
		product_version[1] = 0;
		product_version[2] = 0;
		memcpy(product_version, m_DeviceFirmwareVersion, 2);
		m_DeviceMajorVersion = atoi(product_version);
	}
	else
	{
		m_DeviceFirmwareVersion = NULL;
		m_DeviceMajorVersion =  0;
	}
}
void CMobileDeviceWrapper::setDeviceModel()
{
	AFCDictionaryRef info;
	char *val, *key;


	SAFE_FREE(m_DeviceModelDetail);
	SAFE_FREE(m_DeviceModel);

	if (!m_AfcConnection)
		return;

	if (g_pDllsWrapper->AFCDeviceInfoOpen(m_AfcConnection, &info))
		return;

	while(true)
	{
		g_pDllsWrapper->AFCKeyValueRead(info, &key, &val);

		if (!key || !val)
			break;
		
		if (!safe_strcmp(key, AFC_MODEL_KEY))
		{
			m_DeviceModelDetail = _strdup(val);

			for ( int i = 0; i <DEVKIND_COUNT; i++)
			{
				if ( !safe_strcmp(devlists[i].physicalname, m_DeviceModelDetail))
				{
					g_pDllsWrapper->AFCKeyValueClose(info);
					m_DeviceModel = _strdup(devlists[i].displayname);
					m_dwDeviceModelNo = devlists[i].devtype;

					if (strstr(m_DeviceModel, "4"))
						m_updateWaitTime = IPHONE4_UPDATE_WAIT_TIME;
					else if (strstr(m_DeviceModel, "5"))
						m_updateWaitTime = IPHONE5_UPDATE_WAIT_TIME;
					else if (strstr(m_DeviceModel, "iPad mini"))
						m_updateWaitTime = IPAD_MINI_UPDATE_WAIT_TIME;
					else
						m_updateWaitTime = IDEVICE_UPDATE_WAIT_TIME;
					break;
				}
			}

			break;
		}
	}
	

	
}

void CMobileDeviceWrapper::setConnected(bool connected)
{
	m_bConnected = connected;
	if (m_bConnected == false)
	{
		SAFE_FREE(m_DeviceFirmwareVersion);
		SAFE_FREE(var_0xa4);
		SAFE_FREE(m_DeviceBuildVersion);
		SAFE_FREE(var_0xac);
		SAFE_FREE(m_DeviceSerial);
		SAFE_FREE(var_0xb0);

		showMessage(DEVICE_DISCONNECTED_STR);
	}
	else
	{
		showMessage(DEVICE_CONNECTED_STR);
	}
}

bool CMobileDeviceWrapper::isConnectedToAFC(void)
{
	return m_bConnectedAFC;
}
void CMobileDeviceWrapper::setConnectedToAFC(bool connected)
{
	m_bConnectedAFC = connected;
	
	if (!connected)
		m_AfcConnection = NULL;
}

bool CMobileDeviceWrapper::directoryFileList(char *path, char **list, int *length)
{
	int numItems;
	char *dirent;
	AFCDirectoryRef dir;
	if (!isConnected())
		return false;

	numItems = countItemsInDirectory(path);
	if (numItems == -1)
		return false;

	
	if (g_pDllsWrapper->AFCDirectoryOpen(m_AfcConnection, path, &dir))
	{
		return false;
	}
	else
	{
		*list = (char *)malloc(numItems * MAX_FNAME);
		numItems = 0;
		while(true)
		{
			g_pDllsWrapper->AFCDirectoryRead(m_AfcConnection, dir, &dirent);
			
			if (!dirent)
				break;

			strcpy_s(*list + numItems * MAX_FNAME, MAX_FNAME, dirent);
			numItems ++;
		}
		*length = numItems;
	}

	return true;
}

bool CMobileDeviceWrapper::isDirectory(char *path)
{
	AFCDictionaryRef dict;
	char *val;
	char *key;
	bool bRet;
	if (!isConnected())
		return false;

	if (g_pDllsWrapper->AFCFileInfoOpen(m_AfcConnection, path, &dict))
		return false;

	while(true)
	{
		g_pDllsWrapper->AFCKeyValueRead(dict, &key, &val);
		if (key && val)
		{
			if (!safe_strcmp(val, "S_IFDIR"))
			{
				g_pDllsWrapper->AFCKeyValueClose(dict);
				bRet = true;
				break;
			}
		}
		else
		{
			bRet = false;
			break;
		}
	}
	return bRet;
}

int CMobileDeviceWrapper::countItemsInDirectory(char *path)
{
	int retVal, numItems;
	AFCDirectoryRef v2;
	char *v3;

	retVal = -1;
	if (isConnected())
	{
		if (m_AfcConnection)
		{
			if (!g_pDllsWrapper->AFCDirectoryOpen(m_AfcConnection, path, &v2))
			{
				numItems = 0;
				v3 = 0;
				while(true)
				{
					g_pDllsWrapper->AFCDirectoryRead(m_AfcConnection, v2, &v3);
					if (v3)
						numItems ++;
					else
						break;
				}
				g_pDllsWrapper->AFCDirectoryClose(m_AfcConnection, v2);
				retVal = numItems;
			}
		}
	}
	
	return retVal;
}


bool CMobileDeviceWrapper::fileExists(char *path)
{
	bool bIsFile = false;
	AFCDictionaryRef v1;
	if (isConnected())
	{
		if (!isDirectory(path))
		{
			if (!g_pDllsWrapper->AFCFileInfoOpen(m_AfcConnection, path, &v1))
			{
				bIsFile = true;
			}
		}
	}

	return bIsFile;
}

char* CMobileDeviceWrapper::getFilenameFromPath(char *path, char seperator)
{
	return getLastTokenFromPath(path, seperator);
}

char* CMobileDeviceWrapper::getLastTokenFromPath(char *path, char seperator)
{
	char *s = strrchr(path, seperator);
	if (s == NULL)
		return path;
	else
		return s + 1;
}

bool CMobileDeviceWrapper::copyLocalFile(char *srcPath, char *destPath)
{
	if (CopyFileA(srcPath, destPath, false))
		return true;
	else
		return false;	
}


bool CMobileDeviceWrapper::convertUTF8ToUnicode(char *src, char *dest, int nBufSz)
{
	int numRequireBytes = 0;
	int numWrittenBytes = 0;
	bool bRet = false;

	if (src)
	{
		numRequireBytes = MultiByteToWideChar(CP_UTF8, 0, src, -1, 0, 0);
		if (nBufSz >= numRequireBytes * 2 + 1)
		{
			numWrittenBytes = MultiByteToWideChar(CP_UTF8, 0, src, -1, (LPWSTR)dest, numRequireBytes);
			if (numWrittenBytes > 0)
				bRet = true;
		}
	}

	return bRet;
}

bool CMobileDeviceWrapper::convertUnicodeToUTF8(char * src, char *dest, int sizeBuffer)
{
	int requiredBufLen;
	int numWrittenBytes = 0;
	bool bRet = false;

	if (src)
	{
		requiredBufLen = WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)src, -1, 0, 0, 0, 0);
		requiredBufLen ++;

		if (sizeBuffer >= requiredBufLen)
		{
			numWrittenBytes = WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)src, -1, dest, requiredBufLen, 0, 0);
			if (numWrittenBytes > 0)
				bRet = true;
		}
	}

	return bRet;
}

UINT64 CMobileDeviceWrapper::getFSTotalBytes()
{
	UINT64 numBytes = 0;
	AFCDictionaryRef device_info;
	char *val, *key;
	UINT64 v4;
	v4 = 0;
	if (m_AfcConnection)
	{
		if (!g_pDllsWrapper->AFCDeviceInfoOpen( m_AfcConnection, &device_info))
		{
			while(true)
			{
				g_pDllsWrapper->AFCKeyValueRead(device_info, &key, &val);
				if (key && val)
				{
					if (safe_strcmp(key, AFC_TOTALBYTES_KEY)==0)
					{
						sscanf_s(val, "%llu", &v4);
						numBytes = v4;
						break;
					}
				}
				else
				{
					break;
				}
			}
			g_pDllsWrapper->AFCKeyValueClose(device_info);
		}
	}

	return numBytes;
}

void CMobileDeviceWrapper::startSynchInProgress(bool force)
{
}

void CMobileDeviceWrapper::stopSynchInProgress(bool force)
{
}

UINT64 CMobileDeviceWrapper::getFSFreeBytes()
{
	UINT64 numBytes = 0;
	AFCDictionaryRef device_info;
	char *val, *key;
	UINT64 v4;
	v4 = 0;
	if (m_AfcConnection)
	{
		if (!g_pDllsWrapper->AFCDeviceInfoOpen( m_AfcConnection, &device_info))
		{
			while(true)
			{
				g_pDllsWrapper->AFCKeyValueRead(device_info, &key, &val);
				if (key && val)
				{
					if (safe_strcmp(key, AFC_FREEBYTES_KEY)==0)
					{
						sscanf_s(val, "%llu", &v4);
						numBytes = v4;
						break;
					}
				}
				else
				{
					break;
				}
			}
			g_pDllsWrapper->AFCKeyValueClose(device_info);
		}
	}

	return numBytes;
}

bool CMobileDeviceWrapper::isLocalDirectory(char *path)
{
	bool retFlag;
	char my_path[MAX_STR] = {0};
	struct _stat64 file_stat;
	if (!convertUTF8ToUnicode(path, my_path, sizeof(my_path)))
	{
		setErrorCode(ERRCODE_NUM13);
		retFlag = false;
	}
	else
	{
		if (_wstat64((wchar_t*)my_path, &file_stat) < 0)
		{
			retFlag = false;
		}
		else if ((file_stat.st_mode & 0xF000) == _S_IFDIR)
		{
			retFlag = true;
		}
		else
		{
			retFlag = false;
		}
	}

	return retFlag;
}

UINT64 CMobileDeviceWrapper::getLocalSize(char* path)
{
	UINT64 size = 0;
	char my_path[MAX_STR];
	struct _stat64 file_stat;
	if (!isLocalDirectory(path))
	{
		if (!convertUTF8ToUnicode(path, my_path, sizeof(my_path)))
		{
			setErrorCode(ERRCODE_NUM13);
		}
		else
		{
			if (_wstat64((WCHAR*)my_path, &file_stat)<0)
			{
				setErrorCode(ERRCODE_NUM13);
			}
			size = (UINT64)(file_stat.st_size);
		}
	}
	else
		size = getLocalFolderSize(path);

	return size;
}

UINT64 CMobileDeviceWrapper::getLocalItemsSize(char **itemsPaths, int length)
{
	int i = 0;
	UINT64 size = 0;
	
	while(i < length)
	{
		size += getLocalSize(itemsPaths[i * 4]);
		i ++;
	}
	return size;
}

int CMobileDeviceWrapper::getType(char* path)
{
	AFCDictionaryRef info;
	char *val, *key;
	int retVal = FILE_TYPE_NONE;
	if (isConnected())
	{
		if (!g_pDllsWrapper->AFCFileInfoOpen(m_AfcConnection, path, &info))
		{
			while(true)
			{
				g_pDllsWrapper->AFCKeyValueRead(info, &key, &val);

				if (!key)
				{
					break;
				}
				else
				{
					if (val)
					{
						if (!safe_strcmp(val, "S_IFDIR"))
						{
							retVal = FILE_TYPE_DIR;
							break;
						}
						else if (!safe_strcmp(val, "S_IFLNK"))
						{
							retVal = FILE_TYPE_LINK;
							break;
						}
					}
					else
					{
						break;
					}
				}
			}
			g_pDllsWrapper->AFCKeyValueClose(info);
		}
	}

	return retVal;
}

bool CMobileDeviceWrapper::createDirectory(char *dir)
{
	if (isConnected())
	{
		if (!g_pDllsWrapper->AFCDirectoryCreate(m_AfcConnection, dir))
			return true;
		else
		{
			setErrorCode(ERRCODE_NUM16);
			return false;
		}
	}
	else
	{
		setErrorCode(0x274);
		return false;
	}
}

bool CMobileDeviceWrapper::removePathContent(char *path)
{
	if (isConnected())
	{
		if (removePathRecursive(path, false))
		{
			return true;
		}
		else
		{
			setErrorCode(ERRCODE_NUM16);
			return false;
		}
	}
	else
	{
		setErrorCode(0x276);
		return false;
	}
}

bool CMobileDeviceWrapper::removePath(char *path)
{
	if (isConnected())
	{
		if (removePathRecursive(path, true))
		{
			return true;
		}
		else
		{
			setErrorCode(ERRCODE_NUM16);
			return false;
		}
	}
	else
	{
		setErrorCode(0x276);
		return false;
	}
}

bool CMobileDeviceWrapper::removeItems(char **itemsPaths, int length)
{
	int i, k;
	strcpy_s(m_StatusText, MAX_STR, "global-381");
	strcpy_s(m_SubStatusText, MAX_STR, "global-382");
	for(i = 0; i < length; i ++)
	{
		sprintf_s(m_StatusText, MAX_STR, "Initializing %d of %d items.", i + 1, length);
		if (removePath(itemsPaths[i * 4]))
		{
			k = (int)(100 - (double)(length - i - 1)/((double)length / 100));
			setActionStatus(k);
		}
		else
		{
			return false;
		}
	}
	return true;
}

bool CMobileDeviceWrapper::renamePath(char *oldpath, char *newpath)
{
	if (isConnected())
	{
		if (!g_pDllsWrapper->AFCRenamePath(m_AfcConnection, oldpath, newpath))
		{
			return false;
		}
		else
		{
			setErrorCode(ERRCODE_NUM15);
			return false;
		}
	}
	else
	{
		setErrorCode(0x278);
		return false;
	}
}

bool CMobileDeviceWrapper::renameItems(char **itemsOldPaths, char **itemsNewPaths, int length)
{
	int i, k;
	strcpy_s(m_StatusText, MAX_STR, "global-388");//00 80 00
	strcpy_s(m_SubStatusText, MAX_STR, "global-389");	//bbc56~?			00 00
	for(i = 0; i < length; i ++)
	{
		sprintf_s(m_StatusText, MAX_STR, "Renaming %d of %d items", i+1, length);
		if (renamePath(itemsOldPaths[i * 4], itemsNewPaths[i * 4]))
		{
			k = (int)(100 - (double)(length - i - 1)/((double)length / 100));
			setActionStatus(k);
		}
		else
		{
			return false;
		}
	}
	return true;
}

bool CMobileDeviceWrapper::removePathRecursive(char *path, bool flag)
{
	int i;
	char *str;
	AFCDirectoryRef info;
	bool bRet = true;
	char my_path[MAX_STR];
	if (isDirectory(path))
	{
		if (!g_pDllsWrapper->AFCDirectoryOpen(m_AfcConnection, path, &info))
		{
			str = NULL;
			i = safe_strlen(path);
			memset(my_path, 0, MAX_STR);
			strcpy_s(my_path, MAX_STR, path);

			if (my_path[i-1] != '/')
			{
				strcat_s(my_path, "/");
				i ++;
			}

			while(true)
			{
				g_pDllsWrapper->AFCDirectoryRead(m_AfcConnection, info, &str);
				if (str)
				{
					if (safe_strcmp(str, ".") && safe_strcmp(str, ".."))
					{
						strcpy_s(my_path + i, MAX_STR - i, str);
						if (!removePathRecursive(my_path, true))
						{
							bRet = false;
							break;
						}
					}
				}
				else
				{
					break;
				}
			}
			g_pDllsWrapper->AFCDirectoryClose(m_AfcConnection, info);
		}
		else
		{
			bRet = false;
		}
	}
	if (bRet && flag)
	{
		if (g_pDllsWrapper->AFCRemovePath(m_AfcConnection, path))
			bRet = false;
	}
	

	return bRet;
}

void CMobileDeviceWrapper::closeSyncConn()
{
	if (m_Handle)
	{
		g_pDllsWrapper->AMDSecureShutdownNotificationProxy(m_Handle);
		m_Handle = NULL;
	}
	return;
}

void CMobileDeviceWrapper::setActionStatus(int percent)
{
	m_ActionStatus = percent;
}

bool CMobileDeviceWrapper::isConnectedAsUserMobile()
{
	return m_bConnectedUserMobile;
}

bool CMobileDeviceWrapper::hasVoiceMemos()
{
	if (!safe_strcmp(m_DeviceClass, "iPad 1"))
		return false;

	return true;
}

bool CMobileDeviceWrapper::hasMessages()
{
	if (m_DeviceMajorVersion < DEVICE_VERSION_5)
	{
		if (safe_strcmp(m_DeviceClass, "iPhone"))
			return false;

		return true;
	}
	else
	{
		return true;
	}
}

bool CMobileDeviceWrapper::isDeviceJailbroken()
{
	return m_bJailBroken;
}

bool CMobileDeviceWrapper::readNumberValue(char *key, char *value)
{
	__CFString *cf_key;
	__CFDictionary *cf_val;
	bool bRet = false;

	cf_key = g_pDllsWrapper->CFStringCreateWithCString(0, key, 0x100);
	if (cf_key)
	{
		cf_val = (__CFDictionary*)g_pDllsWrapper->AMDeviceCopyValue(m_Device, 0, cf_key);
		g_pDllsWrapper->CFRelease(cf_key);
		
		if (cf_val && g_pDllsWrapper->CFNumberGetValue(cf_val, 3, value))
		{
			if (g_pDllsWrapper->CFNumberGetValue(cf_val, 3, value))
				bRet = true;
		}
	}
	
	return bRet;
}

void CMobileDeviceWrapper::setCopyStatus()
{
	int v0;
	char v1[128] = {0}, v2[128] = {0};
	UINT64 v3;
	
	v0 = 0;
	if (m_RemainCopySize == 0)
	{
		v0 = 0;
	}
	else
	{
		if (m_TotalCopySize != 0)
		{
			v0 = (int)(100.0f -( float)m_RemainCopySize / ((float)m_TotalCopySize / 100.0f));
		}
	}
	v3 = m_TotalCopySize - m_RemainCopySize;
	convertBytesToHumanReadable(v3, v2, sizeof(v2));
	convertBytesToHumanReadable(0x18, v1, sizeof(v2));
	if (m_SubStatusText)
		sprintf_s(m_SubStatusText, MAX_STR, " - %s of %s", v2, v1);
	
	setActionStatus(v0);
}

void CMobileDeviceWrapper::setMessage(char* msg)
{
	SAFE_FREE(m_Msg);
	m_Msg = (char *)calloc(1, MAX_STR);
	strcpy_s(m_Msg, MAX_STR, msg);
}

char* CMobileDeviceWrapper::getMessage()
{
	char* str;
	if (safe_strlen(m_StatusText) <= 0)
	{
		if (safe_strlen(m_Msg) <= 0)
		{
			str = NULL;
		}
		else
		{
			str = m_Msg;
		}
	}
	else
	{
		strcpy_s(m_Msg, MAX_STR, m_StatusText);
		if (safe_strlen(m_SubStatusText) > 0)
		{
			strcat_s(m_Msg, MAX_STR, m_SubStatusText);
		}
		str = m_Msg;
	}

	return str;
}

char* CMobileDeviceWrapper::convertBytesToHumanReadable(UINT64 sizeBytes, char *sizeitem, int szlen)
{
	float v1, v2, v4;

	v1 = (float) ((double) sizeBytes / 1024);
	if ((double) v1 <= 1024.0)
	{
		if (sizeBytes <= 0 || (double) v1 > 1.0)
		{
			sprintf_s(sizeitem, szlen, "%.0f KB", (double) v1);
		}
		else
		{
			sprintf_s(sizeitem, szlen, "1 KB");
		}
	}
	else
	{
		v2 = (float) ((double) v1 / 1024.0);

		if ((double) v2 < 1024.0)
		{
			sprintf_s(sizeitem, szlen, "%.0f MB", (double) v2);
		}
		else
		{
			v4 = (float) ((double) v2 / 1024.0);
			sprintf_s(sizeitem, szlen, "%.1f GB", (double) v4);
		}
	}

	return sizeitem;
}

char* CMobileDeviceWrapper::readFile(char* filename, UINT64* filesize)
{
	_iobuf* file;
	char* buffer;
	char my_filename[MAX_STR] = {0};
	unsigned int i;
	char fname[MAX_WFNAME] = {0};

	if (filename && convertUTF8ToUnicode(filename, my_filename, sizeof(my_filename)))
	{
		 convertCStringToWString("rb", fname, sizeof(fname));
		file = (_iobuf*)_wfopen((WCHAR*)my_filename, (WCHAR*) fname);

		if (file)
		{
			fseek(file, 0, 2);//	int fseek( FILE* stream, long offset, int origin );//origin=2=>end of file
			*filesize = (INT64) ftell(file);//get current position
			rewind(file);	// Repositions the file pointer to the beginning of a file.
			buffer = (char *) malloc((unsigned int)(*filesize + 1));
			if (buffer)
			{
				i = fread(buffer, (unsigned int) *filesize, 1, file);
				if (i == 1)
				{
					*(buffer + (int) *filesize) = 0;
					SAFE_FCLOSE(file);
					return buffer;
				}
			}
			SAFE_FCLOSE(file);
		}
	}

	return NULL;
}

bool CMobileDeviceWrapper::localFileExists(char* path)
{
	_iobuf* v1 = NULL;

	if (path)
	{
		v1 = (_iobuf*)utf8_fopen(path, "r");
		if (v1)
		{
			SAFE_FCLOSE(v1);
			return true;
		}
	}

	return false;
}

void CMobileDeviceWrapper::displaySyncInProgressMessage(bool show)
{
	m_bShowSyncInProgressMessage = show;
}

bool CMobileDeviceWrapper::lockDevice()
{
	UINT64 k;
	m_LockRef = NULL;

	if (g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, "/com.apple.itunes.lock_sync", 2, &m_LockRef))
	{
		return false;
	}
	else
	{
		g_pDllsWrapper->AFCFileRefLock(m_AfcConnection, m_LockRef);
		g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, "/com.apple.itunes.syncing", 3, &k);
		g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, k);
		return true;
	}
}

void CMobileDeviceWrapper::unlockDevice()
{
	g_pDllsWrapper->AFCRemovePath(m_AfcConnection, "/com.apple.itunes.syncing");
	g_pDllsWrapper->AFCFileRefUnlock(m_AfcConnection, m_LockRef);
	g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, m_LockRef);

	return;
}

void CMobileDeviceWrapper::showMessage(char* msg)
{
}

bool CMobileDeviceWrapper::backupDevice()
{
	
	wchar_t *v1 = NULL;
	char v3[MAX_STR];
	char str[MAX_STR] = {0};
	size_t length;
	char buf[MAX_WFNAME] = {0};

	if (lockDevice())
	{
		convertCStringToWString("COMMONPROGRAMFILES(x86)", buf, sizeof(buf));
		_wdupenv_s(&v1, &length, (WCHAR*) buf);
		if (!v1)
		{
			buf[0] = 0;
			convertCStringToWString("COMMONPROGRAMFILES", buf, sizeof(buf));
			_wdupenv_s(&v1, &length, (WCHAR*) buf);
		}

		if (convertUnicodeToUTF8((char *)v1, v3, sizeof(v3)))
		{
			strcpy_s(str, sizeof(str)-1, v3);
			strcat_s(str, sizeof(str)-1, "\\Apple\\Mobile Device Support\\AppleMobileBackup.exe --backup --target ");
			if (m_DeviceIDChar)
				strcat_s(str, sizeof(str)-1, m_DeviceIDChar);
			
			if (!runCommand(str, 0))
			{
				setErrorCode(8);
				setErrorMessage("IOSHelper is not able to get data from the device. Make sure you are not syncing with iTunes at the same time or try to restart both your device and your computer.");
				unlockDevice();
				return false;
			}
			else
			{
				m_bBackupRefresh = true;
				unlockDevice();
				return true;
			}
		}
		else
		{
			unlockDevice();
			setErrorMessage("backupDevice: error converting common program files to UTF8.");
			return false;
		}
	}
	//return true;
	else
	{
		setErrorCode(8);
		setErrorMessage("IOSHelper is not able to get data from the device. Make sure you are not syncing with iTunes at the same time or try to restart both your device and your computer.");
		return false;
	}
	/*
	if (isLocalDirectory(m_TempFolderPath))
		removeLocalPathRecursively(m_TempFolderPath);
	_mkdir(m_TempFolderPath);
	_mkdir(m_ExtractFolderPath);

	//this->SetOperateContent(CONTENT_INFORMATION);
	int sockhandle = this->getValidSocket();
	if(sockhandle==0)
	{
		return false;
	}


	return getInfoFile(sockhandle);
	*/
}

bool CMobileDeviceWrapper::restoreFromBackup(char* sourceDeviceID)
{
	wchar_t *commonDirUnicode;
	char commonDirUTF[MAX_STR];
	char str[MAX_STR] = {0}, buf[MAX_WFNAME] = {0};
	size_t length;

    if (lockDevice())
    {
		convertCStringToWString("COMMONPROGRAMFILES(x86)", buf, sizeof(buf));
	    _wdupenv_s(&commonDirUnicode, &length, (WCHAR*) buf);
	    if (!commonDirUnicode)
	    {
			buf[0] = 0;
			convertCStringToWString("COMMONPROGRAMFILES", buf, sizeof(buf));
	    	_wdupenv_s(&commonDirUnicode, &length, (WCHAR*) buf);
	    }
	    if (convertUnicodeToUTF8((char *)commonDirUnicode, commonDirUTF, sizeof(commonDirUTF)))
	    {
	    	strcpy_s(str, sizeof(str), commonDirUTF);
	    	strcat_s(str, sizeof(str), "\\Apple\\Mobile Device Support\\AppleMobileBackup.exe --target ");
			if (m_DeviceIDChar)
	    		strcat_s(str, sizeof(str), m_DeviceIDChar);
	    	strcat_s(str, sizeof(str), " --source ");
			if (sourceDeviceID)
	    		strcat_s(str, sizeof(str), sourceDeviceID);	
	    	strcat_s(str, sizeof(str), " --restore ");
			
			if (!runCommand(str, 0))
	    	{
	    		setErrorCode(8);
	    		setErrorMessage("IOSHelper is not able to restore data. Make sure you are not syncing with iTunes at the same time or try to restart both your device and your computer.");
	    		unlockDevice();
	    		return false;
	    	}
	    	else
	    	{
	    		unlockDevice();
	    		return true;
	    	}
	    }
	    else
	    {
	    	setErrorMessage("restoreFromBackup: error converting common program files to UTF8.");
	    	return false;
	    }
	}
	else
	{
		setErrorCode(8);
		setErrorMessage("IOSHelper is not able to restore data. Make sure you are not syncing with iTunes at the same time or try to restart both your device and your computer.");
		return false;
	}
}

bool CMobileDeviceWrapper::runCommand(char *cmd, int timeout)
{
	bool flag, flag2;
	UINT k;
	HANDLE hWritePipe;
	HANDLE hReadPipe;
	char msg[MAX_STR] = {0}, errstr[MAX_STR] = {0};
	char cmdUni[MAX_STR] = {0};
	_SECURITY_ATTRIBUTES mySecurityAttributes;
	_STARTUPINFOW myStartupInfow;
	_PROCESS_INFORMATION myProcessInformation;
	
	memset(&myProcessInformation, 0, sizeof(_PROCESS_INFORMATION));
	memset(&myStartupInfow, 0, sizeof(_STARTUPINFOW));
	myStartupInfow.cb = 0x44;
	if (cmd && convertUTF8ToUnicode(cmd, cmdUni, sizeof(cmdUni)))
	{
		mySecurityAttributes.nLength = 0x0c;
		mySecurityAttributes.bInheritHandle = true;
		mySecurityAttributes.lpSecurityDescriptor = NULL;
		if (CreatePipe(&hReadPipe, &hWritePipe, &mySecurityAttributes, 0))
		{
			myStartupInfow.dwFlags = 0x101;
			myStartupInfow.wShowWindow = 0;
			myStartupInfow.hStdOutput = hWritePipe;
			myStartupInfow.hStdError = hWritePipe;
			if (!cmdUni[0])
				strcpy_s(cmdUni,sizeof(cmdUni), "");
			if (CreateProcessW(0, (WCHAR*) cmdUni, 0, 0, 1, 0x8000000, 0, 0, &myStartupInfow, &myProcessInformation))
			{
				flag2 = 1;
			}
			else
			{
				flag2 = 0;
			}
			if (flag2)
			{
				flag = false;
				if (timeout)
				{
					timeout *= 1000;
				}
				else
				{
					timeout = -1;
				}
				k = WaitForSingleObject(myProcessInformation.hProcess, timeout);
				if (CloseHandle(hWritePipe))
				{
					if (k)
					{
						if (k != 0x102)
						{
							if (k != -1)
							{
								if (k == 0x80)
								{
									sprintf_s(msg, sizeof(msg), "runCommand: the wait on command (%s) has been abandoned.", cmd);
									setErrorMessage(msg);
									flag = 0;
								}
							}
							else
							{
								sprintf_s(msg, sizeof(msg), "runCommand: the wait on command (%s) has failed. Detail: %s.", getLastWindowsError(errstr, sizeof(errstr)), cmd);
								setErrorMessage(msg);
								flag = 0;
							}
						}
						else
						{
							TerminateProcess(myProcessInformation.hProcess, 0);
							sprintf_s(msg, sizeof(msg), "runCommand: timeout on command (%s).", cmd);
							setErrorMessage(msg);
							flag = 0;
						}
					}
					else
					{
						flag = 1;
					}
				}
				else
				{
					sprintf_s(msg, sizeof(msg), "runCommand: cannot close stdout handle for command (%s).", cmd);
					setErrorMessage(msg);
					flag = 0;
				}
				CloseHandle(hReadPipe);
				CloseHandle(myProcessInformation.hProcess);
				CloseHandle(myProcessInformation.hThread);
			}
			else
			{
				sprintf_s(msg, sizeof(msg), "runCommand: CreateProcess returned false (%s), command (%s).", getLastWindowsError(errstr, sizeof(errstr)), cmd);
				setErrorMessage(msg);
				flag = 0;
			}
		}
		else
		{
			sprintf_s(msg, sizeof(msg), "runCommand: cannot create pipe for command (%s).", cmd);
			setErrorMessage(msg);
			flag = 0;
		}
	}
	else
	{
		sprintf_s(msg, sizeof(msg), "runCommand: error converting command to Unicode.");
		setErrorMessage(msg);
		flag = 0;
	}

	return flag;
}

char *CMobileDeviceWrapper::getLastWindowsError(char *v0, int vlen)
{
	return NULL;
	char msg[MAX_STR] = {0};
	unsigned int errorCode;

	if (!v0)
		return "";
	
	errorCode = GetLastError();
	
	if (FormatMessageA(0x1100, 0, errorCode, 0, msg, 0, 0))
	{
		convertUnicodeToUTF8(msg, v0, sizeof(v0));
		//LocalFree(msg);
	}
	else
	{
		sprintf_s(v0, vlen, "Unknown error code : %lu", errorCode);
	}

	return v0;
}

bool CMobileDeviceWrapper::extractFromBackup(char *domain, char *path, char *backupPassword, __CFString *deviceID)
{
	wchar_t *commonDirUni;
	size_t length;
	char *filename;
	char commonDirUTF[MAX_STR];
	char str[MAX_STR] = {0}, str2[MAX_STR] = {0};
	char buf[MAX_WFNAME] = {0};
	int safe_strlen = sizeof(str);

	if (!deviceID)
	{
		deviceID = m_DeviceID;
	}
	convertCStringToWString("COMMONPROGRAMFILES(x86)", buf, sizeof(buf));
	_wdupenv_s(&commonDirUni, &length, (WCHAR*) buf);

	if (!commonDirUni)
	{
		buf[0] = 0;
		convertCStringToWString("COMMONPROGRAMFILES", buf, sizeof(buf));
		_wdupenv_s(&commonDirUni, &length, (WCHAR*) buf);
	}

	if (commonDirUni && convertUnicodeToUTF8((char *)commonDirUni, commonDirUTF, sizeof(commonDirUTF)))
	{
		strcpy_s(str, safe_strlen, commonDirUTF);
		strcat_s(str, safe_strlen, "\\Apple\\Mobile Device Support\\AppleMobileBackup.exe --target ");
		if (m_DeviceIDChar)
			strcat_s(str, safe_strlen, m_DeviceIDChar);
		strcat_s(str, safe_strlen, " --source ");
		if (m_DeviceIDChar)
			strcat_s(str, safe_strlen, m_DeviceIDChar);
		strcat_s(str, safe_strlen, " --domain ");
		if (domain)
			strcat_s(str, safe_strlen, domain);
		strcat_s(str, safe_strlen, " --extract ");
		if (path)
			strcat_s(str, safe_strlen, path);
		
		if (backupPassword)
		{
			strcat_s(str, safe_strlen, " --password ");
			strcat_s(str, safe_strlen, backupPassword);
		}
		strcpy_s(str2, safe_strlen, "");
		if (runCommand(str, 0) && path && m_ITunesBackupFolderPath)
		{
			filename = getFilenameFromPath(path, '/');
			if (filename && m_ExtractFolderPath)
			{
				strcpy_s(str2, safe_strlen, m_ITunesBackupFolderPath);
				strcat_s(str2, safe_strlen, "\\");
				strcat_s(str2, safe_strlen, filename);
				if (!copyLocalFilesFromFolderRecursively(str2, m_ExtractFolderPath, true))
				{
					return true;
				}
				else
				{
					removeLocalPathRecursively(str2);
					return false;
				}
			}
		}
	}
	else
	{
		setErrorMessage("extractFromBackup: error converting common program files to UTF8.");
		return false;
	}

	return true;
}

bool CMobileDeviceWrapper::isBackupRefreshed()
{
	return m_bBackupRefresh;
}

bool CMobileDeviceWrapper::connectAsMobile()
{
	if (isConnectedToAFC() && var_0x38)
	{
		return true;
	}
	else
	{
		m_bConnectedUserMobile=true;
		return restartAFC();
	}
}

bool CMobileDeviceWrapper::connectAsRoot()
{
	if (isConnectedToAFC() && var_0x39)
	{
		return true;
	}
	else
	{
		m_bConnectedUserMobile = false;
		return restartAFC();
	}
}

bool CMobileDeviceWrapper::restartAFC()
{
	if (m_AfcConnection)
	{
		g_pDllsWrapper->AFCConnectionClose(m_AfcConnection);
	}
	setConnectedToAFC(false);
	connectToDevice(false);

	return connectToAFC();
}

bool CMobileDeviceWrapper::connectToApp(char *bundle_identifier)
{
	bool v0;
	__CFString *v1;
	__CFDictionary *v2;
	if (isConnectedToAFC())
	{
		if (m_AfcConnection)
		{
			g_pDllsWrapper->AFCConnectionClose(m_AfcConnection);
		}
		setConnectedToAFC(false);
	}
	var_0x44 = NULL;
	v2 = NULL;
	v1 = g_pDllsWrapper->CFStringCreateWithCString(0, bundle_identifier, 0x8000100);
	if (g_pDllsWrapper->AMDeviceStartSession(m_Device))
	{
		connectToDevice(false);
		g_pDllsWrapper->AMDeviceStartSession(m_Device);
	}
	if (!g_pDllsWrapper->AMDeviceStartHouseArrestService(m_Device, v1, v2, &var_0x44, 0))
	{
		g_pDllsWrapper->AMDeviceStopSession(m_Device);
		if (!g_pDllsWrapper->AFCConnectionOpen(var_0x44, 0, &m_AfcConnection))
		{
			var_0x38 = false;
			var_0x39 = false;
			setConnectedToAFC(true);
			v0 = 1;
		}
		else
		{
			setErrorCode(2);
			setErrorMessage("Connection failed: Error opening connection to AFC service. Try to disconnect and reconnect your device or restart both your computer and your device.");
			v0 = 0;
		}
	}
	else
	{
		setErrorCode(2);
		setErrorMessage("Connection failed: Error starting Application service. Please disconnect and reconnect your device or restart DiskAid to connect again to your apps.");
		v0 = 0;
	}

	return v0;
}

void CMobileDeviceWrapper::cancelCopy()
{
	m_bCancelCopy = true;
}

signed int CMobileDeviceWrapper::DetermineSizeOnePacket(unsigned __int64 a1)
{
	if ( a1 >> 32 )
		return 2048000;		
	if ( (unsigned int)a1 <= 0x1000 )
		return 4096;
	if ( (unsigned int)a1 <= 0xA000 )
		return 40960;
	if ( (unsigned int)a1 <= 0x14000 )
		return 81920;
	if ( (unsigned int)a1 <= 0x28000 )
		return 163840;
	if ( (unsigned int)a1 <= 0xC8000 )
		return 819200;
	if ( a1 > 0x190000 )
		return 2048000;
	else
		return 1638400;	
}

//rjw
AFCError	CMobileDeviceWrapper::GetDeviceFileSize(AFCFileRef ref, CFIndex *fIndex, AFCConnectionRef afcRef)
{
	AFCError afcError = kAMDSuccess;
	if ( !afcRef )	
		afcRef = m_AfcConnection;

	COND_RETURN(afcError = g_pDllsWrapper->AFCFileRefSeek(afcRef, ref, 0, 2, 0), afcError);
	COND_RETURN(afcError = g_pDllsWrapper->AFCFileRefTell(afcRef, ref, fIndex), afcError);
	COND_RETURN(afcError = g_pDllsWrapper->AFCFileRefSeek(afcRef, ref, 0, 0, 0), afcError);
	return afcError;
}

bool	CMobileDeviceWrapper::ReadyToWriteFile(AFCConnectionRef afcConnect, char *filePath)
{
	bool bRet = false;
	if ( afcConnect == NULL )
		afcConnect = m_AfcConnection;

	char *dirPath = GetDirectoryPath(filePath);
	if ( dirPath )
		bRet = UnconditionalOpenDirectory(afcConnect, dirPath);
	SAFE_FREE(dirPath);
	return bRet;
}

bool	CMobileDeviceWrapper::UnconditionalOpenDirectory(AFCConnectionRef afcConnect, char *dirPath)
{
	bool bRet = true;
	AFCDirectoryRef ref = NULL;
	
	if ( dirPath == NULL )
		return false;

	char* subDir = GetDirectoryPath(dirPath);

	if ( afcConnect == NULL )
		afcConnect = m_AfcConnection;

	if ( g_pDllsWrapper->AFCDirectoryOpen(afcConnect, dirPath, &ref) )
	{
		if ( UnconditionalOpenDirectory(afcConnect, subDir) )
		{
			if ( g_pDllsWrapper->AFCDirectoryCreate(afcConnect, dirPath) )
				bRet = false;
		}
		else
			bRet = false;
	}
	else
	{
		g_pDllsWrapper->AFCDirectoryClose(afcConnect, ref);
	}

	SAFE_FREE(subDir);
	return bRet;
}

ERROR_DEVIO	CMobileDeviceWrapper::ReadFileContentFromDevice(char *sourcePath, void **pFileContent, int *nFileSize)
{
	ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};

	AFCFileRef ref = 0;
	COND_RETURN_ERRCODE(!sourcePath||!pFileContent||!nFileSize, ERR_INVALID_PARAM);

	if ( g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, sourcePath, 1, &ref) )
	{
		COND_RETURN_ERRCODE( retCode.afcError = g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, sourcePath, 1, &ref), ERR_DEVIO);
	}

	CFIndex fIndex = 0;
	COND_RETURN_ERRCODE( retCode.afcError = GetDeviceFileSize(ref, &fIndex), ERR_DEVIO);

	UInt32 nCount = DetermineSizeOnePacket(fIndex);
	char *aContent = NULL;
	aContent = (char*)malloc((size_t)(fIndex + 1));

	char *abuf = (char*)aContent;

	CFIndex nReadSize = 0;

	while(nReadSize < fIndex)
	{
		if ( retCode.afcError = g_pDllsWrapper->AFCFileRefRead(m_AfcConnection, ref, abuf, &nCount) )
			break;

		abuf += nCount;

		nReadSize += (CFIndex)nCount;	

		if ( !nCount )	break;
	}

	if ( nReadSize != fIndex )
	{
		SAFE_FREE(abuf);
		if ( retCode.afcError )
			retCode.mainError = ERR_DEVIO;		
		return retCode;
	}

	retCode.afcError = g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, ref);

	*pFileContent = aContent;
	*nFileSize = (int)nReadSize;
	return retCode;
}

//rjw
ERROR_DEVIO CMobileDeviceWrapper::ReadToFileFromDevice(char *sourcePath, FILE *fp, AFCConnectionRef refConn)
{
	ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};
	AFCFileRef ref = 0;
	COND_RETURN_ERRCODE(!fp||!sourcePath, ERR_INVALID_PARAM);

	if ( !refConn )
		refConn = m_AfcConnection;

	if ( g_pDllsWrapper->AFCFileRefOpen( refConn, sourcePath, 1, &ref) )
	{
		COND_RETURN_ERRCODE( (retCode.afcError = g_pDllsWrapper->AFCFileRefOpen(refConn, sourcePath, 1, &ref))
			, ERR_DEVIO );
	}

	CFIndex fIndex = 0;
	if ( retCode.afcError = GetDeviceFileSize(ref, &fIndex, refConn) )
	{
		retCode.mainError = ERR_DEVIO;
		g_pDllsWrapper->AFCFileRefClose(refConn, ref);
		return retCode;
	}

	UInt32 nCount = DetermineSizeOnePacket(fIndex);
	char *aContent = NULL;
	aContent = (char*)malloc((size_t)(nCount + 1));

	CFIndex nReadSize = 0;

	while(nReadSize < fIndex)
	{
		if ( retCode.afcError = g_pDllsWrapper->AFCFileRefRead(refConn, ref, aContent, &nCount) )
			break;

		if ( fwrite(aContent, 1, nCount, fp) < nCount )
		{
			retCode.mainError = ERR_LOW_DISKSPACE;
			g_pDllsWrapper->AFCFileRefClose(refConn, ref);
			SAFE_FREE(aContent);
			return retCode;
		}
		nReadSize += (CFIndex)nCount;	

		if ( !nCount )	break;
	}

	SAFE_FREE(aContent);

	if ( nReadSize != fIndex )
	{
		return retCode;
	}

	retCode.afcError = g_pDllsWrapper->AFCFileRefClose(refConn, ref);

	return retCode;
}

//rjw
bool CMobileDeviceWrapper::ReadToDestPathFromDevice(char *sourcePath, char *destPath, AFCConnectionRef afcRef)
{
	COND_RETURN(!sourcePath||!destPath, false);
	FILE *fp = utf8_fopen(destPath, "wb");
	COND_RETURN ( !fp, false );
	ReadToFileFromDevice(sourcePath, fp, afcRef);
	SAFE_FCLOSE(fp);
	return true;
}

bool	CMobileDeviceWrapper::WriteContentToDeviceFile(AFCConnectionRef afcConnect, void *pContent, int nSize, char *destPath)
{
	AFCFileRef ref = 0;
	int nSizeRemain = nSize;
	char *pWriteContent = (char*)pContent;
	long oneSize = 0;

	if ( !afcConnect )	afcConnect = m_AfcConnection;

	COND_RETURN(!pContent||!nSize||!destPath, false);
	COND_RETURN(!ReadyToWriteFile(afcConnect, destPath), false);
	COND_RETURN( g_pDllsWrapper->AFCFileRefOpen(afcConnect, destPath, 3, &ref), false );

	long oneSizePacket = DetermineSizeOnePacket((__int64)nSize);	
	int nSizeSendPacket = 0;
	while ( nSizeRemain > 0 )
	{
		if ( nSizeRemain < oneSizePacket )
			nSizeSendPacket = nSizeRemain;
		else
			nSizeSendPacket = oneSizePacket;

		COND_RETURN(g_pDllsWrapper->AFCFileRefWrite(afcConnect, ref, pWriteContent, nSizeSendPacket), false);

		pWriteContent += nSizeSendPacket;
		nSizeRemain -= nSizeSendPacket;
	}
	
	g_pDllsWrapper->AFCFileRefClose(afcConnect, ref);
	return true;
}

bool CMobileDeviceWrapper::WriteFileToDevice(AFCConnectionRef afcConnect, FILE *fp, uint64 offset, uint64 size, const char *destPath, char *assetID, double totalProgress)
{
	bool nRet = true;
	AFCFileRef ref = 0;
	long oneSizePacket = 0;
	BYTE *aBuf = NULL;

	COND_RETURN(!fp||!destPath, false);

	if ( !afcConnect )	afcConnect = m_AfcConnection;

	COND_FAIL_GOTO(!ReadyToWriteFile(afcConnect, (char*)destPath), false, LOC_COMMON_END);
	//COND_RETURN( !(fp = utf8_fopen(sourcePath, "rb")), false);
	COND_FAIL_GOTO( g_pDllsWrapper->AFCFileRefOpen(afcConnect, (char*)destPath, 3, &ref), false, LOC_COMMON_END );

	oneSizePacket = DetermineSizeOnePacket((__int64)size);	

	aBuf = new BYTE[oneSizePacket + 1];
	
	int nSizeWrite = 0;	
	int nSizeSendPacket = 0;

	if ( assetID )
	{
		plist_t plist = NULL;
		if ( ERR_OK == MakePlist_SendFileProgress(&plist, assetID, totalProgress, (double)nSizeWrite / (double)size) )
		{
			SendPlistMsgAtc(plist);
			plist_safe_free(plist);
		}
	}

	_fseeki64(fp, offset, SEEK_SET);
	while ( nSizeWrite < size )
	{
		if ( size - nSizeWrite < oneSizePacket )
			nSizeSendPacket = size - nSizeWrite;
		else
			nSizeSendPacket = oneSizePacket;

		if ( !(nSizeSendPacket = fread(aBuf, 1, nSizeSendPacket, fp)) )
			break;

		if ( g_pDllsWrapper->AFCFileRefWrite(afcConnect, ref, aBuf, nSizeSendPacket) )
			break;

		nSizeWrite += nSizeSendPacket;

		if ( assetID )
		{
			plist_t plist = NULL;
			if ( ERR_OK == MakePlist_SendFileProgress(&plist, assetID, totalProgress, (double)nSizeWrite / (double)size) )
			{
				SendPlistMsgAtc(plist);
				plist_safe_free(plist);
			}
		}
	}

	if ( nSizeWrite < size )
		nRet = false;

LOC_COMMON_END:
	SAFE_DELETE(aBuf);
	if ( ref )
		g_pDllsWrapper->AFCFileRefClose(afcConnect, ref);

	return nRet;
}

int CMobileDeviceWrapper::CopyDirectoryToDevice(const std::wstring &refcstrRootDirectory, const std::string &deviceDirectory)
{
	char strUtf8[MAX_STR];
	bool bRet = false;
	std::wstring strFilePath; // Filepath
	std::wstring strPattern; // Pattern
	std::string strDevSubDir ; // Extension
	HANDLE hFile; // Handle to file
	WIN32_FIND_DATAW FileInformation; // File information

	strPattern = refcstrRootDirectory + L"\\*.*";
		
	hFile = ::FindFirstFileW(strPattern.c_str(), &FileInformation);
	if(hFile != INVALID_HANDLE_VALUE)
	{
		do
		{
			if( wcscmp( FileInformation.cFileName, L".") 
				&& wcscmp( FileInformation.cFileName, L"..") )
			{
				strFilePath.erase();
				strFilePath = refcstrRootDirectory + L"\\" + FileInformation.cFileName;

				
				strDevSubDir = deviceDirectory + "/" + (get_utf8_from_unic(FileInformation.cFileName, strUtf8) ? strUtf8 : NULL);

				if(FileInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Search subdirectory
					g_pDllsWrapper->AFCDirectoryCreate(m_AfcConnection, (char*)strDevSubDir.c_str());
					int iRC = CopyDirectoryToDevice(strFilePath, strDevSubDir);

					if(iRC)
						return iRC;				
				}
				else
				{
					if ( !WriteToDevice(NULL, (get_utf8_from_unic(strFilePath.c_str(), strUtf8) ? strUtf8 : NULL), strDevSubDir.c_str()) )
						return ERR_DEVIO;
					//// Check extension
					//strExtension = FileInformation.cFileName;
					//strExtension = strExtension.substr(strExtension.rfind(L".") + 1);
				}
			}
		} while(::FindNextFileW(hFile, &FileInformation) == TRUE);

		// Close handle
		::FindClose(hFile);

		//DWORD dwError = ::GetLastError();
		//if(dwError != ERROR_NO_MORE_FILES)
		//	return dwError;
	}

	return ERR_OK;
}

int	CMobileDeviceWrapper::ReadDirectoryFromDevice(const std::string &pathOnPC, const std::string &pathOnDevice, AFCConnectionRef afcRef)
{
	int nRet = ERR_OK;

	AFCDirectoryRef dirRef = NULL, subDirRef = NULL;
	char *dirent = NULL;
	if ( !g_pDllsWrapper->AFCDirectoryOpen(afcRef, (char*)pathOnDevice.c_str(), &dirRef) ) // if path is directory
	{
		COND_FAIL_GOTO( mkdir((char*)pathOnPC.c_str()), ERR_DIRECTORYACCESS, LOC_COMMON_END );

		while (true)
		{
			g_pDllsWrapper->AFCDirectoryRead(afcRef, dirRef, &dirent);
			if ( !dirent)
				break;

			if ( strcmp(dirent, ".") == 0 || strcmp(dirent, "..") == 0 )
				continue;

			std::string newPathOnPC = pathOnPC + "\\" + dirent;
			std::string newPathOnDevice = pathOnDevice + (pathOnDevice[pathOnDevice.length() - 1] == '/' ? "" : "/") + dirent ;
			ReadDirectoryFromDevice(newPathOnPC, newPathOnDevice, afcRef);
		}
	}
	else // if path is file
	{		
		ReadToDestPathFromDevice((char*)pathOnDevice.c_str(), (char*)pathOnPC.c_str(), afcRef);
	}
LOC_COMMON_END:
	return nRet;
}

bool CMobileDeviceWrapper::WriteToDevice(AFCConnectionRef afcConnect, const char *sourcePath, const char *destPath, char *assetID, double totalProgress)
{
	BYTE *aBuf = NULL;
	FILE *fp = NULL;
	bool nRet = true;
	AFCFileRef ref = 0;
	int nSizeWrite = 0;	
	int nSizeSendPacket = 0;
	long oneSizePacket = 0;

	COND_FAIL_GOTO(!sourcePath||!destPath, false, LOC_COMMON_END);

	if ( !afcConnect )	afcConnect = m_AfcConnection;
	COND_FAIL_GOTO( !(fp = utf8_fopen(sourcePath, "rb")), false, LOC_COMMON_END);
	COND_FAIL_GOTO( !ReadyToWriteFile(afcConnect, (char*)destPath), false, LOC_COMMON_END);
	COND_FAIL_GOTO( g_pDllsWrapper->AFCFileRefOpen(afcConnect, (char*)destPath, 3, &ref), false, LOC_COMMON_END);

	fseek(fp, 0, SEEK_END);
	long fSize = ftell(fp);
	fseek(fp, 0, SEEK_SET);
	
	oneSizePacket = DetermineSizeOnePacket((__int64)fSize);	

	aBuf = new BYTE[oneSizePacket + 1];


	if ( assetID )
	{
		plist_t plist = NULL;
		if ( ERR_OK == MakePlist_SendFileProgress(&plist, assetID, totalProgress, (double)nSizeWrite / (double)fSize) )
		{
			SendPlistMsgAtc(plist);
			plist_safe_free(plist);
		}
	}

	while ( nSizeWrite < fSize )
	{
		if ( fSize - nSizeWrite < oneSizePacket )
			nSizeSendPacket = fSize - nSizeWrite;
		else
			nSizeSendPacket = oneSizePacket;

		if ( !(nSizeSendPacket = fread(aBuf, 1, nSizeSendPacket, fp)) )
			break;

		if ( g_pDllsWrapper->AFCFileRefWrite(afcConnect, ref, aBuf, nSizeSendPacket) )
			break;

		nSizeWrite += nSizeSendPacket;

		if ( assetID )
		{
			plist_t plist = NULL;
			if ( ERR_OK == MakePlist_SendFileProgress(&plist, assetID, totalProgress, (double)nSizeWrite / (double)fSize) )
			{
				SendPlistMsgAtc(plist);
				plist_safe_free(plist);
			}
		}
	}
	
	if ( nSizeWrite < fSize )
		nRet = false;

LOC_COMMON_END:
	SAFE_DELETE(aBuf);
	SAFE_FCLOSE(fp);

	if ( ref )
		g_pDllsWrapper->AFCFileRefClose(afcConnect, ref);
	return nRet;
}

bool CMobileDeviceWrapper::WriteToDeviceEndOfFile(char *sourcePath, char *destPath)
{
	bool nRet = true;
	AFCFileRef ref = 0;
	FILE *fp = NULL;

	COND_FAIL_GOTO(!sourcePath||!destPath, false, LOC_COMMON_END);

	COND_FAIL_GOTO( !(fp = utf8_fopen(sourcePath, "rb")), false, LOC_COMMON_END);
	COND_FAIL_GOTO( g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, destPath, 2, &ref), false, LOC_COMMON_END );
	g_pDllsWrapper->AFCFileRefSeek(m_AfcConnection, ref, 0, 2, 0);

	fseek(fp, 0, SEEK_END);
	long fSize = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	long oneSizePacket = DetermineSizeOnePacket((__int64)fSize);	

	BYTE *aBuf = new BYTE[oneSizePacket + 1];
	int nSizeRemain = fSize;	
	int nSizeSendPacket = 0;

	while ( nSizeRemain > 0 )
	{
		if ( nSizeRemain < oneSizePacket )
			nSizeSendPacket = nSizeRemain;
		else
			nSizeSendPacket = oneSizePacket;

		if ( !(nSizeSendPacket = fread(aBuf, 1, nSizeSendPacket, fp)) )
			break;

		if ( g_pDllsWrapper->AFCFileRefWrite(m_AfcConnection, ref, aBuf, nSizeSendPacket) )
			break;

		nSizeRemain -= nSizeSendPacket;
	}

	if ( nSizeRemain > 0 )
		nRet = false;

LOC_COMMON_END:
	SAFE_DELETE(aBuf);
	SAFE_FCLOSE(fp);
	g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, ref);

	return nRet;
}

bool CMobileDeviceWrapper::ExistDeviceDirectory(char *dirPath)
{
	AFCDirectoryRef ref = NULL;
	COND_RETURN ( g_pDllsWrapper->AFCDirectoryOpen(m_AfcConnection, dirPath, &ref), false ); 
	g_pDllsWrapper->AFCDirectoryClose(m_AfcConnection, ref);
	return true;
}

bool CMobileDeviceWrapper::CreateDeviceDirectory(char *dirPath)
{
	return !g_pDllsWrapper->AFCDirectoryCreate(m_AfcConnection, dirPath);
}

int CMobileDeviceWrapper::MovePath(char* oldpath, char* newpath)
{
	int nRet = kAMDSuccess;
	char *pold = (char*)malloc(safe_strlen(oldpath) + 1);
	char *pnew = (char*)malloc(safe_strlen(newpath) + 1);
	str_replace(oldpath, pold, safe_strlen(oldpath), ':', '/');
	str_replace(newpath, pnew, safe_strlen(oldpath), ':', '/');

	 nRet = g_pDllsWrapper->AFCRenamePath(m_AfcConnection, pold, pnew);

	 SAFE_FREE(pold);
	 SAFE_FREE(pnew);
	//COND_RETURN( nRet = g_pDllsWrapper->AFCRemovePath(m_AfcConnection, oldpath), nRet );	
	return nRet;
}

int CMobileDeviceWrapper::RemoveDirectory(char* removePathInDevice)
{
	int nRet = kAMDSuccess;
	nRet = g_pDllsWrapper->AFCRemovePath(m_AfcConnection, removePathInDevice);	
	return nRet;
}

bool CMobileDeviceWrapper::copyFromDevice(char *remotePath, char *localPath, int level)
{
	char *s;
	UINT i, k;
	UINT64 g, size, myRef;
	_iobuf *myIobuf;
	bool retFlag = true;
	char localPathUni[MAX_STR] = {0};
	char msg[MAX_STR] = {0}, buf[MAX_WFNAME] = {0};
	int msglen = sizeof(msg);

	if (!remotePath || !localPath)
		return false;

	setErrorMessage("");
	level++;

	if (level == 1)
	{
		m_CopyFlag = 1;
		m_bCancelCopy = false;
		startSynchInProgress(false);
		m_TotalCopySize = getRemoteSize(remotePath);
		m_RemainCopySize = m_TotalCopySize;
	}

	if (m_bCancelCopy)
	{
		stopSynchInProgress(false);
		m_CopyFlag = 0;
		return false;
	}

	if (safe_strlen(localPath) > 512)
	{
		strcpy_s(msg, msglen, "This path (");
		strcat_s(msg, msglen, localPath);
		strcat_s(msg, msglen, " file (.) is too long for MS Windows. Please shorten your items names before copying them.");
		stopSynchInProgress(false);
		m_CopyFlag = 0;
		setErrorCode(11);
		setErrorMessage(msg);
		return false;
	}

	if (!isConnected())
	{
		m_CopyFlag = 0;
		setErrorCode(11);
		setErrorMessage("Can't read a file when no device is connected.");
		return false;
	}

	if (isDirectory(remotePath))
	{
		retFlag = copyFromDeviceRecursive(remotePath, localPath, 0, level);
		if (level == 1)
		{
			m_CopyFlag = 0;
			stopSynchInProgress(false);
		}
		return retFlag;
	}
	if (g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, remotePath, 1, &myRef))
	{
		strcpy_s(msg, msglen, "Error opening device file (");
		strcat_s(msg, msglen, remotePath);
		strcat_s(msg, msglen, ")\n\nMake sure this file is not a Symbolic link or close any other application on your device that may be locking it.");
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage(msg);
		return false;
	}
	size = getRemoteSize(remotePath);
	g = size;
	k = 0;
	if (size > 0x100000)
		k = 0x100000;
	else
		k = (UINT) size;
	s = (char *) malloc(k);
	if (!s)
	{
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage("Error, could not allocate buffer. Aborting.");

		return false;
	}
	if (!convertUTF8ToUnicode(localPath, localPathUni, sizeof(localPathUni)))
	{
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage("error");
		free(s);
		return false;
	}
	convertCStringToWString("wb", buf, sizeof(buf));

	if (localPathUni)
		myIobuf = (_iobuf*)_wfopen((WCHAR*)localPathUni, (WCHAR*) buf);
	else
	{
		free(s);
		return false;
	}
	if (!myIobuf)
	{
		strcpy_s(msg, msglen, "Error opening destination file (");
		strcat_s(msg, msglen, localPath);
		strcat_s(msg, msglen, ").\n\nClose any other application on your computer that may be locking this file.");
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage(msg);
		free(s);
		retFlag = false;
	}
	else
	{
		while((g > 0) && (!m_bCancelCopy))
		{
			i = 0;
			if (g > k)
				i = k;
			else
				i = (UINT) g;
			g -= i;
			m_RemainCopySize -= i;
			if (g_pDllsWrapper->AFCFileRefRead(m_AfcConnection, myRef, s, &i))
			{
				strcpy_s(msg, msglen, "Error reading from device file (");
				strcat_s(msg, msglen, remotePath);
				strcat_s(msg, msglen, ").\n\nClose any other application on your device that may be locking this file.");
				m_CopyFlag = 0;
				stopSynchInProgress(false);
				setErrorCode(11);
				setErrorMessage(msg);
				free(s);
				return 0;
			}
			fwrite(s, 1, i, myIobuf);
			setCopyStatus();
		}
		if (g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, myRef))
		{
			m_CopyFlag = 0;
			stopSynchInProgress(false);
			setErrorCode(11);
			setErrorMessage("Error closing device file.");
			SAFE_FCLOSE(myIobuf);
			free(s);
			retFlag=false;
		}
		else
		{
			SAFE_FCLOSE(myIobuf);
			free(s);
			if (m_bCancelCopy)
			{
				_wremove((WCHAR*)localPathUni);
			}
			if (level==1)
			{
				m_CopyFlag=0;
				stopSynchInProgress(false);
				if (m_bCancelCopy)
					retFlag=false;
			}
		}
	}
	

	return 1;
}


UINT64 CMobileDeviceWrapper::getRemoteSize(char *path)
{
	AFCDictionaryRef fileInfo;
	char *val;
	char *key;
	UINT64 size;

	if (!path)
		return 0;

	if (!isDirectory(path))
	{
		if (g_pDllsWrapper->AFCFileInfoOpen(m_AfcConnection, path, &fileInfo))
			return 0;
		g_pDllsWrapper->CFShow(fileInfo);
		while(true)
		{
			g_pDllsWrapper->AFCKeyValueRead(fileInfo, &key, &val);
			if (key && val)
			{
				if (!safe_strcmp(key, "st_size"))
				{
					sscanf_s(val, "%llu", &size);
					g_pDllsWrapper->AFCKeyValueClose(fileInfo);
					return size;
				}
			}
			else
			{
				break;
			}
		}
		g_pDllsWrapper->AFCKeyValueClose(fileInfo);
		return 0;
	}

	return getRemoteFolderSize(path);
}

UINT64 CMobileDeviceWrapper::getRemoteFolderSize(char *path)
{
	int i;
	char *s = NULL, *list = NULL;
	UINT64 size;
	int length;
	char str[MAX_STR] = {0};
	int safe_strlen = sizeof(str);
	
	if (!path)
		return 0;

	if (!isDirectory(path))
	{
		return getRemoteSize(path);
	}
	size = 0;
	if (directoryFileList(path, &list, &length))
	{
		i = 0;
		while(i < length)
		{
			s = list + i * MAX_FNAME;
			if (safe_strcmp(s, "."))
			{
				if (safe_strcmp(s, ".."))
				{
					memset(str, 0, safe_strlen);
					strcpy_s(str, safe_strlen, path);
					strcat_s(str, safe_strlen, "/");
					strcat_s(str, safe_strlen, s);
					size += getRemoteSize(str);
				}
			}
			i++;
		}
		i = 0;
		free(list);
	}

	return size;
}

INT64 CMobileDeviceWrapper::getRemoteModificationTime(char *path)
{
	AFCDictionaryRef fileInfo;
	char *val;
	char *key;
	double d;

	if (!path)
		return -1;

	if (g_pDllsWrapper->AFCFileInfoOpen(m_AfcConnection, path, &fileInfo))
		return -1;

	while (true)
	{
		g_pDllsWrapper->AFCKeyValueRead(fileInfo, &key, &val);
		if (key && val)
		{
			if (!safe_strcmp(key, "st_mtime"))
			{
				sscanf_s(val, "%lf", &d);
				g_pDllsWrapper->AFCKeyValueClose(fileInfo);
				return (INT64) (d / pow(10.0f, 9));
			}
		}
		else
		{
			break;
		}
	}
	g_pDllsWrapper->AFCKeyValueClose(fileInfo);

	return 0;
}

INT64 CMobileDeviceWrapper::getRemoteCreationTime(char *path)
{
	AFCDictionaryRef fileInfo;
	char *val;
	char *key;
	double d;

	if (!path)
		return -1;
	if (g_pDllsWrapper->AFCFileInfoOpen(m_AfcConnection, path, &fileInfo))
		return -1;

	while(true)
	{
		g_pDllsWrapper->AFCKeyValueRead(fileInfo, &key, &val);
		if (key && val)
		{
			if (!safe_strcmp(key, "st_birthtime"))
			{
				sscanf_s(val, "%lf", &d);
				g_pDllsWrapper->AFCKeyValueClose(fileInfo);
				return (INT64)(d / pow(10.0f, 9));
			}
		}
		else
		{
			break;
		}
	}
	g_pDllsWrapper->AFCKeyValueClose(fileInfo);

	return 0;
}

UINT64 CMobileDeviceWrapper::getRemoteItemsSize(char** itemsPaths, int length)
{
	int i = 0;
	UINT64 size = 0;
	
	if (*itemsPaths == NULL)
		return 0;
	
	while(i<length)
	{
		size += getRemoteFolderSize(itemsPaths[i * 4]);
		i++;
	}

	return size;
}

bool CMobileDeviceWrapper::copyItemsFromDevice(char** itemsRemotePaths, char** itemsLocalPaths, int length)
{
	int i = 0, level = 1;
	
	if (*itemsRemotePaths == NULL || *itemsLocalPaths == NULL)
		return false;

	m_CopyFlag = 1;
	m_bCancelCopy = false;
	startSynchInProgress(false);
	m_TotalCopySize = getRemoteItemsSize(itemsRemotePaths, length);
	m_RemainCopySize = m_TotalCopySize;
	setErrorMessage("");

	if (!m_StatusText)
		return false;
	strcpy_s(m_StatusText, 2, "");
	if (m_SubStatusText)
		strcpy_s(m_SubStatusText, 2, "");
	
	while(i < length)

	{
		sprintf_s(m_StatusText, MAX_STR, "Copying %i of %i items", i + 1, length);
		if ( (!copyFromDevice(itemsRemotePaths[i * 4], itemsLocalPaths[i * 4], level)) || m_bCancelCopy || (!m_CopyFlag))
		{
			m_CopyFlag = 0;
			stopSynchInProgress(false);
			return false;
		}
		setCopyStatus();
		i++;
	}
	m_CopyFlag = 0;
	stopSynchInProgress(false);

	return true;
}

bool CMobileDeviceWrapper::putData(void* data, int len, char* dest)
{
	UINT64 myRef;
	char str[MAX_STR] = {0}, str2[MAX_STR] = {0};

	if (!data || !dest)
		return false;

	if (!isConnected())
	{
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage("Can't write a file when no device is connected.");
		return false;
	}

	if (!g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, dest, 5, &myRef))// 5---mode
	{
		strcpy_s(str, sizeof(str), "Error opening destination file (");
		strcat_s(str, sizeof(str), dest);
		strcat_s(str, sizeof(str), ").\n\nClose any other application on your device that may be locking this file.");
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(13);
		setErrorMessage(str);
		return false;
	}

	if (len)
	{
		if (g_pDllsWrapper->AFCFileRefWrite(m_AfcConnection, myRef, data, len))
		{
			g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, myRef);
			strcpy_s(str2, sizeof(str2), "Error writing destination file (");
			strcat_s(str2, sizeof(str2), dest);
			strcat_s(str2, sizeof(str2), ").");
			m_CopyFlag = 0;
			stopSynchInProgress(false);
			setErrorCode(11);
			setErrorMessage(str2);
			return false;
		}
	}
	g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, myRef);

	return true;
}

bool CMobileDeviceWrapper::copyFromDeviceRecursive(char* dirpath, char* dest, bool ignoreUserFiles, int level)
{
	if (!isConnected())
	{
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(0x0b);
		setErrorMessage("Can't copy when no device is connected.");
		return false;
	}
	else if (dirpath && dest)
	{
		return copyFilesystemRecursive(m_AfcConnection, dirpath, dirpath, dest, dest, ignoreUserFiles, 4);
	}
	else
		return false;
}

bool CMobileDeviceWrapper::copyItemsToDevice(char ** itemsLocalPaths, char ** itemsRemotePaths, int length)
{
	int i = 0, level = 1;
	
	if (*itemsLocalPaths == NULL || *itemsRemotePaths == NULL)
		return false;

	m_CopyFlag = 1;
	m_bCancelCopy = false;
	startSynchInProgress(false);
	m_TotalCopySize = getLocalItemsSize(itemsLocalPaths, length);
	m_RemainCopySize = m_TotalCopySize;
	setErrorMessage("");

	if (m_StatusText)
		strcpy_s(m_StatusText, MAX_STR,  "");
	if (m_SubStatusText)
		strcpy_s(m_SubStatusText, MAX_STR, "");

	while(i < length)
	{
		sprintf_s(m_StatusText, MAX_STR, "Copying %i of %i items", i + 1, length);
		if ( (!copyToDevice(itemsLocalPaths[i * 4], itemsRemotePaths[i * 4], level)) || m_bCancelCopy || (!m_CopyFlag))
		{
			m_CopyFlag = 0;
			stopSynchInProgress(false);
			return false;
		}
		setCopyStatus();
		i++;
	}
	m_CopyFlag = 0;
	stopSynchInProgress(false);

	return true;
}

char* CMobileDeviceWrapper::getFormattedDate(INT64 time, bool displayTime, char* format, char *gettm, int tmlen)
{
	struct tm myTm;
	int res;
	
	if (gettm && time != 0xFFFFFFFFFFFFFFFF && time != 0)
	{
		*gettm = 0;
		
		res = _localtime64_s(&myTm, &time);
		if (res == 0)
		{
			if (!format)
			{
				if (!displayTime)
				{
					strftime(gettm, tmlen, "%x", &myTm);
				}
				else
				{
					strftime(gettm, tmlen, "%x", &myTm);
				}
			}
			else
			{
				strftime(gettm, tmlen, format, &myTm);
			}

			return gettm;
		}
	}

	return NULL;
}

INT64 CMobileDeviceWrapper::getLocalModificationTime(char* path)
{
	char pathUni[MAX_STR] = {0};
	struct _stat64 myStat;
	char str[MAX_STR] = {0}, str2[MAX_STR] = {0};
	INT64 time;
	int safe_strlen = sizeof(str);
	int str2len = sizeof(str2);

	if (!path)
		return 0;

	if (!convertUTF8ToUnicode(path, pathUni, sizeof(pathUni)))
	{
		strcpy_s(str, safe_strlen, "Error converting path (");
		strcat_s(str, safe_strlen, path);
		strcat_s(str, safe_strlen, ") from UTF-8 to Unicode.");
		setErrorCode(13);
		setErrorMessage(str);
		return 0;
	}
	if ( _wstat64((WCHAR*)pathUni, &myStat) <0)
	{
		strcpy_s(str2, str2len, "Can't get path (");
		strcat_s(str2, str2len, path);
		strcat_s(str2, str2len, ") size.");
		setErrorCode(13);
		setErrorMessage( str2);
		time = 0;
	}
	else
	{
		time = myStat.st_mtime;
	}

	return time;
}

void CMobileDeviceWrapper::parseCommand(char* line, char** argv)
{
	while (*line)
	{
		while ((*line == 0x20) || (*line == 9) || (*line == 0xA))
		{
			*line = 0;
			line++;
		}
		*argv = line;
		argv += 4;
		while ((*line) && (*line != 0x20) && (*line != 9) && (*line != 0xA))
			line++;
	}
	*argv = 0;

	return;
}

bool CMobileDeviceWrapper::putFile(char* src, char* dest, int level)
{
	UINT i, k;
	UINT64 g, srcSize, h;
	UINT64 myRef;
	char *s, srcUni[MAX_STR] = {0};
	_iobuf *myIobuf;
	char buf[MAX_WFNAME] = {0};
	bool retFlag = true;
	
	if (!src || !dest)
		return false;

	if (!isConnected())
	{
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage("Can't write a file when no device is connected.");
		return 0;
	}

	if (!convertUTF8ToUnicode(src, srcUni, sizeof(srcUni)))
	{
		m_CopyFlag=0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage("Error convert UTF8 To Unicode");
		return 0;
	}

	convertCStringToWString("rb", buf, sizeof(buf));
	myIobuf = (_iobuf *)_wfopen((WCHAR*)srcUni, (WCHAR*) buf);
	if (!myIobuf)
	{
		m_CopyFlag = 0;
		stopSynchInProgress(false);
		setErrorCode(11);
		setErrorMessage("error");
		retFlag = false;
		return 0;
	}
	else
	{
		srcSize = getLocalSize(src);
		k = 0;
		if (srcSize > 0x100000)
			k = 0x100000;
		else
			k = (UINT) srcSize;
		s = (char *) malloc(k);
		if (!s)
		{
			m_CopyFlag = 0;
			stopSynchInProgress(false);
			setErrorCode(11);
			setErrorMessage("error");
			retFlag = false;
			SAFE_FCLOSE(myIobuf);
			return 0;
		}
		else if (g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, dest, 3, &myRef))
		{
			m_CopyFlag = 0;
			stopSynchInProgress(false);
			setErrorCode(11);
			setErrorMessage("error");
			SAFE_FREE(s);
			retFlag = false;
		}
		else
		{
			g = srcSize;
			h = 0;
			while(g > 0 && !m_bCancelCopy)
			{
				i = 0;
				if (g > k)
					i = k;
				else
					i = (UINT)g;
				g -= i;
				m_RemainCopySize -= i;
				h += fread(s, 1, i, myIobuf);
				if (g_pDllsWrapper->AFCFileRefWrite(m_AfcConnection, myRef, s, i))
				{
					SAFE_FCLOSE(myIobuf);
					g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, myRef);
					SAFE_FREE(s);
					m_CopyFlag = 0;
					stopSynchInProgress(false);
					setErrorCode(11);
					setErrorMessage("error");
					SAFE_FCLOSE(myIobuf);
					return false;
				}
				setCopyStatus();
			}
			SAFE_FCLOSE(myIobuf);
			g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, myRef);
			SAFE_FREE(s);
			if (m_bCancelCopy)
			{
				removePath(dest);
				retFlag = false;
			}
			else if (h != srcSize)
			{
				m_CopyFlag = 0;
				stopSynchInProgress(false);
				setErrorCode(11);
				setErrorMessage("error");
				retFlag = false;
			}
		}
	}
	SAFE_FCLOSE(myIobuf);

	return retFlag;
}

bool CMobileDeviceWrapper::copyFilesystemRecursive(AFCConnectionRef conn, char* remoteBasepath, char* dirpath, char* dest, char* basepath, bool ignoreUserFiles, long level )
{
	INT64 i;
	char *val, *key, s[MAX_STR] = {0};
	bool flag, flag2, flag3;
	AFCDictionaryRef fileInfo;
	AFCDirectoryRef dir;
	char* dirent;
	char str[MAX_STR], str2[MAX_STR], str3[MAX_STR], str4[MAX_STR], str5[MAX_STR], str6[MAX_STR];


	if (!remoteBasepath || !dirpath || !dest || !basepath || !conn)
		return false;
	
	if (g_pDllsWrapper->AFCDirectoryOpen(conn, dirpath, &dir))
	{
		m_CopyFlag = 0;
		setErrorMessage("error");
		return false;
	}
	else
	{
		dirent = NULL;
		strcpy_s(str, sizeof(str), dirpath);
		strcpy_s(str2, sizeof(str2), dest);
		while (1)
		{
			if ( m_bCancelCopy)
				break;
			g_pDllsWrapper->AFCDirectoryRead(conn, dir, &dirent);
			if (!dirent)
				break;
			if (safe_strcmp(dirent, ".") && safe_strcmp(dirent, ".."))
			{
				i = safe_strlen(str);
				strcpy_s(str3, sizeof(str3), str);
				if ( str3[i - 1]  != '/' )
				{
					strcat_s(str3, sizeof(str3), "/");
				}
				strcat_s(str3, sizeof(str3), dirent);
				flag = false;
				if (flag)
				{
					continue;
				}
				else
				{
					if (g_pDllsWrapper->AFCFileInfoOpen(conn, str3, &fileInfo))
					{
						g_pDllsWrapper->AFCDirectoryClose(conn, dir);
						m_CopyFlag = 0;
						setErrorMessage("error");
						return false;
					}
					else
					{
						while ( 1 )
						{
							g_pDllsWrapper->AFCKeyValueRead(fileInfo, &key, &val);
							if ((!key) || (!val) )
								break;
							if (safe_strcmp(key, "st_ifmt"))
								continue;
							if (!safe_strcmp(val, "S_IFDIR"))
							{
								flag2 = false;
								if (ignoreUserFiles)
								{
									if ( !strncmp(str3, "/private/var/root/Media", 23) || !strncmp(str3, "/var/root/Media/private/var/root/Media", 46) || !strncmp(str3, "/var/root/Media/private/var/root/backup", 47))
									{
										flag2 = true;
									}
									else
									{
										if (!strncmp(str3, "/private/var/root/Library", 25) || !strncmp(str3, "/var/root/Library/private/var/root/Library", 50))
										{
											flag2 = true;
											i = safe_strlen(str2);
											strcpy_s(str4, sizeof(str4), str2);
											if (str4 [i - 1] != '/' )
											{
												strcat_s(str4, sizeof(str4), "/");
											}
											strcat_s (str4, sizeof(str4), "/private/var/root/Library");
											_mkdir (str4);
											memset (str4, 0, sizeof(str4));
											strcpy_s(str4, sizeof(str4), str2);
											if (str4[i - 1] !='/')
											{
												strcat_s(str4, sizeof(str4), "/");
											}
											strcat_s(str4, sizeof(str4), "/private/var/root/Library/Preferences");
											_mkdir(str4);
										}
									}
								}
								if (!flag2)
								{
									i = safe_strlen(str2);
									strcpy_s(str5, sizeof(str5), str2);
									if (str5[i - 1] != '\\')
									{
										strcat_s(str5, sizeof(str5), "\\");
									}
									strcat_s(str5, sizeof(str5), dirent);
									if (!convertUTF8ToUnicode(str5, s, sizeof(s)))
									{
										m_CopyFlag = 0;
										setErrorMessage("error");
										g_pDllsWrapper->AFCDirectoryClose(conn, dir);
										
										return false;
									}
									if (s[0]) _wmkdir((WCHAR*)s);
									if (!copyFilesystemRecursive(conn, remoteBasepath, str3, str5, basepath, ignoreUserFiles, level))
									{
										g_pDllsWrapper->AFCDirectoryClose(conn, dir);
										return false;
									}
								}
							}
							else if (!safe_strcmp(val, "S_IFREG"))
							{
								flag3 = false;
								if (ignoreUserFiles && !safe_strcmp(str3, "/com.apple.itunes.lock_sync"))
									flag3 = true;
								if (!flag3)
								{
									i = safe_strlen(str2);
									strcpy_s(str6, sizeof(str6), str2);
									if (str6[i - 1] != '\\')
									{
										strcat_s(str6, sizeof(str6), "\\");
									}
									strcat_s(str6, sizeof(str6), dirent);
									if (!copyFromDevice(str3, str6, level))
									{
										g_pDllsWrapper->AFCDirectoryClose(conn, dir);
										return false;
									}
								}
							}
						}
						g_pDllsWrapper->AFCKeyValueClose(fileInfo);
					}
				}
			}
		}
		g_pDllsWrapper->AFCDirectoryClose(conn, dir);
		return true;
	}
}

bool CMobileDeviceWrapper::copyLocalFilesFromFolderRecursively(char* srcPath, char* destFolder, bool start)
{
	BOOL flag;
	char* fileName;
	char *srcFileName;
	char destPath[MAX_FNAME] = {0};
	char newPath[MAX_FNAME] = {0};
	char searchStr[MAX_FNAME] = {0};
	HANDLE myHandle;
	WIN32_FIND_DATAA myFindData;

	if (!srcPath || !destFolder)
		return false;

	if (!isLocalDirectory(srcPath))
	{
		srcFileName = getFilenameFromPath(srcPath, '\\');
		if (!srcFileName)
			srcFileName = "";
		strcpy_s(destPath, sizeof(destPath), destFolder);
		strcat_s(destPath, sizeof(destPath), "\\");
		strcat_s(destPath, sizeof(destPath), srcFileName);
		return copyLocalFile(srcPath, destPath);
	}
	else
	{
		if (!start)
			_mkdir(destFolder);
		strcpy_s(searchStr, sizeof(searchStr), srcPath);
		strcat_s(searchStr, sizeof(searchStr), "\\*");
		myHandle = FindFirstFileA(searchStr, &myFindData);
		if (!myHandle)
			return false;
		flag = true;
		while(flag)
		{
			fileName = myFindData.cFileName;
			if (safe_strcmp(fileName, ".") != 0 && safe_strcmp(fileName, "..") != 0)
			{
				strcpy_s(newPath, sizeof(newPath), srcPath);
				strcat_s(newPath, sizeof(newPath), "\\");
				strcat_s(newPath, sizeof(newPath), fileName);
				strcpy_s(destPath, sizeof(destPath), destFolder);
				if (isLocalDirectory(newPath))
				{
					strcat_s(destPath, sizeof(destPath), "\\");
					strcat_s(destPath, sizeof(destPath), fileName);
				}
				if (!copyLocalFilesFromFolderRecursively(newPath, destPath, false))
				{
					return false;
				}
			}
			flag = FindNextFileA(myHandle, &myFindData);
		}
		FindClose(myHandle);
		return true;
	}
}

bool CMobileDeviceWrapper::removeLocalPathRecursively(char* path)
{
	BOOL flag;
	char* fileName;
	char newPath[MAX_FNAME] = {0};
	char searchStr[MAX_FNAME] = {0};
	HANDLE myHandle;
	WIN32_FIND_DATAA myFindData;

	if (!path)
		return false;

	if (isLocalDirectory (path))
	{	
		strcpy_s(searchStr, sizeof(searchStr), path);
		strcat_s(searchStr, sizeof(searchStr), "\\*");
		myHandle = FindFirstFileA(searchStr, &myFindData);
		if (!myHandle)
			return false;
		flag = true;
		while(flag)
		{
			fileName = myFindData.cFileName;
			if (safe_strcmp(fileName, ".") != 0 && safe_strcmp(fileName, "..") != 0)
			{
				strcpy_s(newPath, sizeof(newPath), path);
				strcat_s(newPath, sizeof(newPath), "\\");
				strcat_s(newPath, sizeof(newPath), fileName);
				if (!removeLocalPathRecursively(newPath))
				{
					return false;
				}
			}
			flag = FindNextFileA(myHandle, &myFindData);
		}
		FindClose(myHandle);
		if (!_rmdir(path))
			return true;
		else
			return false;
	}
	else
	{
		remove(path);
		return true;
	}
}

UINT64 CMobileDeviceWrapper::getLocalFolderSize(char* path)
{
	UINT64 size;
	BOOL flag;
	char* fileName;
	char newPath[MAX_FNAME];
	char searchStr[MAX_FNAME];
	HANDLE myHandle;
	WIN32_FIND_DATAA myFindData;

	if ( ! isLocalDirectory(path))
	{
		return getLocalSize(path);
	}
	else
	{
		size=0;
		strcpy_s(searchStr, MAX_FNAME, path);
		strcat_s(searchStr, MAX_FNAME, "\\*");
		myHandle=FindFirstFileA(searchStr, &myFindData);
		if (!myHandle)
			return false;
		flag=true;
		while(flag)
		{
			fileName=myFindData.cFileName;
			if (safe_strcmp(fileName, ".")!=0 && safe_strcmp(fileName, "..")!=0)
			{
				strcpy_s(newPath, MAX_FNAME, path);
				strcat_s(newPath, MAX_FNAME, "\\");
				strcat_s(newPath, MAX_FNAME, fileName);
				size+=getLocalFolderSize(newPath);
			}
			flag=FindNextFileA(myHandle, &myFindData);
		}
		FindClose(myHandle);
		return size;
	}
}

bool CMobileDeviceWrapper::copyToDevice(char *localPath, char *remotePath, int level)
{
	int k, p;
	bool flag;
	BOOL searchFlag;
	char* fileName;
	char newPath[MAX_FNAME] = {0};
	char newRemotePath[MAX_FNAME] = {0};
	char searchStr[MAX_FNAME] = {0};
	HANDLE myHandle;
	WIN32_FIND_DATAA myFindData;

	if (!localPath || !remotePath)
		return false;

	setErrorMessage("");
	level ++;
	if (level == 1)
	{
		m_CopyFlag = 1;
		m_bCancelCopy = 0;
		startSynchInProgress(false);
		m_TotalCopySize = getLocalSize(localPath);
		m_RemainCopySize = m_TotalCopySize;
	}
	if (m_bCancelCopy)
	{
		stopSynchInProgress(false);
		m_CopyFlag= 0;
		return false;
	}
	else
	{
		if (strlen(localPath) <= 0x104)
		{
			if (!isLocalDirectory(localPath))
			{
				flag = putFile(localPath, remotePath, level);
				if (level == 1)
				{
					stopSynchInProgress(false);
					m_CopyFlag= 0;
				}
				return flag;
			}
			else
			{
				if (!createDirectory(remotePath))
				{
					m_CopyFlag= 0;
					stopSynchInProgress(false);
					setErrorCode(0x0B);
					setErrorMessage("Can't create directory");
					return false;
				}
				else
				{
					p = strlen(localPath);
					k = strlen(remotePath);
					strcpy_s(newPath, sizeof(newPath), localPath);
					strcpy_s(newRemotePath, sizeof(newRemotePath), remotePath);
					if (newPath[p-1] != '\\')
					{
						strcat_s(newPath, sizeof(newPath), "\\");
						p++;
					}
					if (newRemotePath[k-1] != '/')
					{
						strcat_s(newRemotePath, sizeof(newRemotePath), "/");
						k++;
					}
					strcpy_s(searchStr, sizeof(searchStr), localPath);
					strcat_s(searchStr, sizeof(searchStr), "\\*");
					myHandle = FindFirstFileA(searchStr, &myFindData);
					if (!myHandle)
						return false;
					searchFlag = true;
					while(searchFlag)
					{
						if (m_bCancelCopy)
							break;
						fileName = myFindData.cFileName;
						if (safe_strcmp(fileName, ".") != 0 && safe_strcmp(fileName, "..") != 0)
						{
							if (sizeof(newPath) < p || sizeof(newRemotePath) < k)
								return false;

							strcpy_s(newPath + p, sizeof(newPath) - p, fileName);
							strcpy_s(newRemotePath + k, sizeof(newRemotePath) - k, fileName);
							if (!copyToDevice(newPath, newRemotePath, level))
							{
								return false;
							}
						}
						searchFlag = FindNextFileA(myHandle, &myFindData);
					}
					FindClose(myHandle);
					if (level == 1)
					{
						m_CopyFlag = 0;
						stopSynchInProgress(false);
						if (!m_bCancelCopy)
							return true;
						else
							return false;
					}
					else
						return true;
				}
			}
		}
		else
		{
			stopSynchInProgress(false);
			m_CopyFlag = 0;
			setErrorCode(0xB);
			setErrorMessage("error");
		}
		return false;
	}
}

char* CMobileDeviceWrapper::convertCStringToWString(char *str, char *dst, int dstlen)
{
	int i, k;
	if (!str || !dst)
		return NULL;

	k = (int) (dstlen / 3);
		
	for(i = 0; i < k; i++)
	{
		dst[2 * i] = str[i];
		dst[2 * i + 1] = '\0';
	}
	dst[2 * k] = '\0';
	dst[2 * k + 1]='\0';
	
	return dst;
}

char* CMobileDeviceWrapper::convertStringToHex(char* src, char *dest, int destlen)
{
	char ctable[] = "0123456789abcdef";
	byte k;
	int i, len;

	if (!src)
		return NULL;
	len = safe_strlen(src);

	if (destlen < (2 * len + 1))
		return dest;
	
	for(i = 0; i < len; i++)
	{
		k = (byte) src[i];
		dest[i * 2] = ctable[k / 16];
		dest[i * 2 + 1] = ctable[k % 16];
	}
	dest[len * 2] = '\0';


	return dest;
}

char* CMobileDeviceWrapper::convertHexToString(char *src, char *dest, int destlen)
{
	byte k1, k2, k;
	int i;

	if (!src || !dest)
		return NULL;

	int len = safe_strlen(src);

	if ((len/2 + 1) > destlen)
		return dest;

	for(i = 0; i < len/2; i++)
	{
		if (src[i * 2] <= '9')
			k1 = src[i * 2] - '0';
		else
			k1 = src[i * 2] - 'a' + 10;
		if (src[i * 2 + 1] <= '9')
			k2 = src[i * 2 + 1] -'0';
		else
			k2 = src[i * 2 + 1] - 'a' + 10;
		k = k1 * 16 + k2;
		dest[i] = (char)k;
	}
	dest[len/2] = '\0';


	return dest;
}

bool CMobileDeviceWrapper::getBackupList(int backup_flag, char** list, _tag_backup_count** backup_counts, int* count)
{
	return false;

	HANDLE myHandle;
	WIN32_FIND_DATAA myFindData;
	_tag_backup_count* backup_count;
	int i, k, n;
	char* fileNameHex;
	char fileNameStr[MAX_FNAME] = {0}, filePath[MAX_FNAME] = {0}, searchStr[MAX_FNAME] = {0};
	BOOL searchFlag;
	char buffer[200];
	FILE* file;

	sprintf_s(searchStr, MAX_FNAME, "%s\\*", m_BackupFolderPath);
	myHandle=FindFirstFileA(searchStr, &myFindData);
	searchFlag=true;
	k=0;
	while(searchFlag)
	{
		fileNameHex=myFindData.cFileName;
		if (safe_strcmp(fileNameHex, ".")!=0 && safe_strcmp(fileNameHex, "..")!=0)
		{
			k++;

		}
		searchFlag=FindNextFileA(myHandle, &myFindData);
	}
	FindClose(myHandle);
	if (k==0)
	{
		*count=0;
		return true;
	}
	*list=(char *)malloc(k*MAX_FNAME);
	backup_count=(_tag_backup_count*)malloc(k*sizeof(_tag_backup_count));
	myHandle=FindFirstFileA(searchStr, &myFindData);
	searchFlag=true;
	i=0;
	while(searchFlag)
	{
		fileNameHex=myFindData.cFileName;
		if (safe_strcmp(fileNameHex, ".")!=0 && safe_strcmp(fileNameHex, "..")!=0)
		{
			sprintf_s(filePath, MAX_FNAME, "%s\\%s", m_BackupFolderPath, fileNameHex);
			file = utf8_fopen(filePath, "rb");
			n=fread(buffer, 1, 200, file);
			if (n!=200)
			{
				SAFE_FCLOSE(file);
				searchFlag = FindNextFileA(myHandle, &myFindData);
				continue;
			}
			if (buffer[17]!=(char)backup_flag)
			{
				SAFE_FCLOSE(file);
				searchFlag = FindNextFileA(myHandle, &myFindData);
				continue;
			}
			convertHexToString(fileNameHex, fileNameStr, sizeof(fileNameStr));
			strcpy_s(*list + i * MAX_FNAME, MAX_FNAME, fileNameStr);
			writeStringInInt(buffer+60, &(backup_count[i].music_count));
			writeStringInInt(buffer+64, &(backup_count[i].video_count));
			//			writeStringInInt(buffer+68, &(backup_count[i].camera_roll_count));
			writeStringInInt(buffer+72, &(backup_count[i].photo_lib_count));
			writeStringInInt(buffer+76, &(backup_count[i].contact_count));
			writeStringInInt(buffer+80, &(backup_count[i].sms_count));
			writeStringInInt(buffer+84, &(backup_count[i].note_count));
			i++;
			SAFE_FCLOSE(file);
		}
		searchFlag = FindNextFileA(myHandle, &myFindData);
	}
	*count=i;
	*backup_counts=backup_count;
	return true;
}

bool CMobileDeviceWrapper::restore(int backup_flag, char* backupName)
{
	char srcFileName[MAX_FNAME];
	char srcFilePath[MAX_FNAME];
	char targetDirPath[MAX_FNAME];
	char sourceDeviceID[41];
	char* buffer;
	char* buffer2;
	char fileName[41];
	char filePath[MAX_FNAME];
	int fileSize, fileSize2;
	int i, k, offset;
	int fileCount;
	FILE* file;
	FILE* file2;

	convertStringToHex(backupName, srcFileName, sizeof(srcFileName));
	sprintf_s(srcFilePath, MAX_FNAME, "%s\\%s", m_BackupFolderPath, srcFileName);
	file = utf8_fopen(srcFilePath, "rb");
	fileSize=(int)getLocalSize(srcFilePath);
	buffer=(char *)malloc(fileSize);
	fread(buffer, 1, fileSize, file);
	if (strncmp(buffer, "IOS Helper", 10)!=0)
		return false;
	fileCount=(byte)buffer[19]*256+(byte)buffer[18];
	memcpy(sourceDeviceID, buffer+20, 40);
	sourceDeviceID[40]='\0';
	sprintf_s(targetDirPath, MAX_FNAME, "%s\\%s", m_ITunesBackupFolderPath, sourceDeviceID);
	_mkdir(targetDirPath);
	offset=200+fileCount*48;
	for(i=0;i<fileCount;i++)
	{
		fileSize2=0;
		writeStringInInt(buffer+200+i*48, &k);
		fileSize2=(UINT64)k;
		buffer2=(char *)malloc(fileSize2);
		memcpy(fileName, buffer+200+i*48+4, 40);
		fileName[40]='\0';
		sprintf_s(filePath, MAX_FNAME, "%s\\%s", targetDirPath, fileName);
		memcpy(buffer2, buffer+offset, fileSize2);
		file2 = utf8_fopen(filePath, "w+b");
		fwrite(buffer2, 1, fileSize2, file2);
		SAFE_FCLOSE(file2);
		free(buffer2);
		offset+=(int)fileSize2;
	}
	SAFE_FCLOSE(file);
	free(buffer);

	if (backup_flag == BKRST_ALL)
	{
		if (restoreFromBackup(sourceDeviceID))
		{
			removeLocalPathRecursively(targetDirPath);
			return true;
		}
		else
		{
			return false;
		}
	}
	return true;
}

int CMobileDeviceWrapper::syncEntityContact(uint32_t socket, char* data,int len)
{
	//void* data;
	///data->getName();
	int nRet = ERR_OK;	

	plist_t _node = NULL;
	
	plist_from_xml(data, len, &_node);
	
	NO_NULL_GOTO_M(SendMsgMobile(socket, _node, true), LOC_COMMON_END_M);
LOC_COMMON_END_M:
	return nRet;
}

void CMobileDeviceWrapper::writeIntInString(int value, char* str)
{
	byte b;
	for(int i=0;i<4;i++)
	{
		b=(byte)(value%256);
		str[i]=(char)b;
		value=value/256;
	}
}

void CMobileDeviceWrapper::writeStringInInt(char* value, int* dest)
{
	*dest=0;
	for(int i=3;i>=0;i--)
	{	
		*dest*=256;
		*dest+=(byte)value[i];
	}
}

__CFDictionary* CMobileDeviceWrapper::getCFValue(char* key, char* domain)
{
	__CFDictionary* value_str = NULL;
	__CFString* key_str = NULL;
	__CFString*	key_domain = NULL;
	if(key)
	{
		
		key_str = g_pDllsWrapper->__CFStringMakeConstantString(key);
		if(domain)
			key_domain = g_pDllsWrapper->__CFStringMakeConstantString(domain);
		
		value_str = (__CFDictionary*)g_pDllsWrapper->AMDeviceCopyValue(m_Device,key_domain,key_str);
		//if(key_domain)			
		//	g_pDllsWrapper->CFRelease(key_domain);
		//g_pDllsWrapper->CFRelease(key_str);
	}
	return value_str;
}


char* CMobileDeviceWrapper::getStringFromCFString(__CFDictionary* value_str)
{
	char* temp;
	int len = 0;
	if (value_str && g_pDllsWrapper->CFGetTypeID(value_str) == g_pDllsWrapper->CFStringGetTypeID())
	{
		len=g_pDllsWrapper->CFStringGetMaximumSizeForEncoding(g_pDllsWrapper->CFStringGetLength(value_str),0x8000100);
		temp=(char*)malloc(len+1);
		g_pDllsWrapper->CFStringGetCString((__CFStringRef)value_str,temp,len+1,0x8000100);				
	}
	else
	{
		temp = NULL;
	}
	return temp;
}


char* CMobileDeviceWrapper::getNumArrayFromCFString(__CFDictionary* value_str)
{
	
	int len = 0;
	
	if (value_str && g_pDllsWrapper->CFGetTypeID(value_str) == g_pDllsWrapper->CFArrayGetTypeID())
	{
		std::string res = "";
		int count = g_pDllsWrapper->CFArrayGetCount(value_str);
		for ( int i = 0; i < count; i++ )
		{
			__CFDictionary * ar = g_pDllsWrapper->CFArrayGetValueAtIndex(value_str, i);
			if ( g_pDllsWrapper->CFNumberGetTypeID() == g_pDllsWrapper->CFGetTypeID(ar))
			{
				int curval=-1;
				g_pDllsWrapper->CFNumberGetValue(ar,	3,  (void*)&curval);
				char a[20];
				sprintf_s(a,20,"%d ",curval);
				res += a;
			}

		}
		
		//len=g_pDllsWrapper->CFStringGetMaximumSizeForEncoding(g_pDllsWrapper->CFStringGetLength(value_str),0x8000100);
		//temp=(char*)malloc(len+1);
		//g_pDllsWrapper->CFStringGetCString(value_str,temp,len+1,0x8000100);			
		char * temp = (char*)malloc(res.length()+1);
		
		memcpy(temp, res.c_str(), res.length());
		temp[res.length()]=0;
		return temp;
	}
	else
	{
		return NULL;
	}

}

bool CMobileDeviceWrapper::getBooleanFromCFString(__CFDictionary* value_str)
{
	bool ret_flag;
	if(value_str && g_pDllsWrapper->CFGetTypeID(value_str) == g_pDllsWrapper->CFBooleanGetTypeID() )
	{
		ret_flag = g_pDllsWrapper->CFBooleanGetValue(value_str);
	}
	else
	{
		ret_flag = false;
	}
	return ret_flag;
}


int CMobileDeviceWrapper::getIntegerFromCFString(__CFDictionary* value_str)
{
	int ret_val = -1;	
	if(value_str && g_pDllsWrapper->CFGetTypeID(value_str) == g_pDllsWrapper->CFNumberGetTypeID() )
	{
		g_pDllsWrapper->CFNumberGetValue(value_str,3,  (void*)&ret_val);
	}
	else
	{
		ret_val = -1;
	}
	return ret_val;
}
__int64 CMobileDeviceWrapper::getInt64FromCFString(__CFDictionary* value_str)
{
	__int64 ret_val = -1;
	
	if(value_str && g_pDllsWrapper->CFGetTypeID(value_str) == g_pDllsWrapper->CFNumberGetTypeID()  )
	{
		
		g_pDllsWrapper->CFNumberGetValue(value_str, 4,  (void*)&ret_val);
	}
	else
	{
		ret_val = -1;
	}
	return ret_val;
}


//Current Battery Capacitys
int CMobileDeviceWrapper::getBatteryCurrentCapacity(void){
	return this->m_nBatteryCurrentCapacity;
}

//Battery Charging State	
bool CMobileDeviceWrapper::getBatteryIsCharging(void){
	return this->m_bBatteryIsCharging;
}


//Getting Total System Capacity
__int64 CMobileDeviceWrapper::getTotalSystemCapacity(void){
	return this->m_TotalSystemCapacity;
}

//Getting Total System Available Capacity
__int64 CMobileDeviceWrapper::getTotalSystemAvaiable(void){
	return this->m_TotalSystemAvaiable;
}

//Getting Hardware Model
char*	CMobileDeviceWrapper::getDeviceHardwareModel(void){
	return this->m_DeviceHardwareModel;
}

//Getting Device Color
char*	CMobileDeviceWrapper::getDeviceColor(void){
	return this->m_DeviceColor;
}		

//Getting Region Infor
char*	CMobileDeviceWrapper::getDeviceRegionInfo(void){
	return this->m_DeviceRegionInfo;
}

//Getting Cpu Archtecture
char*	CMobileDeviceWrapper::getDeviceCpuArchitecture(void){
	return this->m_DeviceCpuArchitecture;
}
//Getting Bluetooth Address
char*	CMobileDeviceWrapper::getDeviceBluetoothAddress(void){
	return this->m_DeviceBluetoothAddress;
}


//Getting Firmware Version
char*	CMobileDeviceWrapper::getDeviceFirmwareVersion(void){
	return this->m_DeviceFirmwareVersion1;
}


//Getting Activation State
char*	CMobileDeviceWrapper::getDeviceActivationState(void){
	return this->m_DeviceActivationState;  
}
//Getting MLB Serial Number
char*	CMobileDeviceWrapper::getDeviceMLBSerialNumber(void){
	return this->m_DeviceMLBSerialNumber; 
}
//Getting Password Protected
bool	CMobileDeviceWrapper::getPasswordProtected(void){
	return this->m_bPasswordProtected; 
}
//Getting Production SOC
bool	CMobileDeviceWrapper::getProductionSOC(void){
	return this->m_bProductionSOC; 
}
//Getting Time Zone
char*	CMobileDeviceWrapper::getDeviceTimeZone(void){
	return this->m_DeviceTimeZone; 
}
//Getting Keyboard
char*	CMobileDeviceWrapper::getDeviceKeyBoard(void){
	return this->m_DeviceKeyBoard;
}




char* CMobileDeviceWrapper::getDeviceUniqueID(void)
{
	return m_DeviceUniqueDeviceId;
}


char* CMobileDeviceWrapper::getDeviceModelNumber(void)
{
	return m_DeviceModelNumber;
}

bool CMobileDeviceWrapper::getCurrentDeviceTimePlist(plist_t *plist)
{
	int64_t intervalSince1970 = 0;
	//int64_t timeoffset = 0;
	SYSTEMTIME orgDate;
	//SYSTEMTIME newDate;
	double currentVal, org1970Val, org2001Val;

	g_pDllsWrapper->AMDeviceStartSession(m_Device);
	intervalSince1970 = getInt64FromCFString(getCFValue("TimeIntervalSince1970", NULL));
	//timeoffset = getInt64FromCFString(getCFValue("TimeZoneOffsetFromUTC", NULL));
	g_pDllsWrapper->AMDeviceStopSession(m_Device);
	
	orgDate.wYear = 1970;
	orgDate.wMonth = 1;
	orgDate.wDay = 1;
	orgDate.wHour = 0;
	orgDate.wMinute = 0;
	orgDate.wSecond = 0;
	orgDate.wDayOfWeek = 0;
	orgDate.wMilliseconds = 0;
	SystemTimeToVariantTime(&orgDate, &org1970Val);
	double newVal = org1970Val + (double)(intervalSince1970 + 0) / 86400;
//	VariantTimeToSystemTime(newVal, &newDate);

	orgDate.wYear = 2001;
	orgDate.wMonth = 1;
	orgDate.wDay = 1;
	orgDate.wHour = 0;
	orgDate.wMinute = 0;
	orgDate.wSecond = 0;
	orgDate.wDayOfWeek = 1;
	orgDate.wMilliseconds = 0;
	SystemTimeToVariantTime(&orgDate, &org2001Val);
	

	*plist = plist_new_date((int32_t)((newVal - org2001Val) * 86400), 0);
	return true;
}

//#include "plist_Mod.h"
typedef int (*grappa_func)(DWORD*, DWORD*, DWORD*, DWORD* );
grappa_func G_Func = NULL;


//rjw
void CMobileDeviceWrapper::TestSend()
{
	plist_t normalPlist = NULL;
//	normal_send(&normalPlist);


 	plist_t pHostInfo = NULL;
 //	GetHostPlist(&pHostInfo);


	if (!StartServiceAtc())
		return;

	SendMsgMobile((uint32_t)m_sk_atc, normalPlist, true);
	SendMsgMobile((uint32_t)m_sk_atc, pHostInfo, true);

	plist_t outPl = NULL;
	char *bufRecv = (char*)malloc(2000);
	DWORD nPacket = 0;
	int nlen = recv((SOCKET)m_sk_atc, (char*)&nPacket, sizeof(nPacket), 0);
	if ( nPacket > 0 )
	{
		nlen = recv((SOCKET)m_sk_atc, bufRecv, nPacket, 0);
		if(nlen == nPacket)
		{
			plist_from_bin(bufRecv, (uint32_t)nPacket, &outPl);
		}
	}
}

//rjw
int CMobileDeviceWrapper::SendPlistMsgLE(HSOCKET hSock, plist_t plistSend)
{
	char *content = NULL;
	uint32_t length = 0;
	int nlen = 0;
	int bytes = 0;

	plist_to_bin(plistSend, &content, &length);
	COND_RETURN(!content, ERR_INVALID_PARAM);
	
	nlen = send(hSock, (const char*)&length, sizeof(length), 0);
	COND_FREE_RETURN(nlen != sizeof(length), content, ERR_INVALID_SOCKET);

	nlen = send(hSock, content, length, 0);
	COND_FREE_RETURN(nlen != length, content, ERR_INVALID_SOCKET);	

#ifdef RJW_DEBUG
	EnterCriticalSection(&m_csSock);
	if ( m_rjwTest == 0 )
	{
		CreateDirectoryA("C:\\temp1", NULL);
		WIN32_FIND_DATAA findData;
		memset(&findData, 0, sizeof(WIN32_FIND_DATAA));

		HANDLE hf = NULL;
		while (hf != INVALID_HANDLE_VALUE)
		{
			hf = FindFirstFileA("C:\\temp1\\*.xml", &findData);
			if ( hf != INVALID_HANDLE_VALUE )
			{
				//CloseHandle(hf);
				char filename[100];
				sprintf(filename, "C:\\temp1\\%s", findData.cFileName);
				DeleteFileA(filename);
			}
		}
	}

	if ( m_rjwTest >= 0 )
	{
		char aPath[0x1000];
		sprintf_s(aPath, "c:\\temp1\\%d_Send.xml", m_rjwTest);
		plist_to_file(plistSend, aPath);
		m_rjwTest++;
	}
	LeaveCriticalSection(&m_csSock);
#endif

	SAFE_FREE(content);

	return ERR_OK;
}

int CMobileDeviceWrapper::SendPlistMsgAtc(plist_t plistSnd)
{
	if (!StartServiceAtc())
		return ERR_START_SERVICE;

	COND_RETURN(!m_sk_atc, ERR_START_SERVICE);

	return SendMsgMobile(m_sk_atc, plistSnd);
}


int CMobileDeviceWrapper::RecvPlistMsgAtc(plist_t *plistRcv)
{
	if (!StartServiceAtc())
		return ERR_START_SERVICE;

	COND_RETURN(!m_sk_atc, ERR_START_SERVICE);
	
	int nRet = RecvMsgMobile(m_sk_atc, plistRcv);
	if ( !nRet && *plistRcv && IsIdleExit(*plistRcv) )
	{
		return ERR_INVALID_IDLEEXIT;
	}
	return nRet;
}

int CMobileDeviceWrapper::RecvPlistMsgAtcWithCheckSyncFinishPlist(plist_t *plistRcv)
{
	OutPutStringToFile("RecvPlistMsgAtcWithCheckSyncFinishPlist 1");

	if (!StartServiceAtc())
		return ERR_START_SERVICE;

	OutPutStringToFile("RecvPlistMsgAtcWithCheckSyncFinishPlist 2");
	COND_RETURN(!m_sk_atc, ERR_START_SERVICE);

	OutPutStringToFile("RecvPlistMsgAtcWithCheckSyncFinishPlist 3");
	int nRet = RecvMsgMobile(m_sk_atc, plistRcv);
	OutPutStringToFile("RecvPlistMsgAtcWithCheckSyncFinishPlist 4");
	if ( !nRet && *plistRcv && IsIdleExit(*plistRcv) )
	{
		return ERR_INVALID_IDLEEXIT;
	}

	OutPutStringToFile("RecvPlistMsgAtcWithCheckSyncFinishPlist 5");
	int nValue = FromPlist_IsSyncFinished(*plistRcv);
	OutPutStringToFile("RecvPlistMsgAtcWithCheckSyncFinishPlist 6");
	if ( nValue > 0 )
		return ERR_SYNCFINISHED;
	else if ( nValue < 0 )
		return ERR_SYNC_FAILED;

	return nRet;
}

int CMobileDeviceWrapper::SendPlistMsgMS(plist_t plistSnd)
{
	return SendMsgMobile(m_sk_mobile, plistSnd, true);
}

int CMobileDeviceWrapper::RecvPlistMsgMS(plist_t *plistRcv)
{
	return RecvMsgMobile(m_sk_mobile, plistRcv, true);
}

int CMobileDeviceWrapper::SendPlistMsgInstall(plist_t plistSnd)
{
	return SendMsgMobile(m_sk_installation, plistSnd, true);
}

int	CMobileDeviceWrapper::RecvPlistMsgInstall(plist_t *plistRcv)
{
	return RecvMsgMobile(m_sk_installation, plistRcv, true);
}

int CMobileDeviceWrapper::SendPlistMsgSpringBoard(plist_t plistSnd)
{
	return SendMsgMobile(m_sk_springboard, plistSnd, true);
}

int	CMobileDeviceWrapper::RecvPlistMsgSpringBoard(plist_t *plistRcv)
{
	return RecvMsgMobile(m_sk_springboard, plistRcv, true);
}

int CMobileDeviceWrapper::RecvPlistMsgLE(HSOCKET hSock, plist_t *plistRecv)
{
	char *pData = NULL;
	long nSizePacket = 0;
	int nlen = 0;

// 	if (!StartServiceAtc())
// 		return ERR_START_SERVICE;

	COND_RETURN(!hSock, ERR_START_SERVICE);

	nlen = recv(hSock, (char*)&nSizePacket, sizeof(nSizePacket), 0);

	COND_RETURN( nlen != sizeof(nSizePacket) || !nSizePacket, ERR_INVALID_SOCKET );	


	pData = (char*)malloc(nSizePacket);
	char *pCurData = pData;
	long nSizeRemain = nSizePacket;
	int nTotalSize = 0;
	while ( nSizeRemain > 0 )
	{
		int nSizeSub = 0;
		nlen = recv(hSock, pCurData, nSizeRemain, 0);		
		nSizeRemain -= nlen;
		pCurData += nlen;
		nTotalSize += nlen;

		if ( !nlen )
			break;
	}

	COND_FREE_RETURN( nSizeRemain > 0, pData, ERR_INVALID_SOCKET )
	COND_FREE_RETURN( memcmp(pData, "bplist00", 8), pData, ERR_INVALID_PACKET )

	
	if ( *plistRecv != NULL )
		nSizePacket = NULL;

	plist_from_bin(pData, (uint32_t)nSizePacket, plistRecv);

#ifdef RJW_DEBUG

	EnterCriticalSection(&m_csSock);
	if ( m_rjwTest == 0 )
	{
		CreateDirectoryA("C:\\temp1", NULL);
		WIN32_FIND_DATAA findData;
		memset(&findData, 0, sizeof(WIN32_FIND_DATAA));

		HANDLE hf = NULL;
		while (hf != INVALID_HANDLE_VALUE)
		{
			hf = FindFirstFileA("C:\\temp1\\*.xml", &findData);
			if ( hf != INVALID_HANDLE_VALUE )
			{
				//CloseHandle(hf);
				char filename[100];
				sprintf(filename, "C:\\temp1\\%s", findData.cFileName);
				DeleteFileA(filename);
			}
		}
	}

	if ( m_rjwTest >= 0 )
	{
		char aPath[0x1000];
		sprintf_s(aPath, "c:\\temp1\\%d_Recv.xml", m_rjwTest);
		plist_to_file(*plistRecv, aPath);
		m_rjwTest++;
	}
	LeaveCriticalSection(&m_csSock);
#endif

	SAFE_FREE(pData);
	return ERR_OK;
}

int CMobileDeviceWrapper::SendMsgMobile(uint32_t socket, plist_t _node, bool bigEndian)
{
	char *content = NULL;
	uint32_t length = 0;
	uint32_t nlen = 0;
	int bytes = 0;
	//OutPutStringToFile("Music Send 6A - 1");

	//if (binary_flag) {
		plist_to_bin(_node, &content, &length);
		OutPutStringToFile("Music Send Bin %x", *(DWORD*)content);
	//} else {
	//	plist_to_xml(_node, &content, &length);
	//}
	//	OutPutStringToFile("Music Send 6A - 2");

	if ( bigEndian )
		nlen = exchangeInt(length);
	else
		nlen = length;

	if ( !nlen )	return ERR_INVALID_PACKET;


	SOCKET sock = (SOCKET)socket;

	bytes = send(sock, (const char*)&nlen, sizeof(nlen), 0 );
	if(bytes != sizeof(nlen))
		return ERR_INVALID_SOCKET;

	//OutPutStringToFile("Music Send 6A - 4");
	bytes = send(sock, (const char*)content, length, 0 );
	if ( bytes != length )
		return ERR_INVALID_SOCKET;
	
	Sleep(1);

#ifdef RJW_DEBUG
	EnterCriticalSection(&m_csSock);
	if ( m_rjwTest == 0 )
	{
		CreateDirectoryA("C:\\temp1", NULL);
		WIN32_FIND_DATAA findData;
		memset(&findData, 0, sizeof(WIN32_FIND_DATAA));

		HANDLE hf = NULL;
		while (hf != INVALID_HANDLE_VALUE)
		{
			hf = FindFirstFileA("C:\\temp1\\*.xml", &findData);
			if ( hf != INVALID_HANDLE_VALUE )
			{
				//CloseHandle(hf);
				char filename[100];
				sprintf(filename, "C:\\temp1\\%s", findData.cFileName);
				DeleteFileA(filename);
			}
		}
	}

	//OutPutStringToFile("Music 6A - 5");
	if ( m_rjwTest >= 0 )
	{
		char aPath[0x1000];
		OutPutStringToFile("Send : %d", m_rjwTest);
		sprintf_s(aPath, "c:\\temp1\\%d_Send.xml", m_rjwTest);
		plist_to_file(_node, aPath);
		m_rjwTest++;
	}
	LeaveCriticalSection(&m_csSock);
#endif
	OutPutStringToFile("Music Send FREE %x", *(DWORD*)content);

	SAFE_FREE(content);
	return ERR_OK;
}

int CMobileDeviceWrapper::RecvMsgMobile(uint32_t socket, plist_t * _node, bool bigEndian)
{
	int nRet = ERR_OK;
	int pktlen = 0;
	int bytes = 0;
	SOCKET sock = (SOCKET)socket;
	bytes = recv(sock, (char*)&pktlen, sizeof(pktlen),0);
	if (bytes < 4) 
	{
		// initial read failed
		return ERR_INVALID_SOCKET;
	}

	if ( bigEndian )
		pktlen = htonl(pktlen);	

	if(pktlen < (1<<24))
	{
		int curlen = 0;
		char *content = NULL;		
		content = (char*)malloc(pktlen + 1);
		memset((void*)content, 0, pktlen);
		//bytes = recv(sock, content,  pktlen+sent_len, 0);
		while (curlen < pktlen) {
			bytes = recv(sock, content+curlen,  pktlen-curlen, 0);
			if (bytes <= 0) {
				nRet = ERR_INVALID_SOCKET;
				break;
			}			
			curlen += bytes;
		}

		if ( nRet )
		{
			free(content);
			return nRet;
		}

		char* new_content = NULL;

		new_content = content;
		//plist_t nodearr = NULL;
		//nodearr = plist_new_array();
		if (!memcmp(new_content, "bplist00", 8)) {
				plist_from_bin(new_content, pktlen, _node);
			//_node=&nodearr;
		} else {
			for (bytes = 0; bytes < pktlen-1; bytes++) {
				if ((content[bytes] < 0x20) && (content[bytes] != 0x09) && (content[bytes] != 0x0a) && (content[bytes] != 0x0d))
					content[bytes] = 0x20;
			}
			plist_from_xml(content, pktlen, _node);
		}

#ifdef RJW_DEBUG

		EnterCriticalSection(&m_csSock);
		if ( m_rjwTest == 0 )
		{
			CreateDirectoryA("C:\\temp1", NULL);
			WIN32_FIND_DATAA findData;
			memset(&findData, 0, sizeof(WIN32_FIND_DATAA));

			HANDLE hf = NULL;
			while (hf != INVALID_HANDLE_VALUE)
			{
				hf = FindFirstFileA("C:\\temp1\\*.xml", &findData);
				if ( hf != INVALID_HANDLE_VALUE )
				{
					//CloseHandle(hf);
					char filename[100];
					sprintf(filename, "C:\\temp1\\%s", findData.cFileName);
					DeleteFileA(filename);
				}
			}
		}

		if ( m_rjwTest >= 0 )
		{
			char aPath[0x1000];
			sprintf_s(aPath, "c:\\temp1\\%d_Recv.xml", m_rjwTest);

			OutPutStringToFile("Recv : %d", m_rjwTest);

			plist_to_file(*_node, aPath);
			m_rjwTest++;
		}
		LeaveCriticalSection(&m_csSock);
#endif

		free(content);
		content = NULL;
	}else
	{
		return ERR_INVALID_SOCKET;
	}
	return nRet;
}

int CMobileDeviceWrapper::exchangeInt(int a)
{
	char* buf = (char*)&a;
	int ret_val = 0;
	char buf_a[4] = {0};
	buf_a[0] = buf[3];
	buf_a[1] = buf[2];
	buf_a[2] = buf[1];
	buf_a[3] = buf[0];
	ret_val = *((int*)(buf_a));	
	return ret_val;
}



void CMobileDeviceWrapper::finishContactSync(uint32_t socket)
{
	int nRet = ERR_OK;
	plist_t msg1 = NULL;
	plist_t response_type_node = NULL;
	char *response_type = NULL;
	int sent_len = 0;
	SOCKET sock = (SOCKET)socket;
	msg1 = plist_new_array();
	plist_array_append_item(msg1, plist_new_string("SDMessageFinishSessionOnDevice"));
	plist_array_append_item(msg1, plist_new_string("com.apple.Contacts"));
	//sent_len = SendMsgMobile(sock, msg1, true);
	
	NO_NULL_GOTO_M(SendMsgMobile(sock, msg1, true), LOC_COMMON_END_M);
	
	plist_t msg2 = NULL;	

	NO_NULL_GOTO(RecvMsgMobile(sock, &msg2, true), LOC_COMMON_END_M);
LOC_COMMON_END_M:
	plist_safe_free(msg1);
	plist_safe_free(msg2);
	//plist_safe_free(msg2);
	
}

bool CMobileDeviceWrapper::syncPersonContact(char* xml_data, int len, uint32_t socket)
{
	if(!xml_data)
		return false;
	char* xml_data_find = NULL;
	char* xml_data_src = xml_data;
	char* data = NULL;
	int size = 0;
	
		size = safe_strlen(xml_data_src);
		data = (char*)malloc(size+1);
		memcpy(data,xml_data_src,size);
//		data[size] = 0;
		syncEntityContact(socket, data, size);
		Sleep(10);
		free(data);
		xml_data_src = xml_data_find + 4;
//	}	
	
	return true;
}
uint32_t CMobileDeviceWrapper::getValidSocket(void)
{
	g_pDllsWrapper->AMDeviceStartSession(m_Device);
	void * myhandle = NULL;
	int aa = g_pDllsWrapper->AMDeviceSecureStartService(m_Device,g_pDllsWrapper->__CFStringMakeConstantString(SYNC_SERVICE), NULL,&myhandle);
	if(!aa)
	{
		uint32_t sock = g_pDllsWrapper->AMDServiceConnectionGetSocket((void**)(myhandle));		
		return sock;		
	}else
	{
		return -1;
	}
}
int CMobileDeviceWrapper::restoreAllContact(char* dir_path)
{
	g_pDllsWrapper->AMDeviceStartSession(m_Device);
	void * myhandle = NULL;

	int aa = g_pDllsWrapper->AMDeviceSecureStartService(m_Device,g_pDllsWrapper->__CFStringMakeConstantString(SYNC_SERVICE), NULL,&myhandle);
	if(!aa)
	{
		//g_pDllsWrapper->AFCConnectionOpen(m_Handle,0,&m_AfcConnection);

		uint32_t sock = g_pDllsWrapper->AMDServiceConnectionGetSocket((void**)(myhandle));
		
		if(sock >0)
		{
			startSync(sock);
			clearAllContacts(sock);
			finishContactSync(sock);
			getContactData(dir_path, sock);
			
			g_pDllsWrapper->AMDeviceStopSession(m_Device);

		}else
		{
			g_pDllsWrapper->AMDeviceStopSession(m_Device);
			return false;
		}
	}else
	{
		g_pDllsWrapper->AMDeviceStopSession(m_Device);
		return false;
	}
	

	
	return true;
}

int CMobileDeviceWrapper::clearAllContacts(uint32_t socket)
{
	int nRet = ERR_OK;
	plist_t msg = NULL;
	plist_t response_type_node = NULL;
	char *response_type = NULL;

	msg = plist_new_array();
	plist_array_append_item(msg, plist_new_string("SDMessageClearAllRecordsOnDevice"));
	plist_array_append_item(msg, plist_new_string("com.apple.Contacts"));
	plist_array_append_item(msg, plist_new_string(IDM_PARAM_END));

	NO_NULL_GOTO_M(SendMsgMobile(socket, msg, true), LOC_COMMON_END_M);
	//plist_safe_free(msg);
	plist_t a;
	NO_NULL_GOTO_M(RecvMsgMobile(socket, &a, true), LOC_COMMON_END_M);
	msg = NULL;
	
	
	finishContactSync(socket);
	
LOC_COMMON_END_M:

	return nRet;
}
int CMobileDeviceWrapper::startSync(uint32_t socket)
{
	int nRet = ERR_OK;
	char *content = NULL;
	uint32_t length = 0;
	uint32_t recv_len=0;
	
	plist_t _node = plist_new_array();
	plist_array_append_item(_node, plist_new_string("DLMessageVersionExchange"));
	plist_array_append_item(_node, plist_new_string("DLVersionsOk"));
	plist_array_append_item(_node, plist_new_uint(300));
	NO_NULL_GOTO_M(SendMsgMobile(socket, _node, true), LOC_COMMON_END_M);
	if (_node)
	{
		//plist_safe_free(_node);
		//_node = NULL;
	}
	//plist_t _node1=plist_new_array();

	_node = plist_new_array();
	plist_array_append_item(_node, plist_new_string("SDMessageSyncDataClassWithDevice"));
	plist_array_append_item(_node, plist_new_string("com.apple.Contacts"));
	plist_array_append_item(_node, plist_new_string("Contacts-Device-Anchor"));
	plist_array_append_item(_node, plist_new_string("2009-01-09 18:03:58 +0100"));
	plist_array_append_item(_node, plist_new_uint(106));
	plist_array_append_item(_node, plist_new_string(IDM_PARAM_END));

	NO_NULL_GOTO_M(SendMsgMobile(socket, _node, true), LOC_COMMON_END_M);
	//plist_safe_free( _node );
	_node = NULL;
	//_node1 = NULL;
	_node = NULL;
	_node = plist_new_array();
	plist_array_append_item(_node, plist_new_string("DLMessagePing"));
	plist_array_append_item(_node, plist_new_string("Preparing to get changes for device"));
	NO_NULL_GOTO_M(SendMsgMobile(socket, _node, true), LOC_COMMON_END_M);
LOC_COMMON_END_M:	
	return nRet;
}

void CMobileDeviceWrapper::getContactData(char* dir_path, uint32_t socket)
{
	WIN32_FIND_DATAA myFindData;
	HANDLE myHandle; 
	BOOL searchFlag;
	int  k = 0;
	char searchStr[MAX_FNAME] = {0};
	char realPathStr[MAX_FNAME] = {0};
	sprintf_s(searchStr, MAX_FNAME, "%s\\*", dir_path);

	searchFlag=true;
	char* fileNameHex;	
	int len = 0;
	myHandle=FindFirstFileA(searchStr, &myFindData);
	while(searchFlag)
	{
		fileNameHex=myFindData.cFileName;
		if (safe_strcmp(fileNameHex, ".")!=0 && safe_strcmp(fileNameHex, "..")!=0)
		{			
			k++;
			sprintf_s(realPathStr, MAX_FNAME, "%s\\%s", dir_path, fileNameHex);
			char * data =  readFile(realPathStr, (UINT64*)&len);	

			syncPersonContact(data,len,  socket);
			finishContactSync( socket);
			free(data);

		}
		searchFlag = FindNextFileA(myHandle, &myFindData);
	}

	FindClose(myHandle);
}

int CMobileDeviceWrapper::getFieldIndex(char* field)
{
	for ( int i = 0; i < FIELDNAMECOUNT; i++ )
	{
		//if ( !safe_strcmp( _strupr( (char*)field ), _strupr( (char*)fieldName[i] ) ) )
		if ( !safe_strcmp( field, fieldName[i] ))
			return i;
	}
	return -1;
}

int CMobileDeviceWrapper::getXmlTagIndex(char* tag)
{
	for ( int i = 0; i < FIELDNAMECOUNT; i++ )
	{
		for ( int j = 0; j < xmlTagCount[i]; j++ )
			if ( !safe_strcmp( tag,xmlTagName[i][j] ) )
				return i;
	}
	return -1;
}
void CMobileDeviceWrapper::insertPDictData(plist_t pListData, VcfData * vcfData)
{
	int ind = getFieldIndex( vcfData->vcfField );
	char* xmlTag;
	if(ind == 0)
		xmlTag=(char*)xmlTagName[ind][*((int*)vcfData->vcfType)];
	else 
		xmlTag=(char*)vcfData->vcfType;
	//char *xmlTag = (char*)xmlTagName[ind][*((int*)vcfData->vcfType)];
	if ( !safe_strcmp( xmlTag, "birthday" ) )
	{
		//struct timeval *dateData = (timeval*)vcfData->vcfValue;
		plist_dict_insert_item( pListData, xmlTag, plist_new_date( 2, 2000 ) );
	}
	else if ( !safe_strcmp( vcfData->vcfField, "image" ) )
	{
		char *tmp = (char*)vcfData->vcfValue;
		plist_dict_insert_item( pListData, xmlTag, plist_new_data( tmp, safe_strlen(tmp) ) );
	}
	else
		plist_dict_insert_item( pListData, xmlTag, plist_new_string( (char*)vcfData->vcfValue ) );
}
void CMobileDeviceWrapper::makePListData(VcfData * data_root, uint32_t socket)
{
	//First Packet Make
	int nRet = ERR_OK;
	plist_t first_p = plist_new_array();
	plist_array_append_item( first_p, plist_new_string( "SDMessageProcessChanges" ) );
	plist_array_append_item( first_p, plist_new_string( "com.apple.Contacts" ) );
	plist_t first_dict = plist_new_dict();
	plist_t first_dict1 = plist_new_dict();
	plist_dict_insert_item( first_dict1, KEY_ENTITY_NAME, plist_new_string( CONTACT_ENTITY_NAME ) );
	plist_dict_insert_item( first_dict, "149", first_dict1 );
	plist_array_append_item( first_p, first_dict );

	plist_t *packetData = new plist_t[5];
	plist_t *dictData = new plist_t[5];
	for ( int i = 0; i < 5; i++ )
	{
		packetData[i] = plist_new_array();
		plist_array_append_item( packetData[i], plist_new_string( "SDMessageProcessChanges" ) );
		plist_array_append_item( packetData[i], plist_new_string( "com.apple.Contacts" ) );
		dictData[i] = plist_new_dict();
		plist_array_append_item( packetData[i], dictData[i] );
		//plist_array_append_item( packetData[i], plist_new_bool( 1 ) );
		//plist_array_append_item( packetData[i], plist_new_string(IDM_PARAM_END) );
	}

	VcfData *tmp = data_root;
	int seq[6] = {0, 0,0,0,0,0};
	while ( tmp )
	{
		if ( !safe_strcmp( tmp->vcfField, "Name" ) || !safe_strcmp( tmp->vcfField, "Title" ) || !safe_strcmp( tmp->vcfField, "Org" ) || !safe_strcmp( tmp->vcfField, "NickName" ) || !safe_strcmp( tmp->vcfField, "BDay" ) || !safe_strcmp( tmp->vcfField, "Note" ) || !safe_strcmp( tmp->vcfField, "Photo" ) )
		{
			insertPDictData( first_dict1, tmp );
			seq[5]++;
		}
		else
		{
			if ( !safe_strcmp( tmp->vcfField, "Adr" ) )
			{
				char* keystr = new char[10];
				sprintf_s( keystr,10, "5/95/%d", seq[0] );
				plist_t tmpDict = plist_new_dict();
				plist_dict_insert_item( tmpDict, KEY_ENTITY_NAME, plist_new_string( "com.apple.contacts.Street Address" ) );
				int ind = getFieldIndex( tmp->vcfField );
				//int ind = getFieldIndex( vcfData->vcfField );
				//int * ddd_data=NULL; 
				char* xmlTag;
				if(ind == 0)
					xmlTag=(char*)xmlTagName[ind][*((int*)tmp->vcfType)];
				else 
					xmlTag=(char*)tmp->vcfType;
				//char *xmlTag = (char*)xmlTagName[ind][(int)tmp->vcfType];
				plist_dict_insert_item( tmpDict, "type", plist_new_string( xmlTag ) );
				plist_dict_insert_item( tmpDict, "label", plist_new_string( "" ) );
				plist_t tmpArr = plist_new_array();
				plist_array_append_item( tmpArr, plist_new_string( "149" ) );
				plist_dict_insert_item( tmpDict, "contact", tmpArr );

				char *tmpvalue = (char*)tmp->vcfValue;
				int searchindex = 0;

				while ( tmpvalue  )
				{
					char *w_tmp = strstr( tmpvalue, ";" );
					int pos = w_tmp - tmpvalue;
					if (w_tmp == NULL )
						break;
					char *result = new char[pos];
					memcpy(result, tmpvalue, pos);
					result[pos]  = NULL;
					searchindex++;

					tmpvalue = w_tmp+1;
					if( !safe_strcmp(result,"") )
						continue;
					plist_dict_insert_item( tmpDict, addrKey[searchindex-1], plist_new_string(result) );


					//delete result;
				}

				plist_dict_insert_item( dictData[0], keystr, tmpDict );
				delete keystr;
				seq[0]++;
			}
			if ( !safe_strcmp( tmp->vcfField, "TEL" ) )
			{
				char* keystr = new char[10];
				sprintf_s( keystr,10, "3/95/%d", seq[1] );
				plist_t tmpDict = plist_new_dict();
				plist_dict_insert_item( tmpDict, KEY_ENTITY_NAME, plist_new_string( "com.apple.contacts.Phone Number" ) );
				int ind = getFieldIndex( tmp->vcfField );
				char *xmlTag = (char*)tmp->vcfType;
				plist_dict_insert_item( tmpDict, "type", plist_new_string( xmlTag ) );
				plist_dict_insert_item( tmpDict, "label", plist_new_string( xmlTag ) );
				plist_t tmpArr = plist_new_array();
				plist_array_append_item( tmpArr, plist_new_string( "149" ) );
				plist_dict_insert_item( tmpDict, "contact", tmpArr );

				plist_dict_insert_item( tmpDict, "value", plist_new_string((char*)tmp->vcfValue));
				plist_dict_insert_item( dictData[1], keystr, tmpDict );
				delete keystr;
				seq[1]++;
			}
			if ( !safe_strcmp( tmp->vcfField, "Email" ) )
			{
				char* keystr = new char[10];
				sprintf_s( keystr,10, "4/95/%d", seq[2] );
				plist_t tmpDict = plist_new_dict();
				plist_dict_insert_item( tmpDict, KEY_ENTITY_NAME, plist_new_string( "com.apple.contacts.Email Address" ) );
				int ind = getFieldIndex( tmp->vcfField );
				char *xmlTag =(char*)tmp->vcfType;
				plist_dict_insert_item( tmpDict, "type", plist_new_string( xmlTag ) );
				plist_dict_insert_item( tmpDict, "label", plist_new_string( xmlTag ) );
				plist_t tmpArr = plist_new_array();
				plist_array_append_item( tmpArr, plist_new_string( "149" ) );
				plist_dict_insert_item( tmpDict, "contact", tmpArr );

				plist_dict_insert_item( tmpDict, "value", plist_new_string((char*)tmp->vcfValue));
				plist_dict_insert_item( dictData[2], keystr, tmpDict );
				delete keystr;
				seq[2]++;
			}
			if ( !safe_strcmp( tmp->vcfField, "X" ) )
			{
				char* keystr = new char[10];
				sprintf_s( keystr,10, "13/95/%d", seq[3] );
				plist_t tmpDict = plist_new_dict();
				plist_dict_insert_item( tmpDict, KEY_ENTITY_NAME, plist_new_string( "com.apple.contacts.IM" ) );
				int ind = getFieldIndex( tmp->vcfField );
				char *xmlTag = (char*)tmp->vcfType;
				plist_dict_insert_item( tmpDict, "type", plist_new_string( "home" ) );

				plist_dict_insert_item( tmpDict, "label", plist_new_string( "" ) );
				plist_t tmpArr = plist_new_array();
				plist_array_append_item( tmpArr, plist_new_string( "149" ) );
				plist_dict_insert_item( tmpDict, "contact", tmpArr );

				plist_dict_insert_item( tmpDict, "service", plist_new_string(xmlTag));
				plist_dict_insert_item( tmpDict, "user", plist_new_string((char*)tmp->vcfValue));
				plist_dict_insert_item( dictData[3], keystr, tmpDict );
				delete keystr;
				seq[3]++;
			}
			if ( !safe_strcmp( tmp->vcfField, "URL" ) )
			{
				char* keystr = new char[10];
				sprintf_s( keystr,10, "22/95/%d", seq[4] );
				plist_t tmpDict = plist_new_dict();
				plist_dict_insert_item( tmpDict, KEY_ENTITY_NAME, plist_new_string( "com.apple.contacts.URL" ) );
				int ind = getFieldIndex( tmp->vcfField );
				char *xmlTag = (char*)tmp->vcfType;
				plist_dict_insert_item( tmpDict, "type", plist_new_string( xmlTag ) );
				plist_dict_insert_item( tmpDict, "label", plist_new_string( xmlTag ) );
				plist_t tmpArr = plist_new_array();
				plist_array_append_item( tmpArr, plist_new_string( "149" ) );
				plist_dict_insert_item( tmpDict, "contact", tmpArr );

				plist_dict_insert_item( tmpDict, "value", plist_new_string((char*)tmp->vcfValue));
				plist_dict_insert_item( dictData[4], keystr, tmpDict );

				delete keystr;
				seq[4]++;
			}

		}
		tmp = tmp->nextNode;
	}
	//First Packet Footer
	if ( seq[5] == 0 )
		plist_array_append_item( first_p, plist_new_bool( 0 ) );
	else
		plist_array_append_item( first_p, plist_new_bool( 1 ) );
	plist_array_append_item( first_p, plist_new_string(IDM_PARAM_END) );
	//Other Packets Footer
	for ( int i = 0; i < 5; i++ )
	{
		if ( seq[i] != 0 )
			plist_array_append_item( packetData[i], plist_new_bool( 1 ) );
		else
			plist_array_append_item( packetData[i], plist_new_bool( 0 ) );
		plist_array_append_item( packetData[i], plist_new_string(IDM_PARAM_END) );
	}
	
	char* xml = NULL;
	char* xml1 = NULL;
	char* xml2 = NULL;
	char* xml3 = NULL;
	char* xml4 = NULL;
	char* xml5 = NULL;
	uint32_t length = 0;
	
	startSync(socket);
	NO_NULL_GOTO_M(SendMsgMobile(socket, first_p, true), LOC_COMMON_END_M);	
	NO_NULL_GOTO_M(SendMsgMobile(socket, packetData[0], true), LOC_COMMON_END_M);
	NO_NULL_GOTO_M(SendMsgMobile(socket, packetData[1], true), LOC_COMMON_END_M);
	NO_NULL_GOTO_M(SendMsgMobile(socket, packetData[2], true), LOC_COMMON_END_M);
	NO_NULL_GOTO_M(SendMsgMobile(socket, packetData[3], true), LOC_COMMON_END_M);
	NO_NULL_GOTO_M(SendMsgMobile(socket, packetData[4], true), LOC_COMMON_END_M);
	finishContactSync(socket);
	
LOC_COMMON_END_M:
	plist_safe_free( first_p );
	plist_safe_free( packetData[0] );
	plist_safe_free( packetData[1] );
	plist_safe_free( packetData[2] );
	plist_safe_free( packetData[3] );
	plist_safe_free( packetData[4] );	
}


int CMobileDeviceWrapper::CheckStartSession(int bFlagLink)
{
	if ( bFlagLink )
	{
		if ( m_bSessionStarted )
			g_pDllsWrapper->AMDeviceStopSession(m_Device);
		m_bSessionStarted = FALSE;
	}
	else
	{
		if ( Get_AMDeviceCopyValue(NULL,"SerialNumber") )
			return 1;
	}

	if ( g_pDllsWrapper->AMDeviceStartSession(m_Device) )
	{
		// Stopping Device		
		//m_bSessionStarted = IsAbleToRead();
		UnlinkDevice();
		if ( LinkDevice() )
		{
			m_bSessionStarted = !g_pDllsWrapper->AMDeviceStartSession(m_Device);
		}
	}
	return m_bSessionStarted;
}

HSOCKET CMobileDeviceWrapper::StartServices(const char * strServiceName, void ** pContext)
{
	DWORD phandle=0;
	HSOCKET ret = 0;
	int i;
	void * pContextReturn = NULL;
	for ( i = 0; i < 2; i++ )
	{
		if ( CheckStartSession(i) )
		{
			if ( !g_pDllsWrapper->AMDeviceSecureStartService(m_Device, g_pDllsWrapper->__CFStringMakeConstantString(strServiceName),
				NULL, (void**)&phandle))
			{
				ret = g_pDllsWrapper->AMDServiceConnectionGetSocket((void**)phandle);
				pContextReturn = g_pDllsWrapper->AMDServiceConnectionGetSecureIOContext((void**)phandle);
				if ( pContext )
					*pContext = pContextReturn;			
			}
		}
		if ( ret )
			break;
	}
	
	return ret;
}

void * CMobileDeviceWrapper::Get_AMDeviceCopyValue(const char * szClass, const char * szItemName)
{
	__CFString * pClass=NULL;
	__CFString * pItemName = NULL;
	if (szClass)
		pClass = g_pDllsWrapper->__CFStringMakeConstantString(szClass);
	if ( szItemName )
		pItemName = g_pDllsWrapper->__CFStringMakeConstantString(szItemName);
	return g_pDllsWrapper->AMDeviceCopyValue(m_Device, pClass, pItemName);
}

int CMobileDeviceWrapper::StartSync4Info(INFOTYPE nTypeInfo)
{
	int nRet = ERR_OK;
	plist_t recvdumy = NULL;
	plist_t ver_pack = NULL;
	plist_t getinfo = NULL;

	
	NO_NULL_GOTO_M(RecvPlistMsgMS(&recvdumy), LOC_COMMON_END_M);
	plist_safe_free(recvdumy);

	ver_pack = plist_new_array();
	plist_array_append_item(ver_pack, plist_new_string(IMD_DL_VEREXC));
	plist_array_append_item(ver_pack, plist_new_string(IMD_DL_VEROK));
	plist_array_append_item(ver_pack, plist_new_uint(100));
	NO_NULL_GOTO_M(SendPlistMsgMS(ver_pack), LOC_COMMON_END_M);
	plist_safe_free(ver_pack);

	recvdumy = NULL;
	NO_NULL_GOTO_M(RecvPlistMsgMS(&recvdumy), LOC_COMMON_END_M);
	plist_safe_free(recvdumy);
	
	getinfo = plist_new_array();
	plist_array_append_item(getinfo, plist_new_string(IMD_SDM_SYNCDATA));

	switch(nTypeInfo)
	{
	case IT_CONTACT:
		plist_array_append_item(getinfo, plist_new_string(IMD_CLASS_NAME_CONTACT));
		plist_array_append_item(getinfo, plist_new_string(IMD_ANCHOR_CONTACT));
		break;
	case IT_NOTE:
		plist_array_append_item(getinfo, plist_new_string(IMD_CLASS_NAME_NOTE));
		plist_array_append_item(getinfo, plist_new_string(IMD_ANCHOR_NOTE));
		break;
	case IT_CALENDAR:
		plist_array_append_item(getinfo, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		plist_array_append_item(getinfo, plist_new_string(IMD_ANCHOR_CALENDAR));
		break;
	case IT_BOOKMARK:
		plist_array_append_item(getinfo, plist_new_string(IMD_CLASS_NAME_BOOKMARK));
		plist_array_append_item(getinfo, plist_new_string(IMD_ANCHOR_BOOKMARK));
		break;
	default:
		plist_safe_free(getinfo);
		return ERR_INVALID_PARAM;
	}
	
	SYSTEMTIME systime;
	GetLocalTime(&systime);
	TIME_ZONE_INFORMATION tzi;
	GetTimeZoneInformation(&tzi);
	

	int biashour;
	if ( tzi.Bias > 0 )
	{
		biashour = tzi.Bias/60;
	}
	else
	{
		INT64 a = (signed int)((0x77777777ui64 * (signed int)tzi.Bias >> 32) - tzi.Bias) >> 5;
		biashour = (int)a + (unsigned int)(a>>31);
	}
	char strtime[128];
	sprintf_s(strtime, 100, "%d-%02d-%02d %02d:%02d:%02d %c%02d00",
		systime.wYear,
		systime.wMonth,
		systime.wDay,
		systime.wHour,
		systime.wMinute,
		systime.wSecond,
		tzi.Bias > 0 ? '-' : '+',
		biashour
		);
	plist_array_append_item(getinfo, plist_new_string(strtime));
	switch(nTypeInfo)
	{
	case IT_CONTACT:
		plist_array_append_item(getinfo, plist_new_uint(CV_CONTACT));
		break;
	case IT_NOTE:
		plist_array_append_item(getinfo, plist_new_uint(CV_NOTE));
		break;
	case IT_CALENDAR:
		plist_array_append_item(getinfo, plist_new_uint(CV_CALENDAR));
		break;
	case IT_BOOKMARK:
		plist_array_append_item(getinfo, plist_new_uint(CV_BOOKMARK));
		break;
	default:
		plist_safe_free(getinfo);
		return ERR_INVALID_PARAM;
	}
	plist_array_append_item(getinfo, plist_new_string(IDM_PARAM_END));

	NO_NULL_GOTO_M(SendPlistMsgMS(getinfo), LOC_COMMON_END_M);
	
	recvdumy = NULL;
	NO_NULL_GOTO_M(RecvPlistMsgMS(&recvdumy), LOC_COMMON_END_M);

LOC_COMMON_END_M:
	plist_safe_free(recvdumy);	
	plist_safe_free(getinfo);
	plist_safe_free(ver_pack);
	
	return nRet;
}


int CMobileDeviceWrapper::GetAllContactItems(ContactsData *pContactsData)
{
	int nRet = ERR_OK;
	bool bRet;
	plist_t startloadcontacts = plist_new_array();
	plist_array_append_item(startloadcontacts, plist_new_string(IDM_SDM_LOADCONTACT));
	plist_array_append_item(startloadcontacts, plist_new_string(IMD_CLASS_NAME_CONTACT));


	NO_NULL_GOTO_M(SendPlistMsgMS(startloadcontacts), LOC_COMMON_END_M);
	plist_safe_free(startloadcontacts);
	//Sleep(3000);


	plist_t contacts = NULL;
	while(1)
	{
		contacts = NULL;

		NO_NULL_GOTO_M(GetFirstRecvMsg(&contacts), LOC_COMMON_END_M);	

		if ( contacts == NULL )
			return ERR_INVALID_PACKET;

		if ( plist_array_get_size(contacts) <= 0 )
		{
			plist_safe_free(contacts);

			nRet = ERR_INVALID_PACKET;
			break;
		}
		plist_t sdm = plist_array_get_item(contacts, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			plist_safe_free(contacts);
			nRet = ERR_INVALID_PACKET;
			break;
		}

		char * strkind = NULL;
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			plist_safe_free(contacts);
			nRet = ERR_INVALID_PACKET;
			break;
		}
		if ( strkind )
			free(strkind);

	
		// Load Contacts
		{
			plist_t dictcontacts = plist_array_get_item(contacts, 2);
			if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
			{
				plist_safe_free(contacts);
				nRet = ERR_INVALID_PACKET;
				break;
			}
		
			if (pContactsData)
				bRet = pContactsData->AddEntity(dictcontacts, contacts);

#if 0		//JUJ
			char *xml = NULL;
			uint32_t len = 0;
			plist_to_xml(dictcontacts, &xml, &len);
			len = 0;
#endif
				
		}

		plist_t continueitem = plist_array_get_item(contacts, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			nRet = ERR_INVALID_PACKET;
			goto LOC_COMMON_END_M;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		if ( bContinue )
		{
			plist_t continuecontacts = plist_new_array();
			plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
			plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CONTACT));
			NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
			plist_safe_free(continuecontacts);
			//Sleep(1000);
		}
		else
		{
			plist_t finishcontact = plist_new_array();
			plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
			plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CONTACT));
			NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);
			plist_safe_free(finishcontact);

			if (!bRet && contacts)
				plist_safe_free(contacts);

			break;
		}

		if (!bRet && contacts)
		{
			plist_safe_free(contacts);
		}
	}
	
LOC_COMMON_END_M:	
	return nRet;
}

int CMobileDeviceWrapper::GetLoadAllNoteItems(NotesData *pNotesData)
{
	m_rjwTest = 0;
	int nRet = ERR_OK;
	char * strkind = NULL;

	plist_t startloadcontacts = plist_new_array();
	plist_array_append_item(startloadcontacts, plist_new_string(IDM_SDM_LOADCONTACT));
	plist_array_append_item(startloadcontacts, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(startloadcontacts), LOC_COMMON_END_M);
	plist_safe_free(startloadcontacts);
	//Sleep(3000);

	plist_t contacts = NULL;
	while(1)
	{
		contacts = NULL;
		NO_NULL_GOTO_M(RecvPlistMsgMS(&contacts), LOC_COMMON_END_M);
		if ( contacts == NULL )
		{
			nRet = ERR_INVALID_PACKET;
			goto LOC_COMMON_END_M;
		}

		if ( plist_array_get_size(contacts) <= 0 )
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}
		plist_t sdm = plist_array_get_item(contacts, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}

		SAFE_FREE(strkind);
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}

	
		// Load Notes
		{
			plist_t dictcontacts = plist_array_get_item(contacts, 2);

			if ( plist_get_node_type(dictcontacts) == PLIST_STRING )
			{
				SAFE_FREE(strkind);
				plist_get_string_val(dictcontacts, &strkind);
				if ( safe_strcmp(strkind, IDM_PARAM_END) )
				{
					nRet = ERR_INVALID_PACKET;
				}
				break;
			}
			else if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
			{
				nRet = ERR_INVALID_PACKET;
				plist_safe_free(contacts);
				break;
			}

			pNotesData->m_plist = dictcontacts;
			pNotesData->m_parentPlist = contacts;
		}

		plist_t continueitem = plist_array_get_item(contacts, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		if ( bContinue )
		{
			plist_t continuecontacts = plist_new_array();
			plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
			plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_NOTE));
			NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
			plist_safe_free(continuecontacts);
			//Sleep(1000);
		}
		else
		{
			plist_t finishcontact = plist_new_array();
			plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
			plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_NOTE));
			NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);
			plist_safe_free(finishcontact);
			break;
		}
	}
	
LOC_COMMON_END_M:
	SAFE_FREE(strkind);
	m_rjwTest = -1;
	//if ( contacts )
		//plist_safe_free(contacts);
	return nRet;
}

int CMobileDeviceWrapper::SaveNotesItemMain(NotesData *newData, NotesData * pContactsChange)
{
	int nRet;
	ResetTetheredSync("Notes");
	AGAIN_RUN_INVALID_SOCKET(SaveNotesItem(newData, pContactsChange));
	return nRet;
}

int CMobileDeviceWrapper::SaveNotesItem(NotesData *newData, NotesData * pContactsChange)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	char * strkind = NULL;

	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	//m_sk_mobile = StartServices(SYNC_SERVICE,NULL);
	//if ( !m_sk_mobile)
	//	return ERR_START_SERVICE;

	if (!newData)
		return ERR_INVALID_PARAM;

	NO_NULL_GOTO_M(StartSync4Info(IT_NOTE), LOC_COMMON_END_M);

	//m_rjwTest = 0;
	// Get Change message.
	plist_t get_change = plist_new_array();
	plist_array_append_item(get_change, plist_new_string(IDM_SDM_GETCHANGE));
	plist_array_append_item(get_change, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(get_change), LOC_COMMON_END_M);
	plist_safe_free(get_change);

	while(1)
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);
		if ( pRecv == NULL)
			return ERR_INVALID_PACKET;

		if ( plist_array_get_size(pRecv) <= 0 )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}
		plist_t sdm = plist_array_get_item(pRecv, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		SAFE_FREE(strkind);
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			plist_safe_free(pRecv);
			SAFE_FREE(strkind);
			return ERR_INVALID_PACKET;
		}
		SAFE_FREE(strkind);

		// Get Changed Contacts
		plist_t dictcontacts = plist_array_get_item(pRecv, 2);

		if ( plist_get_node_type(dictcontacts) == PLIST_DICT)
		{
			if (pContactsChange)
			{
				pContactsChange->m_plist = dictcontacts;
				pContactsChange->m_parentPlist = pRecv;
			}
		}

		plist_t continueitem = plist_array_get_item(pRecv, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		// Acknowledge
		plist_t continuecontacts = plist_new_array();
		plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
		plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_NOTE));
		NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
		plist_safe_free(continuecontacts);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMDeviceReadyToChange(pRecv) )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		if ( !bContinue)
		{
			plist_safe_free(pRecv);
			break;
		}
	}

	plist_t ping = plist_new_array();
	plist_array_append_item(ping, plist_new_string(IDM_DL_PING));
	plist_array_append_item(ping, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(ping), LOC_COMMON_END_M);
	plist_safe_free(ping);


	plist_t dataPlist = NULL;
	plist_t save_body = NULL;
	plist_t cmds = NULL;
	plist_t arrclass = NULL;

	//Notes
	save_body = plist_new_array();
	plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
	plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_NOTE));
	dataPlist = newData->GetPlist();
	plist_array_append_item(save_body, dataPlist);
	plist_array_append_item(save_body, plist_new_bool(TRUE));

	cmds = plist_new_dict();
	arrclass = plist_new_array();
	plist_array_append_item(arrclass, plist_new_string(NOTE_ENTITY_NAME));
	plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
	plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
	plist_array_append_item(save_body, cmds);
	NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);
	plist_safe_free(save_body);

	plist_safe_free(pRecv);
	NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);
	if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
	{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }	

	plist_t finishcontact = plist_new_array();
	plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
	plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);
	plist_safe_free(finishcontact);
	
	plist_safe_free(pRecv);
	NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);
	if ( !IsSDMFinishedSession(pRecv) )	
	{	nRet = ERR_INVALID_PACKET; }	

LOC_COMMON_END_M:
	 //m_rjwTest = -1;
	SAFE_FREE(strkind);
	 plist_safe_free(pRecv);
	FinishServiceMobileSync();
	return nRet;
}

int CMobileDeviceWrapper::DeleteAllNotes()
{
	NotesData *notes = new NotesData(this);
	int notesNum;
	int nRet = 0;
	std::vector <char *> delItemKeys;

	AGAIN_RUN_INVALID_SOCKET(LoadNotesData(notes));
	notesNum = notes->m_entities.size();

	for (int i = 0; i < notesNum; i ++)
		delItemKeys.push_back(notes->m_entities[i]->GetKey());

	AGAIN_RUN_INVALID_SOCKET(DeleteNotesItem(delItemKeys, notesNum, NULL));
	SAFE_DELETE(notes);

	return nRet;
}

int CMobileDeviceWrapper::DeleteNotesItem(std::vector<char *> arrNos, int count, NotesData * pContactsChange)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;

	//m_rjwTest = 0;
	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	//m_sk_mobile = StartServices(SYNC_SERVICE, NULL);
	//if ( !m_sk_mobile )
	//	return ERR_START_SERVICE;

	NO_NULL_GOTO_M(StartSync4Info(IT_NOTE), LOC_COMMON_END_M);

	// Send Get Change message.
	plist_t get_change = plist_new_array();
	plist_array_append_item(get_change, plist_new_string(IDM_SDM_GETCHANGE));
	plist_array_append_item(get_change, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(get_change), LOC_COMMON_END_M);
	plist_safe_free(get_change);

	while(1)
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);
		if ( pRecv == NULL )
			return ERR_INVALID_PACKET;

		if ( plist_array_get_size(pRecv) <= 0 )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}
		plist_t sdm = plist_array_get_item(pRecv, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		char * strkind = NULL;
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}
		if ( strkind )
			free(strkind);

		// Get Changed Contacts
		plist_t dictcontacts = plist_array_get_item(pRecv, 2);
		if ( plist_get_node_type(dictcontacts) == PLIST_DICT)
		{
			if (pContactsChange)
			{
				pContactsChange->m_plist = dictcontacts;
				pContactsChange->m_parentPlist = pRecv;
			}
		}

		plist_t continueitem = plist_array_get_item(pRecv, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		// Acknowledge
		plist_t continuecontacts = plist_new_array();
		plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
		plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_NOTE));
		NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
		plist_safe_free(continuecontacts);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);	
		if ( !IsSDMDeviceReadyToChange(pRecv) )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}	

		if ( !bContinue)
		{
			plist_safe_free(pRecv);
			break;
		}
	}

	plist_t ping = plist_new_array();
	plist_array_append_item(ping, plist_new_string(IDM_DL_PING));
	plist_array_append_item(ping, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(ping), LOC_COMMON_END_M);
	plist_safe_free(ping);

	plist_t delete_body=plist_new_array();

	plist_array_append_item(delete_body, plist_new_string(IDM_SDM_PROCCHANGE) );
	plist_array_append_item(delete_body, plist_new_string(IMD_CLASS_NAME_NOTE));

	plist_t cmds = plist_new_dict();
	int i;
	for ( i = 0 ; i < count; i++ )
	{
		plist_dict_insert_item(cmds, arrNos[i], plist_new_string(IDM_PARAM_END));
	}
	plist_array_append_item(delete_body, cmds);

	NO_NULL_GOTO_M(SendPlistMsgMS(delete_body), LOC_COMMON_END_M);
	plist_safe_free(delete_body);

	plist_safe_free(pRecv);
	NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);	
	if ( !IsSDMRemapRecordIdentifiers(pRecv) )
	{
		plist_safe_free(pRecv);
		return ERR_INVALID_PACKET;
	}	

	plist_t finishcontact = plist_new_array();
	plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
	plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_NOTE));
	NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);

	plist_safe_free(pRecv);
	NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);	
	if ( !IsSDMFinishedSession(pRecv) )
	{
		nRet = ERR_INVALID_PACKET;
	}

LOC_COMMON_END_M:
	plist_safe_free(finishcontact);
	FinishServiceMobileSync();
	//closesocket(m_sk_mobile);
	return nRet;
}

int CMobileDeviceWrapper::GetLoadAllCalendarItems(CalendarData *pCalendarData)
{
	int nRet = ERR_OK;
	plist_t startloadcontacts = plist_new_array();
	plist_t contacts = NULL;
	plist_t continuecontacts = NULL;
	plist_t finishcontact = NULL;
	//plist_t sdm = NULL;

	plist_array_append_item(startloadcontacts, plist_new_string(IDM_SDM_LOADCONTACT));
	plist_array_append_item(startloadcontacts, plist_new_string(IMD_CLASS_NAME_CALENDAR));
	NO_NULL_GOTO_M(SendPlistMsgMS(startloadcontacts), LOC_COMMON_END_M);
	plist_safe_free(startloadcontacts);
	//Sleep(3000);
	
	while(1)
	{
		contacts = NULL;
		NO_NULL_GOTO_M(RecvPlistMsgMS(&contacts), LOC_COMMON_END_M);
		
		if ( contacts == NULL )
			return ERR_INVALID_PACKET;

		if ( plist_array_get_size(contacts) <= 0 )
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}
		plist_t sdm = plist_array_get_item(contacts, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}

		char * strkind = NULL;
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}
		SAFE_FREE(strkind);
		

		// Load Calendar
		{
			plist_t dictcontacts = plist_array_get_item(contacts, 2);
			//if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
			//{
			//	//nRet = ERR_INVALID_PACKET;
			//	plist_safe_free(contacts);
			//	//char *xml = NULL;
			//	//uint32_t len = 0;
			//	//plist_to_xml(contacts, &xml, &len);
			//	break;
			//}

			if (pCalendarData)
				pCalendarData->AddEntity(dictcontacts, contacts);

		}
		
		plist_t continueitem = plist_array_get_item(contacts, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			nRet = ERR_INVALID_PACKET;
			break;
		}
		
		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		if ( bContinue )
		{
			continuecontacts = plist_new_array();
			plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
			plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CALENDAR));
			NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
			plist_safe_free(continuecontacts);
			//Sleep(1000);
		}
		else
		{
			finishcontact = plist_new_array();
			plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
			plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CALENDAR));
			NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);
			plist_safe_free(finishcontact);
			break;
		}
	}
LOC_COMMON_END_M:
	plist_safe_free(startloadcontacts);
	plist_safe_free(contacts);
	//plist_safe_free(dictcontacts);
	//plist_safe_free(continueitem);
	plist_safe_free(continuecontacts);
	plist_safe_free(finishcontact);
	//plist_safe_free(sdm);
	return nRet;
}

int CMobileDeviceWrapper::SaveCalendarItem(CalendarData *newData, CalendarData * pContactsChange)
{
	int nRet = ERR_OK;

	plist_t pRecv = NULL;

	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	//m_sk_mobile = StartServices(SYNC_SERVICE,NULL);
	//if ( !m_sk_mobile)
	//	return ERR_START_SERVICE;

	m_rjwTest = 0;

	if (!newData)
		return ERR_INVALID_PARAM;

	NO_NULL_GOTO_M(StartSync4Info(IT_CALENDAR), LOC_COMMON_END_M);

	m_hThread = CreateThread(NULL, 0, MobileSyncThreadProc, (LPVOID)this, 0, NULL);	
	
	// Get Change message.
	plist_t get_change = plist_new_array();
	plist_array_append_item(get_change, plist_new_string(IDM_SDM_GETCHANGE));
	plist_array_append_item(get_change, plist_new_string(IMD_CLASS_NAME_CALENDAR));
	NO_NULL_GOTO_M(SendPlistMsgMS(get_change), LOC_COMMON_END_M);
	plist_safe_free(get_change);

	while(1)
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		//NO_NULL_GOTO_M(RecvPlistMsgMS(&changes), LOC_COMMON_END_M);

		if ( plist_array_get_size(pRecv) <= 0 )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		plist_t sdm = plist_array_get_item(pRecv, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		char * strkind = NULL;
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}
		if ( strkind )
			free(strkind);

		// Get Changed Contacts
		plist_t dictcontacts = plist_array_get_item(pRecv, 2);
		if ( plist_get_node_type(dictcontacts) == PLIST_DICT)
		{
			if (pContactsChange)
			{
				pContactsChange->AddEntity(dictcontacts, pRecv);
			}
		}

		plist_t continueitem = plist_array_get_item(pRecv, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		// Acknowledge
		plist_t continuecontacts = plist_new_array();
		plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
		plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
		plist_safe_free(continuecontacts);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMDeviceReadyToChange(pRecv) )
		{
			plist_safe_free(pRecv);
			OutPutStringToFile("---------IsSDMDeviceReadyToChange");
			return ERR_INVALID_PACKET;
		}

		if ( !bContinue)
		{
			plist_safe_free(pRecv);
			break;
		}
	}

	OutPutStringToFile("---------IDM_DL_PING");


	plist_t ping = plist_new_array();
	plist_array_append_item(ping, plist_new_string(IDM_DL_PING));
	plist_array_append_item(ping, plist_new_string(IDM_PREPARING_GETCHANGES));
	NO_NULL_GOTO_M(SendPlistMsgMS(ping), LOC_COMMON_END_M);
	plist_safe_free(ping);


	plist_t dataPlist = NULL;
	plist_t save_body = NULL;
	plist_t cmds = NULL;
	plist_t arrclass = NULL;

	//CalendarInfo
	if (newData->m_pCalendarInfo)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		dataPlist = newData->m_pCalendarInfo->GetPlist(false);
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CALENDAR_ENTITY_NAME));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);
		plist_safe_free(save_body);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		if ( !newData->m_pCalendarInfo->RemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }		
	}

	//Events
	if (newData->m_pEvents)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		dataPlist = newData->m_pEvents->GetPlist(false);
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(EVENT_ENTITY_NAME));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);
		plist_safe_free(save_body);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		
		if ( !newData->m_pEvents->RemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }		
	}

	//Events
	if (newData->m_pDisplayAlarm)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		dataPlist = newData->m_pDisplayAlarm->GetPlist(false);
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(DISPLAY_ALARM_ENTITY_NAME));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);
		plist_safe_free(save_body);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		
		if ( !newData->m_pDisplayAlarm->RemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }		
	}

	//Recurrence
	if (newData->m_pRecurrence)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		dataPlist = newData->m_pRecurrence->GetPlist(false);
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(RECURRENCE_ENTITY_NAME));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);
		plist_safe_free(save_body);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		if ( !newData->m_pRecurrence->RemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }		
	}
	
	plist_t finishcontact = plist_new_array();
	plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
	plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CALENDAR));
	NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);

	for (int i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);			

		if (IsSDMFinishedSession(pRecv))
			break;
	}

LOC_COMMON_END_M:
	m_rjwTest = -1;
	plist_safe_free(finishcontact);
	plist_safe_free(pRecv);
	FinishServiceMobileSync();
	return ERR_OK;
}

int	CMobileDeviceWrapper::DeleteAllCalendar()
{
	CalendarData *calendars = new CalendarData();
	int nRet = 0;
	AGAIN_RUN_INVALID_SOCKET(LoadCalendarData(calendars));

	CalendarInfo *calendar = calendars->m_pCalendarInfo;
	if (calendar)
	{
		int calendarsNum = calendar->m_entities.size();
		std::vector<char *> delItemKeys;

		for (int i = 0; i < calendarsNum; i ++)
			delItemKeys.push_back(calendar->m_entities[i]->GetKey());

		AGAIN_RUN_INVALID_SOCKET(DeleteCalendarItem(delItemKeys, calendarsNum, NULL));
	}

	SAFE_DELETE(calendars);

	return nRet;
}

char g_strRili[] = {0xE6, 0x97, 0xA5, 0xE5, 0x8E, 0x86, 0};
int CMobileDeviceWrapper::RestoreEndCalendar()
{
	CalendarData *calendars = new CalendarData();
	int nRet = ERR_OK;
	AGAIN_RUN_INVALID_SOCKET(LoadCalendarData(calendars));

	bool bEmptyCalendarExist = false;
	CalendarInfo *calendar = calendars->m_pCalendarInfo;
	CalendarInfoEntity *calendarEntity;
	int eventcnt;

	if (calendar)
	{
		int calendarsNum = calendar->m_entities.size();
		std::vector<char *> delItemKeys;
		std::vector<CalendarInfoEntity *> calendarlist;
		
		for (int i = 0; i < calendarsNum; i ++)
		{
			calendarEntity = calendar->m_entities[i];
			eventcnt = 0;
			if (calendars->m_pEvents)
			{
				for (int j = 0; j < calendars->m_pEvents->m_entities.size(); j++)
				{
					calendarlist = calendars->m_pEvents->m_entities[j]->GetCalendar();
					for (int k = 0; k < calendarlist.size(); k++)
					{
						if (!stricmp(calendarlist[k]->GetKey(), calendarEntity->m_key))
							eventcnt++;
					}
				}
			}

			if (!strcmp(calendarEntity->m_title, g_strRili) && !eventcnt)
			{
				delItemKeys.push_back(calendar->m_entities[i]->GetKey());
				bEmptyCalendarExist = true;
				break;

			}		
			
		}

		if (bEmptyCalendarExist)
		{
			AGAIN_RUN_INVALID_SOCKET(DeleteCalendarItem(delItemKeys, 1, NULL));
		}
		
	}

	SAFE_DELETE(calendars);

	return nRet;
}

int CMobileDeviceWrapper::DeleteCalendarItem(std::vector<char *> arrNos, int count, CalendarData * pContactsChange)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;

	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	//m_sk_mobile = StartServices(SYNC_SERVICE,NULL);
	//if ( !m_sk_mobile )
	//	return ERR_START_SERVICE;

	NO_NULL_GOTO_M(StartSync4Info(IT_CALENDAR), LOC_COMMON_END_M);

	// Send Get Change message.
	plist_t get_change = plist_new_array();
	plist_array_append_item(get_change, plist_new_string(IDM_SDM_GETCHANGE));
	plist_array_append_item(get_change, plist_new_string(IMD_CLASS_NAME_CALENDAR));
	NO_NULL_GOTO_M(SendPlistMsgMS(get_change), LOC_COMMON_END_M);
	plist_safe_free(get_change);

	while(1)
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);		
		//NO_NULL_GOTO_M(RecvPlistMsgMS(&changes), LOC_COMMON_END_M);
		if ( pRecv == NULL)
			return ERR_INVALID_PACKET;

		if ( plist_array_get_size(pRecv) <= 0 )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}
		plist_t sdm = plist_array_get_item(pRecv, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		char * strkind = NULL;
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}
		if ( strkind )
			free(strkind);

		// Get Changed Contacts
		plist_t dictcontacts = plist_array_get_item(pRecv, 2);
		if ( plist_get_node_type(dictcontacts) == PLIST_DICT)
		{
			if (pContactsChange)
			{
				pContactsChange->AddEntity(dictcontacts, pRecv);
			}
		}

		plist_t continueitem = plist_array_get_item(pRecv, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		// Acknowledge
		plist_t continuecontacts = plist_new_array();
		plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
		plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CALENDAR));
		NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
		plist_safe_free(continuecontacts);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);	
		if ( !IsSDMDeviceReadyToChange(pRecv) )
		{
			plist_safe_free(pRecv);
			return ERR_INVALID_PACKET;
		}	

		if ( !bContinue)
		{
			plist_safe_free(pRecv);
			break;
		}
	}

	plist_t ping = plist_new_array();
	plist_array_append_item(ping, plist_new_string(IDM_DL_PING));
	plist_array_append_item(ping, plist_new_string(IMD_CLASS_NAME_CALENDAR));
	NO_NULL_GOTO_M(SendPlistMsgMS(ping), LOC_COMMON_END_M);
	plist_safe_free(ping);

	plist_t delete_body=plist_new_array();

	plist_array_append_item(delete_body, plist_new_string(IDM_SDM_PROCCHANGE) );
	plist_array_append_item(delete_body, plist_new_string(IMD_CLASS_NAME_CALENDAR));

	plist_t cmds = plist_new_dict();
	for (int i = 0 ; i < count; i++ )
		plist_dict_insert_item(cmds, arrNos[i], plist_new_string(IDM_PARAM_END));
	plist_array_append_item(delete_body, cmds);

	NO_NULL_GOTO_M(SendPlistMsgMS(delete_body), LOC_COMMON_END_M);
	plist_safe_free(delete_body);

	plist_safe_free(pRecv);
	NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);	
	if ( !IsSDMRemapRecordIdentifiers(pRecv) )
	{
		plist_safe_free(pRecv);
		return ERR_INVALID_PACKET;
	}	
	
	plist_t finishcontact = plist_new_array();
	plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
	plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CALENDAR));
	NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);

	plist_safe_free(pRecv);
	NO_NULL_GOTO_M(RecvPlistMsgMS(&pRecv), LOC_COMMON_END_M);	
	if ( !IsSDMFinishedSession(pRecv) )
	{
		nRet = ERR_INVALID_PACKET;
	}	

LOC_COMMON_END_M:
	plist_safe_free(finishcontact);
	plist_safe_free(pRecv);
	FinishServiceMobileSync();
	return nRet;
}

bool CMobileDeviceWrapper::IsSDMRemapRecordIdentifiers(plist_t plist)
{
	plist_t pFirst = plist_array_get_item(plist, 0);
	char *strVal = NULL;
	if ( pFirst 
		&& plist_get_node_type(pFirst) == PLIST_STRING )
	{
		plist_get_string_val(pFirst, &strVal);
		if ( safe_strcmp(strVal, IDM_SDM_REMAP) == 0 )
			return true;
	}
	return false;
}

bool CMobileDeviceWrapper::IsSDMDeviceReadyToChange(plist_t plist)
{
	if ( plist_array_get_size(plist) > 0  )
	{
		plist_t pStrlist = plist_array_get_item(plist, 0);;
		char *strReady = NULL;
		plist_get_string_val(pStrlist, &strReady);
		if ( strReady && stricmp(strReady, IDM_SDM_DEVICEREADY) == 0 )
		{
			return true;
		}
	}
	return false;
}

bool CMobileDeviceWrapper::IsSDMFinishedSession(plist_t plist)
{
	plist_t pFirst = plist_array_get_item(plist, 0);
	char *strVal = NULL;
	if ( pFirst 
		&& plist_get_node_type(pFirst) == PLIST_STRING )
	{
		plist_get_string_val(pFirst, &strVal);
		if ( safe_strcmp(strVal, IDM_SDM_FINISHED) == 0 )
			return true;
	}
	return false;
}



int CMobileDeviceWrapper::ReadPhotoDBtoTemDir()
{
	char filePath[MAX_FNAME];

	int nRnd = rand() * 3 + GetTickCount() * 7;
	//_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	OutPutStringToFile("ReadPhotoDBtoTemDir 1");

	//sprintf_s(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);

	//===============================  DDT Changed  ========================================//
	//sprintf(m_ExtractRandomFolderPath, "%s\\%d", m_ExtractFolderPath, nRnd);//rjws
	//CreateDirectoryA(m_ExtractRandomFolderPath, NULL);

	OutPutStringToFile("ReadPhotoDBtoTemDir 2");
	sprintf_s(filePath, sizeof(filePath), "%s\\Photos.sqlite", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("PhotoData/Photos.sqlite", filePath);

	OutPutStringToFile("ReadPhotoDBtoTemDir 3");
	sprintf_s(filePath, sizeof(filePath), "%s\\Photos.sqlite-shm", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("PhotoData/Photos.sqlite-shm", filePath);

	OutPutStringToFile("ReadPhotoDBtoTemDir 4");
	sprintf_s(filePath, sizeof(filePath), "%s\\Photos.sqlite-wal", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("PhotoData/Photos.sqlite-wal", filePath);
	return ERR_OK;
}

enum IOSVERSION_PHOTO
{
	VER_IOS_NONE = -1,
	VER_IOS5 = 0,
	VER_IOS6,
	VER_IOS7,
};


int CMobileDeviceWrapper::LoadPhotoData()
{
	ReadPhotoDBtoTemDir();

	SAFE_DELETE(photos);
	photos = new PhotoData();

	char dbName[MAX_FNAME];
	int retcode;
	sqlite3* photoDb = NULL;
	sqlite3_stmt* stmt = NULL;
	BYTE *pByteBuf = NULL;
	char *pBuf = NULL;

	IOSVERSION_PHOTO iosVersion = VER_IOS_NONE; // 0 : 5, 1 : 6, 2 : 7
	//bool	bSqlMode8Assets = true;
	char log[MAX_PATH] = {0};
	char szQuery[MAX_STR];

	sprintf_s(log, MAX_PATH, "%s", m_ExtractFolderPath);
	if (m_ExtractRandomFolderPath == NULL)
		sprintf_s(dbName, sizeof(dbName), "%s", "\\Photos.sqlite");
	else
	{
		sprintf_s(dbName, sizeof(dbName), "%s%s", m_ExtractRandomFolderPath, "\\Photos.sqlite");
	}

	retcode = g_pDllsWrapper->sqlite3_open(dbName, &photoDb);
	if (retcode != SQLITE_OK)
	{
		g_pDllsWrapper->sqlite3_close(photoDb);
		stmt = 0;
		photoDb = 0;
		return ERR_FILE_MANAGE;
	}

#if 0
	retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		"SELECT A.Z_PK, A.ZKIND, A.ZWIDTH, A.ZHEIGHT, A.ZORIENTATION, A.ZTHUMBNAILINDEX, A.ZADDITIONALATTRIBUTES, A.ZDIRECTORY, A.ZFILENAME, A.ZTITLE, A.ZUUID, A.ZMODIFICATIONDATE 
		FROM ZGENERICASSET AS A, Z_PRIMARYKEY AS B WHERE A.Z_ENT=B.Z_ENT AND B.Z_NAME='Asset' ORDER BY A.ZUUID DESC",
		-1,
		&stmt,
		0);

	char *pBuf = NULL;
	BYTE *pByteBuf = NULL;
	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{
		PhotoEntity photoItem;

		pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 7);
		if (pBuf == NULL)
			continue;

		if (safe_strlen(pBuf) < 4 || strncmp(pBuf, "DCIM", 4) == 0)
		{
			continue;
		}

		photoItem.setDirectory(pBuf);

		photoItem.setPK(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
		photoItem.setKind(g_pDllsWrapper->sqlite3_column_int(stmt, 1));
		photoItem.setWidth(g_pDllsWrapper->sqlite3_column_int(stmt, 2));
		photoItem.setHeight(g_pDllsWrapper->sqlite3_column_int(stmt, 3));
		photoItem.setOrientation(g_pDllsWrapper->sqlite3_column_int(stmt, 4));
		photoItem.setThumbIndex(g_pDllsWrapper->sqlite3_column_int(stmt, 5));
		photoItem.setAdditionalAttr(g_pDllsWrapper->sqlite3_column_int(stmt, 6));

		pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 8);
		if (pBuf != NULL)
		{
			photoItem.setFileName(pBuf);
		}

		pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 9);
		if (pBuf != NULL)
		{
			photoItem.setTitle(pBuf);
		}

		pByteBuf = (BYTE *)g_pDllsWrapper->sqlite3_column_text(stmt, 10);
		if (pBuf != NULL)
		{
			photoItem.setUUID(CUuid(pByteBuf));
		}

		photoItem.setModifDate(g_pDllsWrapper->sqlite3_column_int(stmt, 11) + PLIST_TIME_OFFSET);

		pPhotoData->m_arrPhotos.push_back(photoItem);
	}

#else
	vector<int> arrPriKey_array;
	if ( SQLITE_OK == (
		retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		//	"SELECT Z_PK FROM ZGENERICALBUM WHERE ZKIND = 1550 ORDER BY ZUUID",
			"SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND FROM ZGENERICALBUM \
			WHERE ZKIND = 1000 or ZKIND = 1550 ORDER BY ZUUID;",	// 1550 : albums, 1000 : camera roll, 2 : other album
			-1,
			&stmt,
			0) ) )
	{
		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			arrPriKey_array.push_back(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
		}
		SAFE_sqlite_finalize(stmt);

	}


	if ( 0 == g_pDllsWrapper->sqlite3_prepare(photoDb, "SELECT * FROM Z_6ASSETS", -1, &stmt, 0) )	// ios 5
		iosVersion = VER_IOS5;
	else if( 0 == g_pDllsWrapper->sqlite3_prepare(photoDb, "SELECT * FROM Z_8ASSETS", -1, &stmt, 0) )	// ios 6
		iosVersion = VER_IOS6;
	else if( 0 == g_pDllsWrapper->sqlite3_prepare(photoDb, "SELECT * FROM Z_11ASSETS", -1, &stmt, 0) )	// ios 7
		iosVersion = VER_IOS7;
	SAFE_sqlite_finalize(stmt);

	if ( iosVersion == VER_IOS_NONE )
	{
		g_pDllsWrapper->sqlite3_close(photoDb);
		return ERR_INVALID_PARAM;
	}
	//	bSqlMode8Assets = false;
	
	if (!arrPriKey_array.empty())
	{
		//if ( bSqlMode8Assets )
		if ( iosVersion == VER_IOS5 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
						FROM Z_6ASSETS as a, ZGENERICASSET as b \
						WHERE a.Z_11ASSETS = b.Z_PK AND ( ");
		else if ( iosVersion == VER_IOS6 )
			safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
							FROM Z_8ASSETS as a, ZGENERICASSET as b \
							WHERE a.Z_14ASSETS = b.Z_PK AND ( ");
		else if ( iosVersion == VER_IOS7 )
			safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
							FROM Z_11ASSETS as a, ZGENERICASSET as b \
							WHERE a.Z_17ASSETS = b.Z_PK AND ( ");

		char szCond[MAX_STR] = "";

		for (uint32_t i = 0; i < arrPriKey_array.size(); i++)
		{
			if (i == 0)
			{
				sprintf_s(szCond
						, sizeof(szCond)
						, iosVersion == VER_IOS5 ? " a.Z_6ALBUMS = %d " 
						: (iosVersion == VER_IOS6 ? " a.Z_8ALBUMS = %d " 
						: (iosVersion == VER_IOS7 ? " a.Z_11ALBUMS = %d " : NULL))
						, arrPriKey_array[i]);
			}
			else
			{
				sprintf_s(szCond
						, sizeof(szCond)
						, iosVersion == VER_IOS5 ? " OR a.Z_6ALBUMS = %d "  
						:(iosVersion == VER_IOS6 ? " OR a.Z_8ALBUMS = %d "	
						:(iosVersion == VER_IOS7 ? " OR a.Z_11ALBUMS = %d " : NULL))
						, arrPriKey_array[i]);
			}

			strcat(szQuery, szCond);
		}

		strcat(szQuery, ")");


		/************************************************************************/
		/*					Reading Photo Data									*/
		/************************************************************************/
		if ( SQLITE_OK == (retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
			szQuery,
			-1,
			&stmt,
			0)) )
		{

			char *pBuf = NULL;
			while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
			{
				PhotoEntity photoItem;

				pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 7);
				if (pBuf == NULL)
					continue;

				if (safe_strlen(pBuf) < 4 || !strncmp(pBuf, "DCIM", 4) == 0)
				{
					continue;
				}

				photoItem.setDirectory(pBuf);

				photoItem.setPK(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
				photoItem.setKind(g_pDllsWrapper->sqlite3_column_int(stmt, 1));
				photoItem.setWidth(g_pDllsWrapper->sqlite3_column_int(stmt, 2));
				photoItem.setHeight(g_pDllsWrapper->sqlite3_column_int(stmt, 3));
				photoItem.setOrientation(g_pDllsWrapper->sqlite3_column_int(stmt, 4));
				photoItem.setThumbIndex(g_pDllsWrapper->sqlite3_column_int(stmt, 5));
				photoItem.setAdditionalAttr(g_pDllsWrapper->sqlite3_column_int(stmt, 6));

				pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 8);
				if (pBuf != NULL)
				{
					photoItem.setFileName(pBuf);
				}

	// 			pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 9);
	// 			if (pBuf != NULL)
	// 			{
	// 				photoItem.setTitle(pBuf);
	// 			}

				pByteBuf = (BYTE *)g_pDllsWrapper->sqlite3_column_text(stmt, 9);
				if (pBuf != NULL)
				{
					photoItem.setUUID(CUuid(pByteBuf));
				}

				photoItem.setModifDate(g_pDllsWrapper->sqlite3_column_int(stmt, 10) + PLIST_TIME_OFFSET);

				photos->m_arrPhotos.push_back(photoItem);
			}
			SAFE_sqlite_finalize(stmt);
		}
	}
	/************************************************************************/
	/*					Reading remain Photo Data									*/
	/************************************************************************/

	//char szQuery2[MAX_STR] 
	//	= ;
	
	if ( iosVersion == VER_IOS5 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
						FROM ZGENERICASSET \
						WHERE Z_PK NOT IN (SELECT Z_11ASSETS FROM Z_6ASSETS) ORDER BY ZUUID");
	else if ( iosVersion == VER_IOS6 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
						FROM ZGENERICASSET \
						WHERE Z_PK NOT IN (SELECT Z_14ASSETS FROM Z_8ASSETS) ORDER BY ZUUID");
	else if ( iosVersion == VER_IOS7 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
						FROM ZGENERICASSET \
						WHERE Z_PK NOT IN (SELECT Z_17ASSETS FROM Z_11ASSETS) ORDER BY ZUUID");

	if ( SQLITE_OK == (retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		szQuery,
		-1,
		&stmt,
		0)) )
	{

		BYTE *pByteBuf = NULL;
		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			PhotoEntity photoItem;

			pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 7);
			if (pBuf == NULL)
				continue;

			if (safe_strlen(pBuf) < 4 || strncmp(pBuf, "DCIM", 4) == 0)
			{
				continue;
			}

			pByteBuf = (BYTE *)g_pDllsWrapper->sqlite3_column_text(stmt, 9);

			bool bExist = false;
			for(int i = 0; i < photos->m_arrAlbums.size(); i++)
			{
				if ( photos->m_arrAlbums[i].getUuid() == CUuid(pByteBuf) )
				{
					bExist = true;
				}
			}
			if ( bExist )
				continue;

			photoItem.setDirectory(pBuf);

			photoItem.setPK(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
			photoItem.setKind(g_pDllsWrapper->sqlite3_column_int(stmt, 1));
			photoItem.setWidth(g_pDllsWrapper->sqlite3_column_int(stmt, 2));
			photoItem.setHeight(g_pDllsWrapper->sqlite3_column_int(stmt, 3));
			photoItem.setOrientation(g_pDllsWrapper->sqlite3_column_int(stmt, 4));
			photoItem.setThumbIndex(g_pDllsWrapper->sqlite3_column_int(stmt, 5));
			photoItem.setAdditionalAttr(g_pDllsWrapper->sqlite3_column_int(stmt, 6));

			pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 8);
			if (pBuf != NULL)
			{
				photoItem.setFileName(pBuf);
			}

			//pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 9);
			//if (pBuf != NULL)
			//{
			//	photoItem.setTitle(pBuf);
			//}

			if (pBuf != NULL)
			{
				photoItem.setUUID(CUuid(pByteBuf));
			}

			photoItem.setModifDate(g_pDllsWrapper->sqlite3_column_int(stmt, 10) + PLIST_TIME_OFFSET);

			photos->m_arrPhotos.push_back(photoItem);
		}
		SAFE_sqlite_finalize(stmt);
	}

// 	char szQuery[MAX_STR] = "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZTITLE, ZUUID, ZMODIFICATIONDATE \
// 							FROM Z_8ASSETS as a, ZGENERICASSET as b \
// 							WHERE a.Z_14ASSETS = b.Z_PK AND (a.Z_8ALBUMS = %d ORDER BY ZUUID"

	// 	for (int i = 0; i < arrPriKey_array.size(); i++)
// 	{
// 
// 		
// 			, arrPriKey_array[i]);
// 
// 		retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
// 			,
// 
// 			-1,
// 			&stmt,
// 			0);
// 	}

#endif

	// Get Album Info
#if 0
	retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		"SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND FROM ZGENERICALBUM WHERE ZKIND = 1550 OR ZKIND = 2 OR ZKIND = 1000 ORDER BY ZUUID",
		-1,
		&stmt,
		0);
#else
	if ( SQLITE_OK == (retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		"SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND \
		FROM ZGENERICALBUM WHERE ZKIND = 1550 ORDER BY ZUUID",
		-1,
		&stmt,
		0)) )
#endif
	{
		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			AlbumEntity albumInfo;

			albumInfo.setPK(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
			albumInfo.setCachedCount(g_pDllsWrapper->sqlite3_column_int(stmt, 1));
			albumInfo.setVideoCount(g_pDllsWrapper->sqlite3_column_int(stmt, 3));

			pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 4);
			if (pBuf == NULL || pBuf[0] == '\0')
				continue;
			albumInfo.setTitle(pBuf);

			pByteBuf = (BYTE*)g_pDllsWrapper->sqlite3_column_blob(stmt, 5);
			if (pByteBuf != NULL)
			{
				albumInfo.setUuid(CUuid(pByteBuf));
			}

			albumInfo.setKind(g_pDllsWrapper->sqlite3_column_int(stmt, 6));

			photos->m_arrAlbums.push_back(albumInfo);
		}
		SAFE_sqlite_finalize(stmt);
	}

	for (UINT i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		AlbumEntity& albumInfo = photos->m_arrAlbums[i];
		char szQuery[MAX_FNAME] = {0};
		_snprintf(szQuery, sizeof(szQuery), 
			iosVersion == VER_IOS5 ?
			"SELECT Z_PK \
			FROM Z_6ASSETS as a, ZGENERICASSET as b \
			WHERE a.Z_11ASSETS = b.Z_PK AND a.Z_6ALBUMS = %d ORDER BY ZUUID" 
			:( iosVersion == VER_IOS6 ?
			"SELECT Z_PK \
			FROM Z_8ASSETS as a, ZGENERICASSET as b \
			WHERE a.Z_14ASSETS = b.Z_PK AND a.Z_8ALBUMS = %d ORDER BY ZUUID" 
			:( iosVersion == VER_IOS7 ?
			"SELECT Z_PK \
			FROM Z_11ASSETS as a, ZGENERICASSET as b \
			WHERE a.Z_17ASSETS = b.Z_PK AND a.Z_11ALBUMS = %d ORDER BY ZUUID" 
			: NULL) )
			, albumInfo.getPK());

		retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
			szQuery,
			-1,
			&stmt,
			0);

		if ( stmt == NULL )
		{
			_snprintf(szQuery, sizeof(szQuery), 
				iosVersion == VER_IOS5 ?
				"SELECT Z_PK \
				FROM Z_6ASSETS as a, ZGENERICASSET as b \
				WHERE a.Z_11ASSETS = b.Z_PK AND a.Z_6ALBUMS = %ld ORDER BY ZUUID" 
				:( iosVersion == VER_IOS6 ?
				"SELECT Z_PK \
				FROM Z_8ASSETS as a, ZGENERICASSET as b \
				WHERE a.Z_14ASSETS = b.Z_PK AND a.Z_8ALBUMS = %ld ORDER BY ZUUID" 
				:( iosVersion == VER_IOS7 ?
				"SELECT Z_PK \
				FROM Z_11ASSETS as a, ZGENERICASSET as b \
				WHERE a.Z_17ASSETS = b.Z_PK AND a.Z_11ALBUMS = %ld ORDER BY ZUUID" 
				: NULL) )
				, albumInfo.getPK());

			retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
				szQuery,
				-1,
				&stmt,
				0);
		}

		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			int z_pk = g_pDllsWrapper->sqlite3_column_int(stmt, 0);
			for (UINT i = 0; i < photos->m_arrPhotos.size(); i++)
			{
				if (z_pk == photos->m_arrPhotos[i].getPK())
				{
					albumInfo.AddPhoto(photos->m_arrPhotos[i].getUUID());
					break;
				}
			}
		}

		SAFE_sqlite_finalize(stmt);
	}

	AlbumEntity allPhotos;

	allPhotos.setTitle("All photos");

	allPhotos.setUuid(CUuid(DEFAULT_ALBUM_ID));

	for (UINT i = 0; i < photos->m_arrPhotos.size(); i++)
	{
		const PhotoEntity& photoInfo = photos->m_arrPhotos[i];
		if (photoInfo.getUUID().get() == NULL)
			continue;
		allPhotos.AddPhoto(photoInfo.getUUID());
	}

	allPhotos.setCachedCount(allPhotos.getPhotosCount());
	photos->m_arrAlbums.insert(photos->m_arrAlbums.begin(), allPhotos);

	g_pDllsWrapper->sqlite3_close(photoDb);
	return ERR_OK;
}

char* CMobileDeviceWrapper::getPhotoLibUUID()
{
	bool bSuccess = false;
	ERROR_DEVIO errCode = {ERR_OK, kAMDSuccess};
	FILE *fp = NULL;

	char *retVal = NULL;
	char localpath[] = "Photos/Sync/CurrentLibraryUUID.plist";
	char *buf = NULL, key[] = "libraryUUID";
	int nLen = 0;

	plist_t curlib_plist = NULL, childNode = NULL;

	errCode = ReadFileContentFromDevice(localpath, (void**)&buf, &nLen);
	if ( !errCode.afcError && !errCode.mainError )
	{			
		buf[nLen] = 0;
		plist_from_xml(buf, nLen, &curlib_plist);
		if (curlib_plist)
		{
			childNode = plist_dict_get_item(curlib_plist, key);
			if (childNode == NULL)
				bSuccess = false;
			else
			{
				plist_get_string_val(childNode, &retVal);
			}
		}			
	}
	SAFE_FREE(buf);
	plist_safe_free(curlib_plist);
	return retVal;
}



char *CMobileDeviceWrapper::getLibraryID()
{
	ERROR_DEVIO errCode = {ERR_OK, kAMDSuccess};
	BYTE *pBuf = NULL;
	int nFSize = 0;
	
	static char strID[20];

	if (!StartServiceAtc())
		return NULL;

	if ( !m_LibraryID )
	{
//		errCode = ReadFileContentFromDevice("/iTunes_Control/iTunes/iTunesPre_s", (void**)&pBuf, &nFSize);		
		errCode = ReadFileContentFromDevice("/iTunes_Control/iTunes/iTunesPrefs", (void**)&pBuf, &nFSize);		
		if ( errCode.mainError == ERR_OK )
			m_LibraryID = *(UINT64*)(pBuf + 0x60) ^ *(UINT64*)(pBuf + 0x14);

		//GetFP("G:\\iTunesPrefs", (void**)&pBuf);
		//m_LibraryID = *(UINT64*)(pBuf + 0x60) ^ *(UINT64*)(pBuf + 0x14);

	}		
	SAFE_FREE(pBuf);
	//if ( m_LibraryID )
	{
		sprintf(strID, "%016I64X", m_LibraryID);
		return strID;
	}

	//return NULL;
}

int CMobileDeviceWrapper::MakePlist_PowerAsset(plist_t *out_list)
{
	if (out_list == NULL)
		return ERR_INVALID_PACKET;

	plist_t pa_list = plist_new_dict();

	plist_t enable = plist_new_dict();
	plist_dict_insert_item(enable, "Enabled", plist_new_bool(1));

	plist_dict_insert_item(pa_list, "Params", enable);
	plist_dict_insert_item(pa_list, "Command", plist_new_string("PowerAssertion"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(0));

	*out_list = pa_list;

	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_MusicRequestSyncData(plist_t *out_list)
{
	#define HOSTNAME_MAX_LEN		100
	char strUtf8[MAX_STR];
	plist_t pa_list = plist_new_dict();
	plist_t params = plist_new_dict();

	OutPutStringToFile("MakePlist_MusicRequestSyncData 1");
	plist_dict_insert_item(pa_list, "Params", params);
	plist_dict_insert_item(pa_list, "Command", plist_new_string("RequestingSync"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	{
		plist_t hostinfo = plist_new_dict();
		{
			char hostname[HOSTNAME_MAX_LEN];
			OutPutStringToFile("MakePlist_MusicRequestSyncData 2");
			gethostname(hostname, HOSTNAME_MAX_LEN);
			plist_dict_insert_item(hostinfo, "SyncHostName", plist_new_string(hostname));

			plist_t sync_class = plist_new_array();
				plist_array_append_item(sync_class, plist_new_string("Data"));
			plist_dict_insert_item(hostinfo, "SyncedDataclasses", sync_class);

			plist_dict_insert_item(hostinfo, "Version", plist_new_string(get_utf8_from_unic(g_pDllsWrapper->itunesVersion, strUtf8) ? strUtf8 : ""));

			BYTE *data = NULL;
			DWORD size = 0;
			int nRet = ERR_OK;
			OutPutStringToFile("MakePlist_MusicRequestSyncData 3");
			if (nRet = GetGrappaValue(&data, &size) != ERR_OK)
			{
				OutPutStringToFile("MakePlist_MusicRequestSyncData 4");
				plist_safe_free(sync_class);
				plist_safe_free(hostinfo);
				plist_safe_free(params);
				plist_safe_free(pa_list);

				return nRet;
			}

			plist_dict_insert_item(hostinfo, "Grappa", plist_new_data((const char*)data, size));
			char dupLibraryID[20];
			safe_strcpy(dupLibraryID, getLibraryID());
			plist_dict_insert_item(hostinfo, "LibraryID", plist_new_string(dupLibraryID));
			OutPutStringToFile("MakePlist_MusicRequestSyncData 5");
		}
		plist_dict_insert_item(params, "HostInfo", hostinfo);

		plist_t dataclasses = plist_new_array();
		{
			plist_dict_insert_item(dataclasses, "Media", plist_new_string("Keybag"));
		}
		plist_dict_insert_item(params, "Dataclasses", dataclasses);

		plist_t dca = plist_new_dict();
		plist_dict_insert_item(dca, "Media", plist_new_string("0"));
		plist_dict_insert_item(params, "DataclassAnchors", dca);
		OutPutStringToFile("MakePlist_MusicRequestSyncData 6");
	}

	if (out_list != NULL)
		*out_list = pa_list;

	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_AddMediaSync(AddTrackSynPlistInfo *pSyncBaseData, plist_t *outplist)
{
	int i;
	SYSTEMTIME time;
	plist_t mainDic, updateDbDic, trackDic, opArray;
	plist_t bottomDic, albumDic, artistDic;

	if (!pSyncBaseData || !outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	mainDic = plist_new_dict();
	opArray = plist_new_array();

	//updateDbDic
	updateDbDic = plist_new_dict();
	bottomDic = plist_new_dict();
	
	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((uint64_t)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((uint64_t)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(pSyncBaseData->mainplist_id));

	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(pSyncBaseData->itdb_id));
	plist_array_append_item(opArray, updateDbDic);

	//add track dics
	for ( i = 0; i < (int)pSyncBaseData->newTracks.size(); i++ )
	{
		if (MakePlist_InsertTrack(pSyncBaseData->newTracks[i], &trackDic))
			return ERR_INVALID_PARAM;

		plist_array_append_item(opArray, trackDic);
	}

	//add album dics
	for ( i = 0; i < (int)pSyncBaseData->newAlbums.size(); i++ )
	{
		if (MakePlist_InsertAlbum(pSyncBaseData->newAlbums[i], &albumDic))
			return ERR_INVALID_PARAM;

		plist_array_append_item(opArray, albumDic);
	}

	//add artist dics
	for ( i = 0; i < (int)pSyncBaseData->newArtists.size(); i++ )
	{
		if (MakePlist_InsertArtist(pSyncBaseData->newArtists[i], &artistDic))
			return ERR_INVALID_PARAM;

		plist_array_append_item(opArray, artistDic);
	}

	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(pSyncBaseData->revision));

	*outplist = mainDic;
	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_AddMediaAndPlaylistsSync(AddTrackSynPlistInfo *pSyncBaseData, AddPlaylistInfo *pPlaylistData, plist_t *outplist)
{
	int i;
	SYSTEMTIME time, oldtime;
	plist_t mainDic, updateDbDic, trackDic, opArray;
	plist_t bottomDic, albumDic, artistDic;

	if (!pSyncBaseData || !outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	memcpy(&oldtime, &time, sizeof(SYSTEMTIME));
	mainDic = plist_new_dict();
	opArray = plist_new_array();

	//updateDbDic
	updateDbDic = plist_new_dict();
	bottomDic = plist_new_dict();

	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((uint64_t)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((uint64_t)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(pSyncBaseData->mainplist_id));

	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(pSyncBaseData->itdb_id));
	plist_array_append_item(opArray, updateDbDic);

	//add track dics
	for ( i = 0; i < (int)pSyncBaseData->newTracks.size(); i++ )
	{
		if (MakePlist_InsertTrack(pSyncBaseData->newTracks[i], &trackDic))
			return ERR_INVALID_PARAM;

		plist_array_append_item(opArray, trackDic);
	}

	//add album dics
	for ( i = 0; i < (int)pSyncBaseData->newAlbums.size(); i++ )
	{
		if (MakePlist_InsertAlbum(pSyncBaseData->newAlbums[i], &albumDic))
			return ERR_INVALID_PARAM;

		plist_array_append_item(opArray, albumDic);
	}

	//add artist dics
	for ( i = 0; i < (int)pSyncBaseData->newArtists.size(); i++ )
	{
		if (MakePlist_InsertArtist(pSyncBaseData->newArtists[i], &artistDic))
			return ERR_INVALID_PARAM;

		plist_array_append_item(opArray, artistDic);
	}

	//new playlists
	for (i = 0; i < (int)pPlaylistData->ids.size(); i ++)
	{
		plist_t contMainDic, contUiDic, contDic;

		contMainDic = plist_new_dict();
		contUiDic = plist_new_dict();
		contDic = plist_new_dict();

		//contMainDic
		plist_dict_insert_item(contMainDic, "date_modified", GetPlistFromTime(time));
		plist_dict_insert_item(contMainDic, "name", plist_new_string(pPlaylistData->names[i]));
		plist_dict_insert_item(contMainDic, "date_created", GetPlistFromTime(oldtime));

		//contUiDic
		plist_dict_insert_item(contUiDic, "is_reversed", plist_new_bool(0));
		plist_dict_insert_item(contUiDic, "shuffle_items", plist_new_bool(0));
		plist_dict_insert_item(contUiDic, "has_been_shuffled", plist_new_bool(0));
		plist_dict_insert_item(contUiDic, "play_order", plist_new_uint(1));

		//contDic
		plist_dict_insert_item(contDic, "container", contMainDic);
		plist_dict_insert_item(contDic, "operation", plist_new_string("insert_playlist"));
		plist_dict_insert_item(contDic, "container_ui", contUiDic);
		plist_dict_insert_item(contDic, "pid", plist_new_uint(pPlaylistData->ids[i]));

		plist_array_append_item(opArray, contDic);
	}
	


	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(pSyncBaseData->revision));

	*outplist = mainDic;
	return ERR_OK;
}

int CMobileDeviceWrapper::MakePlist_InsertTrack(Itdb_Track *track, plist_t *outplist)
{
	SYSTEMTIME timeBuf;
	plist_t mainDic, generalInfoDic, statsDic, avformatDic, locationDic;

	if (!outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&timeBuf);

	//general info dic
	generalInfoDic = plist_new_dict();
	plist_dict_insert_item(generalInfoDic, "grouping", plist_new_string(track->grouping));
	plist_dict_insert_item(generalInfoDic, "sort_album", plist_new_string(track->sort_album));		
	plist_dict_insert_item(generalInfoDic, "track_number", plist_new_uint(track->track_nr));		
	plist_dict_insert_item(generalInfoDic, "track_count", plist_new_uint(track->tracks));			
	plist_dict_insert_item(generalInfoDic, "artwork_cache_id", plist_new_uint(0));						//
	plist_dict_insert_item(generalInfoDic, "comment", plist_new_string(track->comment));			
	plist_dict_insert_item(generalInfoDic, "total_time_ms",  plist_new_uint((uint64_t)track->tracklen));					//	
	plist_dict_insert_item(generalInfoDic, "sort_composer", plist_new_string(track->sort_composer));
	plist_dict_insert_item(generalInfoDic, "year", plist_new_uint(track->year));		
	plist_dict_insert_item(generalInfoDic, "disc_count", plist_new_uint(track->cds));		
	plist_dict_insert_item(generalInfoDic, "album_pid", plist_new_uint(track->priv->album_pid));			
	plist_dict_insert_item(generalInfoDic, "album", plist_new_string(track->album));
	plist_dict_insert_item(generalInfoDic, "artist", plist_new_string(track->artist));
	plist_dict_insert_item(generalInfoDic, "artist_pid", plist_new_uint(track->priv->artist_pid));		
	
	if ( track->mediatype == 1 )
	{
		plist_dict_insert_item(generalInfoDic, "is_song", plist_new_bool(true));							//
	}
	else if ( track->mediatype == 2 )
	{
		plist_dict_insert_item(generalInfoDic, "is_movie", plist_new_bool(true));							//
		plist_dict_insert_item(generalInfoDic, "exclude_from_shuffle", plist_new_bool(true));				//		
		plist_dict_insert_item(generalInfoDic, "remember_bookmark", plist_new_bool(true));				//		
	}

	plist_dict_insert_item(generalInfoDic, "sort_name", plist_new_string(track->title));			
	Time_tToSystemTime(track->time_added, &timeBuf);
	plist_dict_insert_item(generalInfoDic, "date_created", GetPlistFromTime(timeBuf));		
	plist_dict_insert_item(generalInfoDic, "disc_number", plist_new_uint(0));
	plist_dict_insert_item(generalInfoDic, "sort_artist", plist_new_string(track->sort_artist));
	plist_dict_insert_item(generalInfoDic, "title", plist_new_string(track->title));				
	plist_dict_insert_item(generalInfoDic, "composer", plist_new_string(track->composer));
	plist_dict_insert_item(generalInfoDic, "description", plist_new_string(track->description));
	plist_dict_insert_item(generalInfoDic, "album_artist", plist_new_string(track->albumartist));
	plist_dict_insert_item(generalInfoDic, "sort_album_artist", plist_new_string(track->sort_albumartist));
	plist_dict_insert_item(generalInfoDic, "genre", plist_new_string(track->genre));

	//stats dic
	statsDic = plist_new_dict();
	plist_dict_insert_item(statsDic, "play_count_recent", plist_new_uint(track->recent_playcount));
	plist_dict_insert_item(statsDic, "skip_count_recent", plist_new_uint(track->recent_skipcount));
	plist_dict_insert_item(statsDic, "skip_count_user", plist_new_uint(track->skipcount));				//
	plist_dict_insert_item(statsDic, "has_been_played", plist_new_bool(false));							//
	plist_dict_insert_item(statsDic, "play_count_user", plist_new_uint(track->playcount));				//


	//avformatDic
	avformatDic = plist_new_dict();
	plist_dict_insert_item(avformatDic, "bit_rate", plist_new_uint((uint64_t)(track->bitrate / 1000)));				//
	plist_dict_insert_item(avformatDic, "audio_format", plist_new_uint(GetAudioFormat(track->filetype_marker)));			//
	plist_dict_insert_item(avformatDic, "sample_rate", plist_new_uint((uint64_t)((DWORD)track->samplerate << 16 + (DWORD)track->samplerate_low)));			//

	//locationDic
	locationDic = plist_new_dict();
	plist_dict_insert_item(locationDic, "kind", plist_new_string(track->filetype));		//

	//mainDic
	mainDic = plist_new_dict();
	plist_dict_insert_item(mainDic, "operation", plist_new_string("insert_track"));
	plist_dict_insert_item(mainDic, "item", generalInfoDic);
	plist_dict_insert_item(mainDic, "item_stats", statsDic);
	plist_dict_insert_item(mainDic, "avformat_info", avformatDic);
	plist_dict_insert_item(mainDic, "location", locationDic);
	plist_dict_insert_item(mainDic, "pid", plist_new_uint(track->dbid));						//

	*outplist = mainDic;
	
	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_InsertArtist(Itdb_Artist *artist, plist_t *outplist)
{
	plist_t mainDic, kindDic;

	if (!outplist)
		return ERR_INVALID_PARAM;

	//kindDic
	kindDic = plist_new_dict();
	plist_dict_insert_item(kindDic, "kind", plist_new_uint(2));
	plist_dict_insert_item(kindDic, "name", plist_new_string(artist->mhod));

	//mainDic
	mainDic = plist_new_dict();
	plist_dict_insert_item(mainDic, "artist", kindDic);
	plist_dict_insert_item(mainDic, "operation", plist_new_string("insert_artist"));
	plist_dict_insert_item(mainDic, "pid", plist_new_uint(artist->artist_id));

	*outplist = mainDic;

	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_InsertAlbum(Itdb_Album *album, plist_t *outplist)
{
	plist_t mainDic, kindDic;

	if (!outplist)
		return ERR_INVALID_PARAM;

	//kindDic
	kindDic = plist_new_dict();
	plist_dict_insert_item(kindDic, "kind", plist_new_uint(2));
	plist_dict_insert_item(kindDic, "name", plist_new_string(album->album_name));

	//mainDic
	mainDic = plist_new_dict();
	plist_dict_insert_item(mainDic, "album", kindDic);
	plist_dict_insert_item(mainDic, "operation", plist_new_string("insert_album"));
	plist_dict_insert_item(mainDic, "pid", plist_new_uint(album->album_id));
	*outplist = mainDic;
	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_DeleteMediaSync(guint64 primary_playlist_id, guint64 itdb_id, std::vector<TrackIDsInfo *> delTracksIDInfo, int revision, plist_t *outplist)
{
	SYSTEMTIME time;
	int i, j;
	plist_t mainDic, opArray, updateDbDic, delTrackDic, delAlbumDic, delArtistDic, updatePlaylistDic, bottomDic;
	guint64 track_id, artist_id, album_id;

	if (!outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	mainDic = plist_new_dict();
	opArray = plist_new_array();
	updateDbDic = plist_new_dict();
	
	//updateDbDic
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(primary_playlist_id));

	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(itdb_id));

	//array
	plist_array_append_item(opArray, updateDbDic);


	for (i = 0; i < (int)delTracksIDInfo.size(); i ++)
	{
		track_id = delTracksIDInfo[i]->track_id;
		artist_id = delTracksIDInfo[i]->artist_id;
		album_id = delTracksIDInfo[i]->album_id;

		//delTrackDic
		delTrackDic = plist_new_dict();
		plist_dict_insert_item(delTrackDic, "operation", plist_new_string("delete_track"));
		plist_dict_insert_item(delTrackDic, "pid", plist_new_uint(track_id));
		
		//delArtistDic
		if (artist_id > 0)
		{
			delArtistDic = plist_new_dict();
			plist_dict_insert_item(delArtistDic, "operation", plist_new_string("delete_artist"));
			plist_dict_insert_item(delArtistDic, "pid", plist_new_uint(artist_id));
		}

		//delAlbumDic
		if (album_id > 0)
		{
			delAlbumDic = plist_new_dict();
			plist_dict_insert_item(delAlbumDic, "operation", plist_new_string("delete_album"));
			plist_dict_insert_item(delAlbumDic, "pid", plist_new_uint(album_id));
		}

		//updatePlaylistDic
		for (j = 0; j < delTracksIDInfo[i]->playlists_num; j ++)
		{
			updatePlaylistDic = plist_new_dict();
			bottomDic = plist_new_dict();
			plist_dict_insert_item(bottomDic, "date_modified", GetPlistFromTime(time));
			plist_dict_insert_item(updatePlaylistDic, "container", bottomDic);
			plist_dict_insert_item(updatePlaylistDic, "operation", plist_new_string("update_playlist"));
			plist_dict_insert_item(updatePlaylistDic, "pid", plist_new_uint(delTracksIDInfo[i]->playlist_ids[j]));
			plist_array_append_item(opArray, updatePlaylistDic);
		}
		
		plist_array_append_item(opArray, delTrackDic);
		if (artist_id > 0)
			plist_array_append_item(opArray, delArtistDic);
		if (album_id > 0)
			plist_array_append_item(opArray, delAlbumDic);
	}

	//update primary playlist
	updatePlaylistDic = plist_new_dict();
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "date_modified", GetPlistFromTime(time));
	plist_dict_insert_item(updatePlaylistDic, "container", bottomDic);
	plist_dict_insert_item(updatePlaylistDic, "operation", plist_new_string("update_playlist"));
	plist_dict_insert_item(updatePlaylistDic, "pid", plist_new_uint(primary_playlist_id));
	plist_array_append_item(opArray, updatePlaylistDic);
	
	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(revision));
	*outplist = mainDic;

	return ERR_OK;
}

int CMobileDeviceWrapper::MakePlist_DeleteTracksAndPlaylistsSync(guint64 primary_playlist_id, guint64 itdb_id, std::vector<TrackIDsInfo *> delTracksIDInfo, std::vector<guint64> delPlaylistIDs, int revision, plist_t *outplist)
{
	SYSTEMTIME time;
	int i, j;
	plist_t mainDic, opArray, updateDbDic, delTrackDic, delAlbumDic, delArtistDic, updatePlaylistDic, bottomDic;
	guint64 track_id, artist_id, album_id;

	if (!outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	mainDic = plist_new_dict();
	opArray = plist_new_array();
	updateDbDic = plist_new_dict();

	//updateDbDic
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(primary_playlist_id));

	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(itdb_id));

	//array
	plist_array_append_item(opArray, updateDbDic);


	for (i = 0; i < (int)delTracksIDInfo.size(); i ++)
	{
		track_id = delTracksIDInfo[i]->track_id;
		artist_id = delTracksIDInfo[i]->artist_id;
		album_id = delTracksIDInfo[i]->album_id;

		//delTrackDic
		delTrackDic = plist_new_dict();
		plist_dict_insert_item(delTrackDic, "operation", plist_new_string("delete_track"));
		plist_dict_insert_item(delTrackDic, "pid", plist_new_uint(track_id));

		//delArtistDic
		if (artist_id > 0)
		{
			delArtistDic = plist_new_dict();
			plist_dict_insert_item(delArtistDic, "operation", plist_new_string("delete_artist"));
			plist_dict_insert_item(delArtistDic, "pid", plist_new_uint(artist_id));
		}

		//delAlbumDic
		if (album_id > 0)
		{
			delAlbumDic = plist_new_dict();
			plist_dict_insert_item(delAlbumDic, "operation", plist_new_string("delete_album"));
			plist_dict_insert_item(delAlbumDic, "pid", plist_new_uint(album_id));
		}

		//updatePlaylistDic
		for (j = 0; j < delTracksIDInfo[i]->playlists_num; j ++)
		{
			updatePlaylistDic = plist_new_dict();
			bottomDic = plist_new_dict();
			plist_dict_insert_item(bottomDic, "date_modified", GetPlistFromTime(time));
			plist_dict_insert_item(updatePlaylistDic, "container", bottomDic);
			plist_dict_insert_item(updatePlaylistDic, "operation", plist_new_string("update_playlist"));
			plist_dict_insert_item(updatePlaylistDic, "pid", plist_new_uint(delTracksIDInfo[i]->playlist_ids[j]));
			plist_array_append_item(opArray, updatePlaylistDic);
		}

		plist_array_append_item(opArray, delTrackDic);
		if (artist_id > 0)
			plist_array_append_item(opArray, delArtistDic);
		if (album_id > 0)
			plist_array_append_item(opArray, delAlbumDic);
	}

	for (i = 0; i < (int)delPlaylistIDs.size(); i ++)
	{
		plist_t contDic = plist_new_dict();
		plist_dict_insert_item(contDic, "operation", plist_new_string("delete_playlist"));
		plist_dict_insert_item(contDic, "pid", plist_new_uint(delPlaylistIDs[i]));
		plist_array_append_item(opArray, contDic);
	}

	//update primary playlist
	updatePlaylistDic = plist_new_dict();
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "date_modified", GetPlistFromTime(time));
	plist_dict_insert_item(updatePlaylistDic, "container", bottomDic);
	plist_dict_insert_item(updatePlaylistDic, "operation", plist_new_string("update_playlist"));
	plist_dict_insert_item(updatePlaylistDic, "pid", plist_new_uint(primary_playlist_id));
	plist_array_append_item(opArray, updatePlaylistDic);

	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(revision));

	*outplist = mainDic;

	return ERR_OK;
}

int CMobileDeviceWrapper::MakePlist_SendFileProgress(plist_t *plist, char *assetID, double OverallProgress, double AssetProgress)
{
	COND_RETURN (!plist, ERR_INVALID_PACKET);

	plist_t pa_list = plist_new_dict();

	plist_t params = plist_new_dict();
	plist_dict_insert_item(pa_list, "Params", params);
	{
		plist_dict_insert_item(params, "Dataclass", plist_new_string("Media"));
		plist_dict_insert_item(params, "OverallProgress", plist_new_real(OverallProgress));
		plist_dict_insert_item(params, "AssetProgress", plist_new_real(AssetProgress));
		plist_dict_insert_item(params, "AssetID", plist_new_string(assetID));
	}	
	plist_dict_insert_item(pa_list, "Command", plist_new_string("FileProgress"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	*plist = pa_list;
	return ERR_OK;
}

int CMobileDeviceWrapper::MakePlist_SendFileComplete(plist_t *plist, char *assetID, char *assetPath)
{
	COND_RETURN ( !plist | !assetPath | !assetID, ERR_INVALID_PACKET);
	char assetResult[MAX_FNAME];
	str_replace(assetPath, assetResult, safe_strlen(assetPath), ':', '/' );

	plist_t pa_list = plist_new_dict();

	plist_t params = plist_new_dict();
	plist_dict_insert_item(pa_list, "Params", params);
	{
		plist_dict_insert_item(params, "Dataclass", plist_new_string("Media"));
		plist_dict_insert_item(params, "AssetPath", plist_new_string(assetResult));
		plist_dict_insert_item(params, "AssetID", plist_new_string(assetID));
	}	
	plist_dict_insert_item(pa_list, "Command", plist_new_string("FileComplete"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	*plist = pa_list;
	return ERR_OK;

}

int	CMobileDeviceWrapper::MakePlist_PlaylistAddMediaSync(guint64 primary_playlist_id, guint64 itdb_id, guint64 playlist_id, gchar *playlist_name, int revision, plist_t *outplist, bool is_hidden)
{
	SYSTEMTIME time;
	SYSTEMTIME oldtime;
	plist_t mainDic, opArray, updateDbDic, contDic, contMainDic, contUiDic, bottomDic;

	if (!outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	memcpy(&oldtime, &time, sizeof(SYSTEMTIME));
	oldtime.wSecond = oldtime.wMilliseconds = 0;

	mainDic = plist_new_dict();
	opArray = plist_new_array();
	updateDbDic = plist_new_dict();
	contDic = plist_new_dict();
	contMainDic = plist_new_dict();
	contUiDic = plist_new_dict();


	//updateDbDic
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(primary_playlist_id));

	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(itdb_id));

	//contMainDic
	plist_dict_insert_item(contMainDic, "date_modified", GetPlistFromTime(time));
	plist_dict_insert_item(contMainDic, "name", plist_new_string(playlist_name));
	plist_dict_insert_item(contMainDic, "date_created", GetPlistFromTime(oldtime));

	//contUiDic
	plist_dict_insert_item(contUiDic, "is_reversed", plist_new_bool(0));
	plist_dict_insert_item(contUiDic, "shuffle_items", plist_new_bool(0));
	plist_dict_insert_item(contUiDic, "has_been_shuffled", plist_new_bool(0));
	plist_dict_insert_item(contUiDic, "play_order", plist_new_uint(1));
	
	if (is_hidden)
		plist_dict_insert_item(contUiDic, "is_hidden", plist_new_bool(true));

	//contDic
	plist_dict_insert_item(contDic, "container", contMainDic);
	plist_dict_insert_item(contDic, "operation", plist_new_string("insert_playlist"));
	plist_dict_insert_item(contDic, "container_ui", contUiDic);
	plist_dict_insert_item(contDic, "pid", plist_new_uint(playlist_id));

	//array
	plist_array_append_item(opArray, updateDbDic);
	plist_array_append_item(opArray, contDic);

	
	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(revision));
	*outplist = mainDic;

	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_PlaylistDeleteMediaSync(guint64 primary_playlist_id, guint64 itdb_id, guint64 playlist_id, int revision, plist_t *outplist)
{
	SYSTEMTIME time;
	SYSTEMTIME oldtime;
	plist_t mainDic, opArray, updateDbDic, contDic, bottomDic;

	if (!outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	memcpy(&oldtime, &time, sizeof(SYSTEMTIME));
	oldtime.wSecond = oldtime.wMilliseconds = 0;

	mainDic = plist_new_dict();
	opArray = plist_new_array();
	updateDbDic = plist_new_dict();
	contDic = plist_new_dict();

	//updateDbDic
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((guint64)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(primary_playlist_id));

	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(itdb_id));

	//contDic
	plist_dict_insert_item(contDic, "operation", plist_new_string("delete_playlist"));
	plist_dict_insert_item(contDic, "pid", plist_new_uint(playlist_id));

	//array
	plist_array_append_item(opArray, updateDbDic);
	plist_array_append_item(opArray, contDic);


	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(revision));
	*outplist = mainDic;

	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_UpdatePlaylistSync(UpdatePlaylistSyncPlistInfo *pSyncBaseData, plist_t *outplist)
{
	SYSTEMTIME time;
	plist_t mainDic, opArray, updateDbDic, contMainDic;
	plist_t contDic, contUiDic, trackListArray, bottomDic;
	Itdb_Track *exist_track;
	GList *gl;

	if (!pSyncBaseData || !outplist)
		return ERR_INVALID_PARAM;

	GetSystemTime(&time);
	mainDic = plist_new_dict();
	opArray = plist_new_array();

	//updateDbDic
	updateDbDic = plist_new_dict();
	bottomDic = plist_new_dict();
	plist_dict_insert_item(bottomDic, "audio_language", plist_new_uint((uint64_t)-1));
	plist_dict_insert_item(bottomDic, "subtitle_language", plist_new_uint((uint64_t)-1));
	plist_dict_insert_item(bottomDic, "primary_container_pid", plist_new_uint(pSyncBaseData->mainplist_id));
	plist_dict_insert_item(updateDbDic, "operation", plist_new_string("update_db_info"));
	plist_dict_insert_item(updateDbDic, "db_info", bottomDic);
	plist_dict_insert_item(updateDbDic, "pid", plist_new_uint(pSyncBaseData->itdb_id));

	//contDic
	contDic = plist_new_dict();
	plist_dict_insert_item(contDic, "date_modified", GetPlistFromTime(time));
	plist_dict_insert_item(contDic, "name", plist_new_string(pSyncBaseData->ext_playlist->name));
//	plist_dict_insert_item(contDic, "date_created", plist_new_uint( pSyncBaseData->ext_playlist->timestamp));

	Time_tToSystemTime(pSyncBaseData->ext_playlist->timestamp, &time);
	plist_dict_insert_item(contDic, "date_modified", GetPlistFromTime(time));

	//contUiDic
	contUiDic = plist_new_dict();
	plist_dict_insert_item(contUiDic, "is_reversed", plist_new_bool(false));
	plist_dict_insert_item(contUiDic, "shuffle_items", plist_new_bool(false));
	plist_dict_insert_item(contUiDic, "has_been_shuffled", plist_new_bool(false));
	plist_dict_insert_item(contUiDic, "album_field_order", plist_new_uint(1));
	plist_dict_insert_item(contUiDic, "play_order", plist_new_uint(1));

	//trackListArray
	{
		trackListArray = plist_new_array();
		for (gl = pSyncBaseData->ext_playlist->members; gl; gl = g_list_next(gl))
		{
			exist_track = (Itdb_Track *)gl->data;
			plist_array_append_item(trackListArray, plist_new_uint(exist_track->dbid));
		}
	}
	
	//contMainDic
	contMainDic = plist_new_dict();
	plist_dict_insert_item(contMainDic, "container", contDic);
	plist_dict_insert_item(contMainDic, "operation", plist_new_string("update_playlist"));
	plist_dict_insert_item(contMainDic, "container_ui", contUiDic);
	plist_dict_insert_item(contMainDic, "item_to_container", trackListArray);
	plist_dict_insert_item(contMainDic, "pid", plist_new_uint(pSyncBaseData->ext_playlist->id));

	plist_array_append_item(opArray, updateDbDic);
	plist_array_append_item(opArray, contMainDic);
	
	//mainDic
	plist_dict_insert_item(mainDic, "timestamp", GetPlistFromTime(time));
	plist_dict_insert_item(mainDic, "operations", opArray);
	plist_dict_insert_item(mainDic, "revision", plist_new_uint(pSyncBaseData->revision));

	*outplist = mainDic;
	return ERR_OK;

	return ERR_OK;
}

int	CMobileDeviceWrapper::FromPlist_GetDeviceMediaIDandGrappa(plist_t node, DWORD* OUT nIDMediaSync, VOID ** OUT pMediaGrappa, DWORD* OUT nlenGrappa)
{
	COND_RETURN(!node, -1);
	plist_t child1, child2, child3;
	LPVOID pBuffer = NULL;
	uint64_t grappaLen = 0;

	child1 = plist_dict_get_item(node, "Params");
	COND_RETURN (child1 == NULL || plist_get_node_type(child1) != PLIST_DICT, -1);	
	{
		if ( nIDMediaSync )
		{
			child2 = plist_dict_get_item(child1, "DataclassAnchors");
			COND_RETURN (child2 == NULL || plist_get_node_type(child2) != PLIST_DICT, -1);
			{		
				child3 = plist_dict_get_item(child2, "Media");
				COND_RETURN (child3 == NULL || plist_get_node_type(child3) != PLIST_STRING, -1);

				plist_get_string_val(child3, (char**)&pBuffer);
				*nIDMediaSync = atoi((char*)pBuffer);
			}		
		}
		if ( pMediaGrappa || nlenGrappa )
		{
			child2 = plist_dict_get_item(child1, "DeviceInfo");
			COND_RETURN (child2 == NULL || plist_get_node_type(child2) != PLIST_DICT, -1);
			{		
				child3 = plist_dict_get_item(child2, "Grappa");
				COND_RETURN (child3 == NULL || plist_get_node_type(child3) != PLIST_DATA, -1);

				plist_get_data_val(child3, (char**)pMediaGrappa, &grappaLen);

				if (nlenGrappa)
					*nlenGrappa = (DWORD)grappaLen;
			}		
		}
	}

	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_FinishedSync(int syncMediaID, plist_t *outplist)
{
	plist_t mainDic, subDic1, subDic2;

	if (!outplist)
		return ERR_INVALID_PARAM;

	mainDic = plist_new_dict();
	subDic1 = plist_new_dict();
	
	char mediaIDStr[32];
	memset(mediaIDStr, 0, sizeof(mediaIDStr));
	itoa(syncMediaID, mediaIDStr, 10);

	subDic2 = plist_new_dict();
	plist_dict_insert_item(subDic2, "Keybag", plist_new_uint(1));
	plist_dict_insert_item(subDic2, "Media", plist_new_uint(1));
	plist_dict_insert_item(subDic1, "SyncTypes", subDic2);

	subDic2 = plist_new_dict();
	

	plist_dict_insert_item(subDic2, "Media", plist_new_string(mediaIDStr));
	plist_dict_insert_item(subDic1, "DataclassAnchors", subDic2);

	plist_dict_insert_item(mainDic, "Params", subDic1);
	plist_dict_insert_item(mainDic, "Command", plist_new_string("FinishedSyncingMetadata"));
	plist_dict_insert_item(mainDic, "Session", plist_new_uint(1));

	*outplist = mainDic;
	return ERR_OK;
}

int	CMobileDeviceWrapper::MakePlist_AddFileIndexCamera(int nIndex, int nTotal, int nCurAdd, plist_t *outplist)
{
	plist_t pDict = plist_new_dict();
	plist_dict_insert_item(pDict, "index", plist_new_uint(nIndex));
	plist_dict_insert_item(pDict, "number", plist_new_uint(nCurAdd));
	plist_dict_insert_item(pDict, "total", plist_new_uint(nTotal));

	*outplist = pDict;
	return ERR_OK;
}


int CMobileDeviceWrapper::ReadSqlDB(bool bFirst)
{
	char path[MAX_FNAME] = {0};
	int nRet = ERR_OK;
		
	//================================ DDT Changed ========================================//
	/*
	int nRnd = rand() * 3 + GetTickCount() * 7;
	_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	mkdir(m_ExtractRandomFolderPath);
	*/

	_snprintf(path, sizeof(path), "%s\\MediaLibrary.sqlitedb-shm", m_ExtractRandomFolderPath);
	copyFromDevice("iTunes_Control/iTunes/MediaLibrary.sqlitedb-shm", path, 0);

	_snprintf(path, sizeof(path), "%s\\MediaLibrary.sqlitedb-wal", m_ExtractRandomFolderPath);
	copyFromDevice("iTunes_Control/iTunes/MediaLibrary.sqlitedb-wal", path, 0);

	_snprintf(path, sizeof(path), "%s\\MediaLibrary.sqlitedb", m_ExtractRandomFolderPath);
	copyFromDevice("iTunes_Control/iTunes/MediaLibrary.sqlitedb", path, 0);


	SAFE_DELETE(m_pMediaDBMgr);

	//_snprintf(path, sizeof(path), "G:\\Rijw\\Working\\elance\\IOS\\datas\\4_25\\MediaLibrary.sqlitedb");;

	m_pMediaDBMgr = new MediaDBMgr(path);

	if (m_pMediaDBMgr->tbl_container_list.size() == 0)
	{
		if ( !bFirst )	return ERR_START_SERVICE;
		AGAIN_RUN_INVALID_SOCKET(AddMainPlaylist());
		ReadSqlDB(false);
	}
	return nRet;
}


int	CMobileDeviceWrapper::SyncWithSqlDB()
{
	m_pItdbManagerByML->m_pItdb->main_playlistid = m_pMediaDBMgr->tbl_db_info_row.primary_container_pid;
	m_pItdbManagerByML->m_pItdb->priv->pid = m_pMediaDBMgr->tbl_db_info_row.db_pid;

	SyncTrackWithSqlDB();

	SyncAlbumWithSqlDB();

	SyncArtistWithSqlDB();

	SyncPlaylistWithSqlDB();	
	

	return ERR_OK;
}

int	CMobileDeviceWrapper::SyncPlaylistWithSqlDB()
{
	int i, j;
	tbl_container *container;
	tbl_container_items *container_items;
	int nRet = ERR_OK;

	//playlists
	for (i = 0; i < (int)m_pMediaDBMgr->tbl_container_list.size(); i ++)
	{
		container = m_pMediaDBMgr->tbl_container_list[i];

		//find container_items
		container_items = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_container_items_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_container_items_list[j]->container_pid == container->container_pid)
			{
				container_items = m_pMediaDBMgr->tbl_container_items_list[j];
				break;
			}
		}

		if (/*container->is_hidden != 1 && */container->smart_is_genius != 1)
		{
			Itdb_Playlist *playlist = new Itdb_Playlist();
			playlist->header_size = 0x8C;
			playlist->mhod_num = 1;
			playlist->id = container->container_pid;
			MHODData mhod;
			mhod.type = 1; //MHOD_ID_TITLE;
			mhod.data.string = (gchar *)container->name;
			mhod_to_bin(&mhod, &playlist->mhod[0], &playlist->mhod_size[0]);
			playlist->name = (gchar *)container->name;

			if (container->is_hidden == 1)
				m_pItdbManagerByML->m_pItdb->main_playlist = playlist;

			if (container_items)
			{
				for (j = 0; j < container_items->nItemPidDatas ; j ++)
				{
					OutputDebugMessage("continer_itmes : %d", container_items->nItemPidDatas);
					for (GList *gl = m_pItdbManagerByML->m_pItdb->tracks; gl; gl = g_list_next(gl))
					{
						Itdb_Track *track = (Itdb_Track *)gl->data;
						if (track->dbid == m_pMediaDBMgr->GetRealItemPid(container_items->item_pid_data[j]))
							playlist->members = g_list_insert(playlist->members, track, -1);
					}

				}				
			}

			m_pItdbManagerByML->AddPlaylist(playlist);
		}
	}

	return nRet;
}

int	CMobileDeviceWrapper::SyncTrackWithSqlDB()
{
	int i, j;
	tbl_item *item;
	tbl_album *album;
	tbl_album_artist *album_artist;
	tbl_item_artist *item_artist;
	tbl_item_extra *item_extra;
	tbl_item_stats *item_stats;
	tbl_base_location *base_location;
	tbl_genre *genre;

	Itdb_Track *newTrack = NULL;
	//vector <Itdb_Track *> delTracks;

	for (i = 0; i < (int)m_pMediaDBMgr->tbl_item_list.size(); i ++)
	{
		newTrack = (Itdb_Track*)malloc(sizeof(Itdb_Track));
		memset(newTrack, 0, sizeof(Itdb_Track));
		item = m_pMediaDBMgr->tbl_item_list[i];
		//find album
		album = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_album_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_album_list[j]->album_pid == item->album_pid)
			{
				album = m_pMediaDBMgr->tbl_album_list[j];
				break;
			}
		}

		//find album artist
		album_artist = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_album_artist_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_album_artist_list[j]->album_artist_pid == item->album_artist_pid)
			{
				album_artist = m_pMediaDBMgr->tbl_album_artist_list[j];
				break;
			}
		}

		//find item artist
		item_artist = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_item_artist_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_item_artist_list[j]->item_artist_pid == item->item_artist_pid)
			{
				item_artist = m_pMediaDBMgr->tbl_item_artist_list[j];
				break;
			}
		}

		//find item extra
		item_extra = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_item_extra_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_item_extra_list[j]->item_pid == item->item_pid)
			{
				item_extra = m_pMediaDBMgr->tbl_item_extra_list[j];
				break;
			}
		}
		if (!item_extra || item_extra->file_size == 0 || safe_strlen(item_extra->location) == 0)
			continue;

		//find item stats
		item_stats = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_item_stats_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_item_stats_list[j]->item_pid == item->item_pid)
			{
				item_stats = m_pMediaDBMgr->tbl_item_stats_list[j];
				break;
			}
		}

		//find base_location
		base_location = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_base_location_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_base_location_list[j]->base_location_id == item->base_location_id)
			{
				base_location = m_pMediaDBMgr->tbl_base_location_list[j];
				break;
			}
		}

		//find genre
		genre = NULL;
		for (j = 0; j < (int)m_pMediaDBMgr->tbl_genre_list.size(); j ++)
		{
			if (m_pMediaDBMgr->tbl_genre_list[j]->genre_id == item->genre_id)
			{
				genre = m_pMediaDBMgr->tbl_genre_list[j];
				break;
			}
		}
		
		Itdb_Track_Private *priv = (Itdb_Track_Private *)malloc(sizeof(Itdb_Track_Private));

		memset(priv, 0, sizeof(Itdb_Track_Private));
		memset(newTrack, 0, sizeof(Itdb_Track));

		if (album)
		{
			priv->album_id = album->album_pid;
			newTrack->album = (gchar *)album->album;
		}

		if (album_artist)
		{
			newTrack->albumartist = (gchar *)album_artist->album_artist;
		}

		if (item_artist)
		{
			newTrack->artist = item_artist->item_artist;
			priv->artist_id = item_artist->item_artist_pid;
		}

		if (genre)
		{
			newTrack->genre = genre->genre;
		}
		
		newTrack->bAdd = 0;
		newTrack->app_rating = 0;	//
		newTrack->artwork = NULL; //
		newTrack->artwork_count = 0; //
		newTrack->artwork_size = 0; //
		newTrack->bitrate = 0;
		newTrack->bookmark_time = item_stats ? item_stats->bookmark_time_ms : 0;
		newTrack->BPM = item_extra ? item_extra->bpm : 0;
		newTrack->category = NULL; //
		newTrack->cd_nr = 0;
		newTrack->cds = 0;
		newTrack->chapterdata = NULL;
		newTrack->checked = 0;
		newTrack->comment = item_extra ? item_extra->comment : 0;
		newTrack->compilation = item_extra ? item_extra->is_compilation : 0;
		newTrack->composer = NULL;
		newTrack->dbid = m_pMediaDBMgr->GetRealItemPid(item->item_pid);
		newTrack->dbid2 = m_pMediaDBMgr->GetRealItemPid(item->item_pid);
		newTrack->description = item_extra ? item_extra->description : 0;
		newTrack->drm_userid = 0;
		newTrack->explicit_flag = 0;
		newTrack->filetype = NULL;
		newTrack->filetype_marker = NULL;
		newTrack->flag4 = 0;
		newTrack->gapless_album_flag = 0;
		newTrack->gapless_data = 0;
		newTrack->gapless_track_flag = 0;
		//newTrack->genre = 0;
		newTrack->grouping = 0;
		newTrack->has_artwork = 0;
		newTrack->id = m_pMediaDBMgr->GetRealItemPid(item->item_pid);

		char ipod_path[256];
		safe_strcpy(ipod_path, "/");
		strcat(ipod_path, base_location->path);
		strcat(ipod_path, "/");
		strcat(ipod_path, item_extra->location);
		newTrack->ipod_path = (gchar *)_strdup(ipod_path);
		newTrack->itdb = m_pItdbManagerByML->m_pItdb;
		newTrack->keywords = 0;
		newTrack->last_skipped = 0;
		newTrack->lyrics_flag = 0;
		newTrack->mark_unplayed = 0;
		newTrack->mediatype = item_extra->media_kind;
		newTrack->mhii_link = 0;
		newTrack->movie_flag = 0;
		newTrack->obsolete = 0;
		newTrack->playcount = 0;
		newTrack->playcount2 = 0;
		newTrack->podcastrss = 0;
		newTrack->podcasturl = 0;
		newTrack->postgap = 0;
		newTrack->pregap = 0;
		newTrack->priv = priv;
		newTrack->rating = 0;
		newTrack->recent_playcount = 0;
		newTrack->recent_skipcount = 0;
		newTrack->remember_playback_position = 0;
		newTrack->samplecount = 0;
		newTrack->samplerate = 0;
		newTrack->samplerate2 = 0;
		newTrack->samplerate_low = 0;
		newTrack->season_nr = 0;
		newTrack->size = item_extra->file_size;
		newTrack->skip_when_shuffling = 0;
		newTrack->skipcount = 0;
		newTrack->sort_album = 0;
		newTrack->sort_albumartist = 0;
		newTrack->sort_artist = 0;
		newTrack->sort_composer = 0;
		newTrack->sort_title = 0;
		newTrack->sort_tvshow = 0;
		newTrack->soundcheck = 0;
		newTrack->starttime = 0;
		newTrack->stoptime = 0;
		newTrack->subtitle = 0;
		newTrack->time_added = 0;
		newTrack->time_modified = 0;
		newTrack->time_played = 0;
		newTrack->time_released = 0;
		newTrack->title = item_extra->title;
		newTrack->track_nr = 0;
		newTrack->tracklen = item_extra->total_time_ms;
		newTrack->tracks = 0;
		newTrack->transferred = 0;
		newTrack->tvepisode = 0;
		newTrack->tvnetwork = 0;
		newTrack->tvshow = 0;
		newTrack->type1 = 0;
		newTrack->type2 = 0;
		newTrack->userdata = 0;
		newTrack->userdata_destroy = 0;
		newTrack->userdata_duplicate = 0;
		newTrack->usertype = 0;
		newTrack->visible = 0;
		newTrack->volume = 0;
		newTrack->year = 0;
		itdb_track_add(m_pItdbManagerByML->m_pItdb, newTrack, -1);

// 		if (item_extra->file_size == 0 || safe_strlen(item_extra->location) == 0)
// 			delTracks.push_back(newTrack);
	}
	
// 	if (delTracks.size() > 0)
// 	{
// 		DeleteTracks(delTracks);
// 		LoadMediaData();
// 	}

	return ERR_OK;
}

int	CMobileDeviceWrapper::SyncAlbumWithSqlDB()
{

	return ERR_OK;
}

int	CMobileDeviceWrapper::SyncArtistWithSqlDB()
{

	return ERR_OK;
}


int	CMobileDeviceWrapper::LoadItdb()
{
	SAFE_DELETE(m_pRItdbManager);

	m_pRItdbManager = new ItdbManager(this);
	ERROR_DEVIO errCode = m_pRItdbManager->ReadItdb();
	return errCode.afcError;
}

int CMobileDeviceWrapper::LoadMediaData(bool bForce)
{
	int retCode = ERR_OK;
	char *deviceName;
	char *playlistName;
	PlayListDataEntity *playlist = NULL;
	MusicDataEntity *musicEntity;
	Itdb_Playlist *itdb_playlist;
	int i, j, k;
	int trackid;

	if (!bForce && m_pItdbManagerByML)
		return ERR_OK;

	//COND_RETURN(retCode = LoadItdb(), retCode);
	SAFE_DELETE(m_pItdbManagerByML);
	
	//LoadItdb();

	m_pItdbManagerByML = new ItdbManager(this);
	//m_pItdbManagerByML->m_pItdb = new Itdb_iTunesDB();
	//m_pItdbManagerByML->m_pItdb->priv = new Itdb_iTunesDB_Private();
	ReadSqlDB();
	SyncWithSqlDB();

	SAFE_DELETE(musics);
	//PrintStatusString("Loading MusicData...");
	musics = new MusicData(m_pItdbManagerByML->m_pItdb);

	SAFE_DELETE(videos);
	//PrintStatusString("Loading VideoData...");
	videos = new VideoData(m_pItdbManagerByML->m_pItdb);

	SAFE_DELETE(playlists);
	//PrintStatusString("Loading PlaylistData...");
	playlists = new PlayListData(m_pItdbManagerByML->m_pItdb);

	//delete main playlist
	
	deviceName = getDeviceName();
	for (i = 0; i < (int)playlists->m_entities.size(); i ++)
	{
		playlist = playlists->m_entities[i];
		itdb_playlist = (Itdb_Playlist *)playlist->GetPlaylistPtr();
		playlistName = playlist->GetName();

		if (itdb_playlist == m_pItdbManagerByML->m_pItdb->main_playlist)
		{
			//delete from playlist array
			playlists->m_entities.erase(playlists->m_entities.begin() + i);
			SAFE_DELETE(playlist);
			break;
		}

	}

	//sync playlist and music
	for (i = 0; i < (int)playlists->m_entities.size(); i ++)
	{
		playlist = playlists->m_entities[i];
		itdb_playlist = (Itdb_Playlist *)playlist->GetPlaylistPtr();
		GList *gl;

		for (gl = itdb_playlist->members; gl; gl = g_list_next(gl))
		{
			trackid = ((Itdb_Track *)gl->data)->id;

			for (k = 0; k < (int)musics->m_entities.size(); k ++)
			{
				musicEntity = musics->m_entities[k];
				if (musicEntity->GetTrackID() == trackid)
					playlist->AddTrack(musicEntity);
			}
		}
	}
	

	return retCode;
}

int CMobileDeviceWrapper::loadUserData(void)
{	
	char strUtf8[MAX_STR];
	WCHAR wstr[MAX_STR];
	char smsPath[MAX_FNAME] = {0}, contactPath[MAX_FNAME] = {0};
	//QDir dir_var;
	bool bSmsExist, bContactExist;

	_snprintf(smsPath, sizeof(smsPath), "%s\\sms.db", eliminateNull(m_ExtractRandomFolderPath));
	_snprintf(contactPath, sizeof(contactPath), "%s\\AddressBook.sqlitedb", eliminateNull(m_ExtractRandomFolderPath));

	std::string strSmsPath(smsPath), strContactPath(contactPath);

	bSmsExist = (GetFileAttributesW(get_Unic_from_utf8(strSmsPath.c_str(), wstr) ? wstr : NULL) == FILE_ATTRIBUTE_DIRECTORY);
	//bSmsExist = dir_var.exists(strSmsPath);
	bContactExist = (GetFileAttributesW(get_Unic_from_utf8(strContactPath.c_str(), wstr) ? wstr : NULL) == FILE_ATTRIBUTE_DIRECTORY);
	//bContactExist = dir_var.exists(strContactPath);

	if(!bSmsExist || !bContactExist /*|| refreshState*/)
	{
		// Make random folder.
		//QDir rndFolder(m_ExtractFolderPath);
 		char rndFolderName[MAX_STR] = {0};
// 		QDateTime setTime = QDateTime::fromString (QString("1970-07-18T14:15:09"), Qt::ISODate);
// 		QDateTime current = QDateTime::currentDateTime();
// 		uint msecs = setTime.time().msecsTo(current.time());
		DWORD msecs = GetTickCount();
		_snprintf(rndFolderName, sizeof(rndFolderName), "%s\\mobiletools%d", m_ExtractFolderPath, msecs);
		CreateDirectoryW(get_Unic_from_utf8(rndFolderName, wstr) ? wstr : NULL, NULL);
		//rndFolder.mkdir(rndFolderName);

		_snprintf(rndFolderName, sizeof(rndFolderName), "\\mobiletools%d", msecs);
		strcpy_s(m_ExtractRandomFolderPath, MAX_FNAME, m_ExtractFolderPath);
		strcat_s(m_ExtractRandomFolderPath, MAX_FNAME, rndFolderName);
		//strcpy(m_ExtractRandomFolderPath, "C:");

		// Generate UserDatas.zip
		char saveUserDataZipPath[MAX_FNAME] = {0};
		_snprintf(saveUserDataZipPath, sizeof(saveUserDataZipPath), "%s\\UserDatas.zip", m_ExtractRandomFolderPath);
		GenerateUserDatasZip(saveUserDataZipPath);
		
	
		// Generate UserDatas
		//QString curExePathString = QCoreApplication::applicationFilePath();
		//curExePathString.replace("/", "\\");
// 		QByteArray ba = curExePathString.toUtf8();
// 		const char *curExePath = ba.data();
		char extractUserDatasPath[MAX_STR] = {0};
		

		_snprintf(extractUserDatasPath, sizeof(extractUserDatasPath), "\"%s\\..\\7z.exe\" e \"%s\\UserDatas.zip\" -o\"%s\\\"\n"
			, get_utf8_from_unic(GetMainModulePath(), strUtf8) ? strUtf8 : ""
			, m_ExtractRandomFolderPath, m_ExtractRandomFolderPath);

		//mahy
		if ( !RunExtractCommand(extractUserDatasPath) )
			return ERR_FILE_OPEN;
		
		/*QProcess *myProcess = new QProcess(this);
		//myProcess->start(extractUserDatasPath, 0);
		myProcess->execute(extractUserDatasPath);
		myProcess->waitForFinished();

		//QString strOut = myProcess->readAllStandardOutput();
		//QMessageBox::information(this, "Warning", strOut);
		//QProcess::execute(extractUserDatasPath);*/

		// Rename UserDatas to UserDatas.dat
		char saveUserDatasPath[MAX_FNAME] = {0};
		_snprintf(saveUserDatasPath, sizeof(saveUserDatasPath), "%s\\UserDatas", m_ExtractRandomFolderPath);
// 		char saveUserDatasDatPath[MAX_FNAME] = {0};
// 		_snprintf(saveUserDatasDatPath, sizeof(saveUserDatasDatPath), "%s\\UserDatas.dat", m_ExtractRandomFolderPath);

//		rename(saveUserDatasPath, saveUserDatasDatPath);

// 		QFile sourceFile(saveUserDatasPath), renameFile(saveUserDatasDatPath);
// 		sourceFile.open(QIODevice::ReadOnly);
// 		renameFile.open(QIODevice::WriteOnly);
// 		renameFile.write(sourceFile.readAll());
// 		sourceFile.remove();
// 		sourceFile.close();
// 		renameFile.close();
	
		// Generate sqldb.	RJW		
// 		QFile file(saveUserDatasDatPath);
// 		file.open(QFile::ReadOnly);
		DWORD mapFileSize = get_filesize(saveUserDatasPath);
 		//DWORD mapFileSize = get_filesize(saveUserDatasDatPath);
		if ( mapFileSize <= 0 )
			return ERR_FILE_OPEN;
// 		uchar *pBMemory = file.map(0, mapFileSize);
// 
//		BYTE *pBMemory = NULL;

// 		HANDLE hfUserData = CreateFileW(get_Unic_from_utf8(saveUserDatasPath, wstr) ? wstr : NULL, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
// 		if (hfUserData == INVALID_HANDLE_VALUE)
// 			return ERR_FILE_OPEN;
// 		HANDLE hMap = CreateFileMapping(hfUserData, NULL, PAGE_READONLY, 0, mapFileSize, NULL);
// 		if (!hMap)
// 			return ERR_FILE_OPEN;
// 
// 		pBMemory = (BYTE*)MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, mapFileSize);

		//dGetFP(saveUserDatasPath, (void**)&pBMemory);
		//GetFP(saveUserDatasDatPath, (void**)&pBMemory);
		//BYTE *hMapView = pBMemory;

		FILE *fpUD = utf8_fopen(saveUserDatasPath, "rb");
		if ( !fpUD )
			return ERR_FILE_OPEN;

		//if (pBMemory) 
		{
			char	*pMheaderContent;
			int		headerSize = 0;
			char	sqlSaveFilePath[MAX_FNAME] = {0};
			char	*pMsqlFileNameLenContent, *pMsqlFilePath, pMsqlFileName[MAX_FNAME] = {0};
			int		sqlFileNameOffset = 0;
			int		sqlFileNameLen = 0, filenameLen = 0;
			char	*pMsqlFileSizeContent;
			int		sqlFileSizeOffset = 0;
			int		sqlFileSize = 0, filesizeLen = 0;
			char	*sqlFileContent;
			int		idx = (int)"070707";

			DWORD diffMemory = 0;

			DWORD idHeader = 0;
			myfread(&idHeader, sizeof(DWORD), fpUD, diffMemory);
			if (idHeader == *(DWORD *)idx)
			{
				headerSize = 0x4C;
				sqlFileNameOffset = 0x3B;
				sqlFileNameLen = 6;
				sqlFileSizeOffset = 0x41;
				sqlFileSize = 11;
			}
			else
			{
				headerSize = 0x1C;
				sqlFileNameOffset = 0x14;
				sqlFileNameLen = 4;
				sqlFileSizeOffset = 0x18;
				sqlFileSize = 4;
			}
			pMheaderContent = (char *)malloc(headerSize);
			pMsqlFileNameLenContent = (char *)malloc(sqlFileNameLen);
			pMsqlFileSizeContent = (char *)malloc(sqlFileSize);
			char* tmpstr;
			while (1)
			{
				//memcpy(pMheaderContent, pBMemory + diffMemory, headerSize);
				myfread(pMheaderContent, headerSize, fpUD, diffMemory);

				memcpy(pMsqlFileNameLenContent, (char *)(pMheaderContent + sqlFileNameOffset), sqlFileNameLen);
				sscanf_s(pMsqlFileNameLenContent, "%o", &filenameLen);

				memcpy(pMsqlFileSizeContent, (char *)(pMheaderContent + sqlFileSizeOffset), sqlFileSize);
				sscanf_s(pMsqlFileSizeContent, "%o", &filesizeLen);

				if (filesizeLen > 0)
				{
					pMsqlFilePath = (char *)malloc(filenameLen);
					//memcpy(pMsqlFilePath, (char *)(pBMemory + diffMemory + headerSize), filenameLen);
					myfread(pMsqlFilePath, filenameLen, fpUD, diffMemory + headerSize);

					//sqlFileContent = (char *)(pBMemory + diffMemory + headerSize + filenameLen);
// 					sqlFileContent = (char *)malloc(filesizeLen);
// 					memcpy(sqlFileContent, (char *)(pBMemory + headerSize + filenameLen), filesizeLen);

					if (strstr(pMsqlFilePath, "sms.db-wal") != NULL)
					{
						strcpy_s(pMsqlFileName, "sms.db-wal");
					}
					else if (strstr(pMsqlFilePath, "sms.db-shm") != NULL)
					{
						strcpy_s(pMsqlFileName, "sms.db-shm");
					}
					else if (strstr(pMsqlFilePath, "sms.db") != NULL)
					{
						tmpstr=pMsqlFilePath;
						tmpstr+=(strlen(tmpstr)-6);
						if (!strcmp(tmpstr,"sms.db"))
						{
							strcpy_s(pMsqlFileName, "sms.db");
						}
					}
					else if (strstr(pMsqlFilePath, "AddressBook.sqlitedb-wal") != NULL)
					{
						
						strcpy_s(pMsqlFileName, "AddressBook.sqlitedb-wal");
					}
					else if (strstr(pMsqlFilePath, "AddressBook.sqlitedb-shm") != NULL)
					{
						strcpy_s(pMsqlFileName, "AddressBook.sqlitedb-shm");
					}
					else if (strstr(pMsqlFilePath, "AddressBook.sqlitedb") != NULL)
					{
						strcpy_s(pMsqlFileName, "AddressBook.sqlitedb");
					}

					if (strlen(pMsqlFileName) > 0)
					{
						_snprintf(sqlSaveFilePath, sizeof(sqlSaveFilePath), "%s\\", m_ExtractRandomFolderPath);
						strcat_s(sqlSaveFilePath, pMsqlFileName);

						FILE *fp = utf8_fopen(sqlSaveFilePath, "wb");
						if ( !fp )
							break;

						freadandfwrite(fpUD, diffMemory + headerSize + filenameLen, fp, filesizeLen);
						//fwrite(sqlFileContent, 1, filesizeLen, fp);
						SAFE_FCLOSE(fp);
					}

					free(pMsqlFilePath);
					//free(sqlFileContent);

					memset(pMsqlFileName, 0x0, sizeof(pMsqlFileName));
				}
				else if (filenameLen > 0)
				{
					pMsqlFilePath = (char *)malloc(filenameLen);
					//memcpy(pMsqlFilePath, (char *)(pBMemory + diffMemory + headerSize), filenameLen);
					myfread(pMsqlFilePath, filenameLen, fpUD, diffMemory + headerSize);

					if (strstr(pMsqlFilePath, "TRAILER!!!") != NULL)
					{
						free(pMsqlFilePath);
						break;
					}

					free(pMsqlFilePath);
				}

				//pBMemory += headerSize + filenameLen + filesizeLen;
				diffMemory += headerSize + filenameLen + filesizeLen;
				//if ( (pBMemory - hMapView) >= mapFileSize)
				if ( diffMemory >= mapFileSize)
					break;
			}

			free(pMheaderContent);
			free(pMsqlFileNameLenContent);
			free(pMsqlFileSizeContent);

// 			UnmapViewOfFile(hMapView);
// 			CloseHandle(hMap);
// 			CloseHandle(hfUserData)	;			
// 			//file.unmap(hMapView);
		}
		//file.close();
		SAFE_FCLOSE(fpUD);


		// Remove UserDatas.zip and UserDatas.dat
		DeleteFileW(get_Unic_from_utf8(saveUserDataZipPath, wstr) ? wstr : NULL);
		DeleteFileW(get_Unic_from_utf8(saveUserDatasPath, wstr) ? wstr : NULL);
		//QFile zipFile(saveUserDataZipPath), datFile(saveUserDatasDatPath);
		//if (QFile::exists(saveUserDataZipPath))
		//	zipFile.remove();
		//if (QFile::exists(saveUserDatasDatPath))
		//	datFile.remove();
// 		zipFile.close();
// 		datFile.close();
	}

//	refreshState = false;


	/*
	char smsPath[MAX_FNAME] = {0}, contactPath[MAX_FNAME] = {0};
	QDir dir_var;
	bool bSmsExist, bContactExist;

	_snprintf(smsPath, sizeof(smsPath), "%s\\sms.db", eliminateNull(g_pCurrentDevice->m_ExtractFolderPath));
	_snprintf(contactPath, sizeof(contactPath), "%s\\AddressBook.sqlitedb", eliminateNull(g_pCurrentDevice->m_ExtractFolderPath));

	QString strSmsPath(smsPath), strContactPath(contactPath);

	bSmsExist = dir_var.exists(strSmsPath);
	bContactExist = dir_var.exists(strContactPath);

	if(!bSmsExist || !bContactExist)
	{
		g_pCurrentDevice->extractFromBackup("HomeDomain", "Library/SMS/sms.db", NULL, NULL);
		g_pCurrentDevice->extractFromBackup("HomeDomain", "Library/AddressBook/AddressBook.sqlitedb", NULL, NULL);
	}
	m_pSmsWidget->refreshData();
	*/
	return ERR_OK;
}

int	CMobileDeviceWrapper::LoadAppData()
{
	int nRet = ERR_OK;
	m_rjwTest = 0;
	AGAIN_RUN_INVALID_SOCKET(LoadAppList());
	AGAIN_RUN_INVALID_SOCKET(FindAppName());
	AGAIN_RUN_INVALID_SOCKET(GetLoadIcon());
	m_rjwTest = -1;
	return nRet;
}

int	CMobileDeviceWrapper::LoadAppList()
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;

	SAFE_DELETE(apps);
	apps = new AppData(this);

	if ( !StartServiceInstallation() )	return ERR_START_SERVICE;

	if ( !m_hThread )
		m_hThread = CreateThread(NULL, 0, InstallationThreadProc, (LPVOID)this, 0, NULL);	
	//MakePlist_AppArchive
	AppData::MakePlist_AppBrowse(false, &pSend);
	NO_NULL_GOTO_M(SendPlistMsgInstall(pSend), LOC_COMMON_END_M);

	while ( 1 )
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		int nApps = apps->AddAppFromPlist(pRecv);
		if ( nApps == 0 )
			break;
		else if ( nApps < 0 )
			nRet = ERR_INVALID_PACKET;
	}

LOC_COMMON_END_M:
	KillSockThread();
	FinishServiceInstallation();

	plist_safe_free(pSend);
	plist_safe_free(pRecv);
	//MakePlist_RequestSyncData(
	

	return nRet;
}

int	CMobileDeviceWrapper::FindAppName()
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;

	if ( !StartServiceSpringBoard() )	return ERR_START_SERVICE;
	if ( !m_hThread )
		m_hThread = CreateThread(NULL, 0, SpringBoardThreadProc, (LPVOID)this, 0, NULL);	

	AppData::MakePlist_formatVersion(&pSend);
	NO_NULL_GOTO_M(SendPlistMsgSpringBoard(pSend), LOC_COMMON_END_M);

	//while ( 1 )
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		int nApps = apps->FindAppNameFromPlist(pRecv);
// 		if ( nApps == 0 )
// 			break;
// 		else if ( nApps < 0 )
// 			nRet = ERR_INVALID_PACKET;
	}
LOC_COMMON_END_M:

	plist_safe_free(pSend);
	plist_safe_free(pRecv);

	KillSockThread();
//	FinishServiceSpringBoard();
	return nRet;
}

int	CMobileDeviceWrapper::GetLoadIcon()
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;

	if ( !StartServiceSpringBoard() )	return ERR_START_SERVICE;
	if ( !m_hThread )
		m_hThread = CreateThread(NULL, 0, SpringBoardThreadProc, (LPVOID)this, 0, NULL);	


	for (int i = 0; i < apps->getCount(); i++)
	{
		plist_safe_free(pSend);
		apps->MakePlist_getIcon(i, &pSend);
		NO_NULL_GOTO_M(SendPlistMsgSpringBoard(pSend), LOC_COMMON_END_M);

		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		nRet = apps->SetAppIcon(i, pRecv);
	}
LOC_COMMON_END_M:

	plist_safe_free(pSend);
	plist_safe_free(pRecv);

	KillSockThread();
	FinishServiceSpringBoard();
	return nRet;
}

#define COMPLETE_ARCHIVE	1
#define ALREADY_ARCHIVE	2

//#define MOBILE_ARCHIEVE_MODE

int	CMobileDeviceWrapper::ExportApp(char *bundleID, char *dstPCPath, FILE *fp)
{
	int nRet = ERR_OK;
	wchar_t wstr1[MAX_STR];
	char strZipFile[MAX_STR];
	wchar_t wstrZipFile[MAX_STR];
	char extractCommand[MAX_STR];
	char strUtf8[MAX_STR];

	m_rjwTest = 0;
	
#ifdef MOBILE_ARCHIEVE_MODE
	if ( !StartServiceInstallation() )	return ERR_START_SERVICE;

	if ( !m_hThread )
		m_hThread = CreateThread(NULL, 0, InstallationThreadProc, (LPVOID)this, 0, NULL);	

	// Send Archive command and recieve percent of archive
	int statusArchive = 0;
	NO_NULL_GOTO_M(ArchiveApp(bundleID, &statusArchive), LOC_COMMON_END_M);

	if ( statusArchive == ALREADY_ARCHIVE )
	{
		NO_NULL_GOTO_M(RemoveArchive(bundleID), LOC_COMMON_END_M);
		NO_NULL_GOTO_M(ArchiveApp(bundleID, &statusArchive), LOC_COMMON_END_M);
	}
	
	COND_FAIL_GOTO( (statusArchive != COMPLETE_ARCHIVE), ERR_INVALID_PACKET, LOC_COMMON_END_M );
	// read archive file
	char srcPath[MAX_FNAME];
	sprintf(srcPath, "/ApplicationArchives/%s.zip", bundleID);
	if ( dstPCPath )
	{
		char dstPath[MAX_FNAME];
		sprintf(dstPath, "%s/%s.ipa", dstPCPath, apps->GetAppName(bundleID));

		if ( !ReadToDestPathFromDevice(srcPath, dstPath) )
			nRet = ERR_FILEACCESS;
	}
	else if ( fp )
	{
		ERROR_DEVIO errCode = ReadToFileFromDevice(srcPath, fp);
		nRet = errCode.mainError;
	}

	RemoveArchive(bundleID);
#else
	BOOL bExistApp= FALSE;
	HSOCKET hSockApp = NULL;
	AFCConnectionRef refApp = NULL;
	COND_FAIL_GOTO_(IsExistMobileApp(&bExistApp, &hSockApp, bundleID), LOC_COMMON_END_M);

	COND_FAIL_GOTO ( !bExistApp, ERR_NOTEXIST_MA, LOC_COMMON_END_M );	

	COND_FAIL_GOTO(g_pDllsWrapper->AFCConnectionOpen((void*)hSockApp, 0, &refApp), ERR_AFC_CONNECT, LOC_COMMON_END_M);

	int nRnd = rand() * 3 + GetTickCount() * 7;
	char ipaPathInDevice[MAX_FNAME];
	_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	//mkdir(m_ExtractRandomFolderPath);
	wchar_t zipForExtract[MAX_FNAME];

	ReadDirectoryFromDevice(m_ExtractRandomFolderPath, (char*)"/", refApp);

	//get_Unic_from_utf8(m_ExtractFolderPath, wstrZipFile);
	strcpy(strZipFile, m_ExtractFolderPath);
	strcat(strZipFile, "\\tempapp.zip");

	_snprintf(extractCommand, sizeof(extractCommand), "\"%s\\..\\7z.exe\" a -tzip \"%s\" \"%s\\*\""
		, get_utf8_from_unic(GetMainModulePath(), strUtf8) ? strUtf8 : ""
		, strZipFile
		, m_ExtractRandomFolderPath);

	COND_FAIL_GOTO( !RunExtractCommand(extractCommand), ERR_FILE_OPEN, LOC_COMMON_END_M );

// 	ZipFile(get_Unic_from_utf8(m_ExtractRandomFolderPath, wstr1) ? wstr1 : NULL 
// 		, wstrZipFile);

	COND_FAIL_GOTO(GetFileAttributesW(get_Unic_from_utf8(strZipFile, wstrZipFile) ? wstrZipFile : NULL) == INVALID_FILE_ATTRIBUTES, ERR_FILE_MANAGE, LOC_COMMON_END_M);

	if ( dstPCPath )
	{
		char dstPath[MAX_FNAME];
		sprintf(dstPath, "%s/%s.ipa", dstPCPath, apps->GetAppName(bundleID));
		get_Unic_from_utf8(dstPath, wstr1);
		MoveFileW(wstrZipFile, wstr1);
	}
	else
	{
		FILE *fpIpa = _wfopen(wstrZipFile, L"rb");
		freadandfwrite(fpIpa, 0, fp, get_filesize_fp(fpIpa));
		fclose(fpIpa);
		DeleteFileW(wstrZipFile);
	}
#endif
	
LOC_COMMON_END_M:
	m_rjwTest = -1;
	//KillSockThread();
#ifdef MOBILE_ARCHIEVE_MODE
	FinishServiceInstallation();
#endif

	return nRet;
}

int CMobileDeviceWrapper::ArchiveApp(char *bundleID, int *status)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;
	char *strStatus = NULL;

	COND_FAIL_GOTO ( (!bundleID || !status), ERR_INVALID_PARAM, LOC_COMMON_END_M );

	AppData::MakePlist_AppArchive(bundleID, &pSend);
	NO_NULL_GOTO_M(SendPlistMsgInstall(pSend), LOC_COMMON_END_M);

	*status = 0;
	//m_csSock=m_sk_installation;
	
	while ( 1 )
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgInstall(&pRecv), LOC_COMMON_END_M);
		//NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		SAFE_FREE(strStatus);
		if ( AppData::GetStatusFromPlist(pRecv, &strStatus) && strcmp(strStatus, "Complete") == 0 )
		{
			*status = COMPLETE_ARCHIVE;
			break;
		}
		else if ( AppData::IsPlistErrorAlreadyExist(pRecv) )
		{
			*status = ALREADY_ARCHIVE;
			break;
		}			

		if ( apps->GetPercentAppArchieve(pRecv) < 0 )
			break;
	}
	COND_FAIL_GOTO ( !*status, ERR_INVALID_PACKET, LOC_COMMON_END_M );
LOC_COMMON_END_M:
	SAFE_FREE(strStatus);
	plist_safe_free(pSend);
	plist_safe_free(pRecv);
	return nRet;
}

int CMobileDeviceWrapper::RemoveArchive(char *bundleID)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;
	char *strStatus = NULL;

	bool bNotRemove = true;

	plist_safe_free(pSend);
	AppData::MakePlist_RemoveArchive(bundleID, &pSend);
	NO_NULL_GOTO_M(SendPlistMsgInstall(pSend), LOC_COMMON_END_M);

	while ( 1 )
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgInstall(&pRecv), LOC_COMMON_END_M);

		SAFE_FREE(strStatus);
		if ( AppData::GetStatusFromPlist(pRecv, &strStatus) 
			&& strcmp(strStatus, "Complete") == 0 )
		{
			bNotRemove = false;
			break;
		}
	}

LOC_COMMON_END_M:
	if ( bNotRemove )
	{
		//MessageBoxA(NULL, "Fail", "App", MB_OK);
	}
	SAFE_FREE(strStatus);
	plist_safe_free(pSend);
	plist_safe_free(pRecv);
	return nRet;
}

#define EXTRACT_MODE

int CMobileDeviceWrapper::InstallApp(char* appPath, FILE *fpIBD, __int64 offset, __int64 sizeApp)
{
	int nRet = ERR_OK;
	WCHAR wstr[MAX_STR];
	char strUtf8[MAX_STR];

	// copy ipa file the zip file to temporary 
	OutPutStringToFile("InstallApp : start ");
	if ( appPath )
	{ COND_FAIL_GOTO ( get_filesize(appPath) <= 0, ERR_FILE_OPEN, LOC_COMMON_END ); }
	else
	{ COND_FAIL_GOTO ( !fpIBD || !sizeApp, ERR_FILE_OPEN, LOC_COMMON_END ); }

	OutPutStringToFile("App restore : start 1");

	int nRnd = rand() * 3 + GetTickCount() * 7;
	char ipaPathInDevice[MAX_FNAME];
	sprintf(ipaPathInDevice, "/PublicStaging/%d.ipa", nRnd);
#ifdef EXTRACT_MODE
	_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	mkdir(m_ExtractRandomFolderPath);
	wchar_t zipForExtract[MAX_FNAME];

	wcscpy(zipForExtract, get_Unic_from_utf8(m_ExtractRandomFolderPath, wstr) ? wstr : NULL);
	wcscat(zipForExtract, L"\\InstallIpa.zip");
	if ( appPath )
	{
		COND_FAIL_GOTO( !CopyFileW(get_Unic_from_utf8(appPath, wstr) ? wstr : NULL, zipForExtract, FALSE), ERR_FILEACCESS, LOC_COMMON_END);
	}
	else if ( fpIBD )
	{
		FILE *fpZip = NULL;		

		char *pAppContent = (char*)malloc(sizeApp);
		COND_FAIL_GOTO(myfread(pAppContent, sizeApp, fpIBD, offset), ERR_INVLAID_IBD, LOC_COMMON_END);

		COND_FAIL_GOTO( (sizeApp != SetFP((char*)(get_utf8_from_unic((const WCHAR*)zipForExtract, strUtf8) ? strUtf8 : NULL), pAppContent, sizeApp))
			, ERR_FILEACCESS, LOC_COMMON_END);
	}
	// extract zip file to temporary 
	wchar_t dirForExtract[MAX_FNAME];
	wcscpy(dirForExtract, get_Unic_from_utf8(m_ExtractRandomFolderPath, wstr) ? wstr : NULL);
	wcscat(dirForExtract, L"\\DirExtract");

	DWORD dwType = GetFileAttributesW(dirForExtract);
	if ( dwType != FILE_ATTRIBUTE_DIRECTORY )
	{
		COND_FAIL_GOTO( !CreateDirectoryW(dirForExtract, NULL), ERR_DIRECTORYACCESS, LOC_COMMON_END);
	}


	COND_FAIL_GOTO( !Unzip2Folder(zipForExtract, dirForExtract), ERR_FILE_OPEN, LOC_COMMON_END);
	// copy all files directory in pc to '/PublicStaging'


	COND_FAIL_GOTO ( CopyDirectoryToDevice(dirForExtract, ipaPathInDevice), ERR_DEVIO, LOC_COMMON_END );

#else

	if ( appPath )
	{ COND_FAIL_GOTO(!WriteToDevice(NULL, appPath, ipaPathInDevice), ERR_FILEACCESS, LOC_COMMON_END); }
	else if ( fpIBD )
	{ COND_FAIL_GOTO(!WriteFileToDevice(NULL, fpIBD, offset, sizeApp, ipaPathInDevice), ERR_FILEACCESS, LOC_COMMON_END); }
#endif
	
	OutPutStringToFile("App restore : start 2");

	BOOL bComplete = FALSE;
	nRet = InstallPackage(ipaPathInDevice);

	//RemoveDirectory(ipaPathInDevice);
	//install ipa

LOC_COMMON_END:

	return nRet;
}

int CMobileDeviceWrapper::InstallPackage(char* pathIpa)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;
	char *strStatus = NULL;
	
	m_rjwTest = 0;
	COND_FAIL_GOTO ( !pathIpa, ERR_INVALID_PARAM, LOC_COMMON_END_M );

	if ( !StartServiceInstallation() )	return ERR_START_SERVICE;

	AppData::MakePlist_InstallPackage(pathIpa, &pSend);
	NO_NULL_GOTO_M(SendPlistMsgInstall(pSend), LOC_COMMON_END_M);

	do {
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(RecvPlistMsgInstall(&pRecv), LOC_COMMON_END_M);

		SAFE_FREE(strStatus);
		if ( AppData::GetStatusFromPlist(pRecv, &strStatus) 
			&& strcmp(strStatus, "Complete") == 0 )
		{
			break;
		}
		
		SAFE_FREE(strStatus);
		if ( AppData::GetErrorFromPlist(pRecv, &strStatus) )
		{
			nRet = ERR_NOTSUPPORTED;
			break;
		}

	}while(1);

LOC_COMMON_END_M:
	FinishServiceInstallation();
	SAFE_FREE(strStatus);
	plist_safe_free(pRecv);
	plist_safe_free(pSend);

	m_rjwTest = -1;
	return nRet;
}

int CMobileDeviceWrapper::UninstallApp(char* bundleID)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;
	char *strStatus = NULL;
	COND_FAIL_GOTO ( !bundleID, ERR_INVALID_PARAM, LOC_COMMON_END_M );

	m_rjwTest = 0;

	if ( !StartServiceInstallation() )	return ERR_START_SERVICE;

	if ( !m_hThread )
		m_hThread = CreateThread(NULL, 0, InstallationThreadProc, (LPVOID)this, 0, NULL);	

	AppData::MakePlist_AppUninstall(bundleID, &pSend);
	NO_NULL_GOTO_M(SendPlistMsgInstall(pSend), LOC_COMMON_END_M);

	BOOL bGenerated = FALSE;
	while ( 1 )
	{
		plist_safe_free(pRecv);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);

		SAFE_FREE(strStatus);
		if ( AppData::GetStatusFromPlist(pRecv, &strStatus) 
			&& strcmp(strStatus, "GeneratingApplicationMap") == 0 )
		{
			bGenerated = TRUE;
			break;		
		}

		if ( apps->GetPercentAppArchieve(pRecv) < 0 )
			break;
	}

	COND_FAIL_GOTO ( !bGenerated, ERR_INVALID_PACKET, LOC_COMMON_END_M );
LOC_COMMON_END_M:
	FinishServiceInstallation();
	SAFE_FREE(strStatus);
	plist_safe_free(pRecv);
	plist_safe_free(pSend);
		
	m_rjwTest = -1;
	return nRet;
}

int CMobileDeviceWrapper::UninstallAllApps()
{
	LoadAppList();

	for ( int i = 0; i < apps->getCount(); i++ )
	{
		UninstallApp(apps->GetEntity(i)->GetCFBundleIdentifier());
		Sleep(200);
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::ApplyDBToDevice(char *sourcePath, char *devicePath)
{
	char sourcePathBuf[MAX_FNAME], destPathBuf[MAX_FNAME];
	if ( !WriteToDevice(NULL, sourcePath, devicePath) )
		return ERR_FILEACCESS;

	sprintf(sourcePathBuf, "%s-wal", sourcePath);
	if ( PathFileExistsA(sourcePath) && get_filesize(sourcePath) > 0 )
	{
		sprintf(destPathBuf, "%s-wal", devicePath);
		if ( !WriteToDevice(NULL, sourcePathBuf, destPathBuf) )
			return ERR_FILEACCESS;
	}
	else
	{
		if ( g_pDllsWrapper->AFCRemovePath(m_AfcConnection, destPathBuf) )
			return ERR_FILEACCESS;
	}

	sprintf(sourcePathBuf, "%s-shm", sourcePath);
	if ( PathFileExistsA(sourcePath) && get_filesize(sourcePath) > 0 )
	{
		sprintf(destPathBuf, "%s-shm", devicePath);
		if ( !WriteToDevice(NULL, sourcePathBuf, destPathBuf) )
			return ERR_FILEACCESS;
	}
	else
	{
		if ( g_pDllsWrapper->AFCRemovePath(m_AfcConnection, destPathBuf) )
			return ERR_FILEACCESS;
	}

	return ERR_OK;
}

int CMobileDeviceWrapper::LoadVoiceMemoData()
{
	if ( !m_bExistVoiceMemo )
		return ERR_OK;

	char path[MAX_FNAME] = {0};
	int nRet = ERR_OK;

	int nRnd = rand() * 3 + GetTickCount() * 7;
	_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	mkdir(m_ExtractRandomFolderPath);

	_snprintf(path, sizeof(path), "%s\\Recordings.sqlitedb-shm", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("/Recordings/Recordings.db-shm", path);

	_snprintf(path, sizeof(path), "%s\\Recordings.sqlitedb-wal", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("/Recordings/Recordings.db-wal", path);

	_snprintf(path, sizeof(path), "%s\\Recordings.sqlitedb", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("/Recordings/Recordings.db", path);

	SAFE_DELETE(voicememos);
	voicememos = new VoiceMemoData(this, path);
	return ERR_OK;
}

int	CMobileDeviceWrapper::ExportVoiceMemo(char *devicePath, char *pcPath)
{
	VoiceMemoDataEntity* vmEntity = voicememos->GetEntity(devicePath);
	char pcFilePath[MAX_STR];
	if ( vmEntity )
	{
		char realFileName[MAX_STR];
		safe_strcpy(realFileName, GetMobileFileNamePos(devicePath));
		realFileName[safe_strlen(realFileName) - 4] = 0;
		sprintf(pcFilePath, "%s/%s(%s).%s"
			, pcPath
			, vmEntity->GetName()
			, realFileName
			, GetFileExtPos(vmEntity->GetFilePath()));
		
		ReadToDestPathFromDevice(devicePath, pcFilePath);
	}
	return ERR_OK;
}

int	CMobileDeviceWrapper::DeleteVoiceMemo(vector<char*>& vmPaths, BOOL *arrayResults)
{
	int nRet = ERR_OK;
	if ( !voicememos->RemoveInRecordingDB(vmPaths, arrayResults) ) // delete from db in harddisk
		return ERR_SQL_EXEC;
	
	if ( ERR_OK != ApplyDBToDevice(voicememos->GetDBPath(), VoiceMemoDBPath[0]) )
	{
		return ERR_FILEACCESS;
	}	

	Sleep(10);
	for(int i = 0; i < vmPaths.size(); i++)
	{
		if ( arrayResults[i] )
		{
			g_pDllsWrapper->AFCRemovePath(m_AfcConnection, vmPaths[i]);
			Sleep(10);
		}
	}	
	
	g_pDllsWrapper->AFCRemovePath(m_AfcConnection, "/Recordings/CustomLabels.plist");

	Sleep(0x9C4);
LOC_COMMON_END:
	return nRet;
}


int	CMobileDeviceWrapper::AddVoiceMemo(vector<char*>& audioFiles, BOOL *arrayResults)
{
//	voicememos->RemoveInRecordingDB()
	int nRet = ERR_OK;
	if ( ERR_OK == (nRet = voicememos->AddToRecordingDB(audioFiles, arrayResults)) )
	{
		ApplyDBToDevice(voicememos->GetDBPath(), VoiceMemoDBPath[0]);
		Sleep(10);
		g_pDllsWrapper->AFCRemovePath(m_AfcConnection, "/Recordings/CustomLabels.plist");
		Sleep(0x9C4);
	}
	
	return nRet;
}

int	CMobileDeviceWrapper::RestoreVoiceMemos(char *restoreFile, VOICEMEMO_HEADER* pVoiceMemoHeader)
{

	return ERR_OK;
}


int CMobileDeviceWrapper::MakePlist_RequestSyncData(plist_t *out_list)
{
	#define HOSTNAME_MAX_LEN		100
	char strUtf8[MAX_STR];
	plist_t pa_list = plist_new_dict();

	plist_t params = plist_new_dict();
	{
		plist_t hostinfo = plist_new_dict();
		{
			char hostname[HOSTNAME_MAX_LEN];
			gethostname(hostname, HOSTNAME_MAX_LEN);
			plist_dict_insert_item(hostinfo, "SyncHostName", plist_new_string(hostname));

			plist_t sync_class = plist_new_array();
			{
				plist_array_append_item(sync_class, plist_new_string("Photo"));
				plist_array_append_item(sync_class, plist_new_string("Data"));
			}
			plist_dict_insert_item(hostinfo, "SyncedDataclasses", sync_class);

			plist_dict_insert_item(hostinfo, "Version", plist_new_string(get_utf8_from_unic(g_pDllsWrapper->itunesVersion, strUtf8) ? strUtf8 : ""));

			BYTE *data = NULL;
			DWORD size = 0;
			int nRet = ERR_OK;
			if (nRet = GetGrappaValue(&data, &size) != ERR_OK)
			{
				plist_safe_free(sync_class);
				plist_safe_free(hostinfo);
				plist_safe_free(params);
				plist_safe_free(pa_list);

				return nRet;
			}

			plist_dict_insert_item(hostinfo, "Grappa", plist_new_data((const char*)data, size));
			char dupLibraryID[20];
			safe_strcpy(dupLibraryID, getLibraryID());
			plist_dict_insert_item(hostinfo, "LibraryID", plist_new_string(dupLibraryID));
		}
		plist_dict_insert_item(params, "HostInfo", hostinfo);

		plist_t dataclasses = plist_new_array();
		{
			//plist_t media = plist_new_dict();
			plist_dict_insert_item(dataclasses, "Media", plist_new_string("Book"));
			plist_array_append_item(dataclasses, plist_new_string("Keybag"));
			plist_array_append_item(dataclasses, plist_new_string("Photo"));
			plist_array_append_item(dataclasses, plist_new_string("Data"));
		}
		plist_dict_insert_item(params, "Dataclasses", dataclasses);

		plist_t dca = plist_new_dict();
		plist_dict_insert_item(dca, "Media", plist_new_string("0"));
		plist_dict_insert_item(params, "DataclassAnchors", dca);
	}

	plist_dict_insert_item(pa_list, "Params", params);
	plist_dict_insert_item(pa_list, "Command", plist_new_string("RequestingSync"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	if (out_list != NULL)
		*out_list = pa_list;

	return ERR_OK;
}

plist_t CMobileDeviceWrapper::GetPhotoLibrary(const vector<PhotoEntity>& arrPhotos, const vector<AlbumEntity>& arrAlbums, char *photoLibID)
{
	char path[MAX_FNAME];
	plist_t pa_list = plist_new_dict();

	plist_dict_insert_item(pa_list, "libraryUUID", plist_new_string(photoLibID));
	plist_dict_insert_item(pa_list, "libraryKind", plist_new_string("Folder"));

	plist_t updates = plist_new_array();
	{
		// Adding photos
		for (uint32_t i = 0; i < arrPhotos.size(); i++)
		{
			plist_t item = plist_new_dict();
			plist_dict_insert_item(item, "itemType", plist_new_string("Asset"));
			plist_dict_insert_item(item, "caption", plist_new_string(""));

			memset(path, 0, MAX_FNAME);
			_snprintf(path, sizeof(path), "%s/%s", arrPhotos[i].getDirectory(), arrPhotos[i].getFileName());

			plist_dict_insert_item(item, "modificationDate", plist_new_uint(arrPhotos[i].getModifDate())/*plist_new_uint(getRemoteModificationTime(path))*/);
			plist_dict_insert_item(item, "isVideo", plist_new_bool(0));
			plist_dict_insert_item(item, "latitude", plist_new_real(getInfVal()));	// ?????
			plist_dict_insert_item(item, "longitude", plist_new_real(getInfVal()));	// ?????
			plist_dict_insert_item(item, "uuid", plist_new_string(arrPhotos[i].getUUID().get()));

			plist_array_append_item(updates, item);
		}
		///////////////////////////////////////////////////////////////////////////////
		
		// Adding albums
		uint32_t subclass = 0;
		for (uint32_t i = 0; i < arrAlbums.size(); i++)
		{
			if (i == 0)
				subclass = 5;
			else
				subclass = 1;

			if (arrAlbums[i].getTitle() == NULL)
				continue;

			plist_t albumItem = GetAlbumPlist(arrAlbums[i], subclass);
			plist_array_append_item(updates, albumItem);
		}
		//////////////////////////////////////////////////////////////////
	}
	plist_dict_insert_item(pa_list, "updates", updates);

	return pa_list;
}

plist_t CMobileDeviceWrapper::GetAlbumPlist(const AlbumEntity& albumInfo, uint32_t subclass)
{
	plist_t rootNode = plist_new_dict();

	if (subclass == 5)
		plist_dict_insert_item(rootNode, "albumName", plist_new_string("My Pictures"));
	else
		plist_dict_insert_item(rootNode, "albumName", plist_new_string(albumInfo.getTitle()));

	plist_dict_insert_item(rootNode, "itemType", plist_new_string("Album"));

	if (albumInfo.getPhotosCount() > 0)
	{
		plist_t assetUUIDs = plist_new_array();
		{
			for (unsigned int i = 0; i < albumInfo.getPhotosCount(); i++)
			{
				plist_array_append_item(assetUUIDs, plist_new_string(albumInfo.GetPhoto(i).get()));
			}
		}
		plist_dict_insert_item(rootNode, "assetUUIDs", assetUUIDs);
	}

	plist_dict_insert_item(rootNode, "subclass", plist_new_uint(subclass));

	plist_dict_insert_item(rootNode, "uuid", plist_new_string(albumInfo.getUuid().get()));

	return rootNode;
}

int GetEncoderClsid(const WCHAR* format, CLSID* pClsid)
{
   UINT  num = 0;          // number of image encoders
   UINT  size = 0;         // size of the image encoder array in bytes

   ImageCodecInfo* pImageCodecInfo = NULL;

   GetImageEncodersSize(&num, &size);
   if(size == 0)
      return -1;  // Failure

   pImageCodecInfo = (ImageCodecInfo*)(malloc(size));
   if(pImageCodecInfo == NULL)
      return -1;  // Failure

   GetImageEncoders(num, size, pImageCodecInfo);

   for(UINT j = 0; j < num; ++j)
   {
      if( wcscmp(pImageCodecInfo[j].MimeType, format) == 0 )
      {
         *pClsid = pImageCodecInfo[j].Clsid;
         free(pImageCodecInfo);
         return j;  // Success
      }    
   }

   free(pImageCodecInfo);
   return -1;  // Failure
}

int CMobileDeviceWrapper::AddPhoto(const CUuid& albumID, const vector<char*>& arrPhotos, const vector<PhotoEntity*>& arrPhotoEntity, bool bDefault)
{
	m_rjwTest = 0;
	WCHAR wstr[MAX_STR];
	int nRet = ERR_OK;
	int nSizeArray = bDefault ? arrPhotos.size() : arrPhotoEntity.size();
	plist_t tmpData = NULL;

	if (!nSizeArray)
		return ERR_INVALID_PARAM;

	plist_t pa_list = NULL, rsd_list = NULL, pl_list = NULL, thumb_list = NULL;
	plist_t fsmd_list = NULL, fe_list = NULL, sf_list = NULL, rcv_data = NULL, fe_media = NULL;
	uint32_t pa_size = 0, rsd_size = 0, pl_size = 0, fsmd_size = 0, fe_size = 0;

	vector<PhotoEntity> photoEntities;
	AFCFileRef fileRef = NULL;
	FILE *fp = NULL;

	string muiltthumbfile;
	WCHAR *szPath = NULL;

	int dose = 10000;
	uint32_t len = 0, i = 0, j = 0;
	char *pBuf = NULL, *cstr = NULL, *pDataClass = NULL, *pAssetID = NULL, *pLibID = NULL;
	bool bTmpFlag = false, bAssetID = false;

	/* Adding photo from the list */
	if (!albumID.isValid())
		return ERR_INVALID_PARAM;

	OutPutStringToFile("photo add 1");
	for (i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		if (photos->m_arrAlbums[i].getUuid() == albumID)
		{
			for (j = 0; j < nSizeArray ; j++)
			{
				if(bDefault && INVALID_FILE_ATTRIBUTES == GetFileAttributesW(get_Unic_from_utf8(arrPhotos[j], wstr) ? wstr : NULL))
				{
					continue;
				}

				PhotoEntity photoItem;
				photoItem.setUUID(new_photo_uuid());
				if ( bDefault )
				{
					photoItem.setModifDate(getModifTime(get_Unic_from_utf8(arrPhotos[j], wstr) ? wstr : NULL) + PLIST_TIME_OFFSET - MODIFICATION_TIME_OFFSET);
					photoItem.setFileName(arrPhotos[j]);
				}
				else
				{
					photoItem.setModifDate(arrPhotoEntity[j]->getModifDate() + PLIST_TIME_OFFSET - MODIFICATION_TIME_OFFSET);
					photoItem.setFilePosAndSize(arrPhotoEntity[j]->m_fp, arrPhotoEntity[j]->m_offset, arrPhotoEntity[j]->m_fsize);
					//photoItem.setTitle(arrPhotoEntity[j]->m_title);
				}
				photoEntities.push_back(photoItem);

				photos->m_arrPhotos.push_back(photoItem);
				photos->m_arrAlbums[i].AddPhoto(photoItem.getUUID());
			}

			break;
		}
	}

	OutPutStringToFile("photo add 2");

	if (photoEntities.empty())
		return ERR_INVALID_PARAM;

	/************************************************************************/
	/*							Begin to Import								*/
	/************************************************************************/
	if (!StartServiceAtc())
		return ERR_START_SERVICE;

	OutPutStringToFile("photo add 3");
	pLibID = getPhotoLibUUID();



	/************************************************************************/
	/*								Detecting Data							*/
	/************************************************************************/
	if (MakePlist_PowerAsset(&pa_list) != ERR_OK)
		return ERR_INVALID_PACKET;

	OutPutStringToFile("photo add 4");
	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
	{
		NO_NULL_GOTO(SendPlistMsgAtc(pa_list), LOC_COMMON_END);
		::Sleep(1);
	}

	::Sleep(15);

	OutPutStringToFile("photo add 5");
	if (MakePlist_RequestSyncData(&rsd_list) != ERR_OK)
		return ERR_INVALID_PACKET;
	NO_NULL_GOTO(SendPlistMsgAtc(rsd_list), LOC_COMMON_END);

	OutPutStringToFile("photo add 6");
	// Waiting for the ready for sync response
	NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);		// 18

	OutPutStringToFile("photo add 7");
	while (rcv_data != NULL)
	{
		if (IsReadyForSync(rcv_data))
		{
			bTmpFlag = true;
			break;
		}

		plist_safe_free(rcv_data);
		rcv_data = NULL;
		NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);
	}

	OutPutStringToFile("photo add 8");
	if (!bTmpFlag)
		return ERR_INVALID_PACKET;



	/************************************************************************/
	/*							Updating data...							*/
	/************************************************************************/

	/* Update Photo Library */
	pl_list = GetPhotoLibrary(photos->m_arrPhotos, photos->m_arrAlbums, pLibID);

	OutPutStringToFile("photo add 9");
	if (pl_list == NULL)
		return ERR_INVALID_PARAM;

	pBuf = NULL;
	plist_to_bin(pl_list, &pBuf, &len);



#if 0
	{
		char *ttt = NULL;
		uint32_t l = 0;
		plist_to_xml(pl_list, &ttt, &l);
		l = 0;
	}
#endif



	OutPutStringToFile("photo add 10");
	// WRITE PhotoLibrary.Plist
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBuf, len, "/Photos/Sync/PhotoLibrary.plist"), false);
	/******************************************************************************************/
	SAFE_FREE(pBuf);

	/* Send Power Assertion */
	NO_NULL_GOTO(SendPlistMsgAtc(pa_list), LOC_COMMON_END);		// 21
		
	::Sleep(1);

	OutPutStringToFile("photo add 11");
	/* Send FinishedSyncing meta data */
	if (MakePlist_FinishSyncMetaData(&fsmd_list) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(fsmd_list), LOC_COMMON_END);	// 22 : Finished Syncing Meta Data

	// Receive while Photo Asset Manifest response
	NO_NULL_GOTO (RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);

	OutPutStringToFile("photo add 12");
	if (rcv_data == NULL)
		return ERR_INVALID_PACKET;

	while (1)
	{
		if (FromPlist_GetAssetID_Photo(rcv_data) == 1)
		{
#if 0
			char *ttt = NULL;
			uint32_t l = 0;
			plist_to_xml(rcv_data, &ttt, &l);
#endif
			break;
		}


		pAssetID = NULL;
		pDataClass = NULL;

		OutPutStringToFile("photo add 13");
		if (FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID) == 0)
		{
			MakePlist_FileErrorData(&tmpData, pDataClass, pAssetID);
			NO_NULL_GOTO(SendPlistMsgAtc(tmpData), LOC_COMMON_END);

			plist_safe_free(tmpData);
		}
// 		else if (FromPlist_GetAssetID_Media(rcv_data, &pAssetID_Media) == 0)
// 		{
// 			MakePlist_FileErrorMedia(&tmpData, pAssetID_Media);
// 			NO_NULL_GOTO(SendPlistMsgAtc(tmpData), LOC_COMMON_END);
// 
// 			plist_safe_free(tmpData);
// 		}

		plist_safe_free(rcv_data);
		NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);
	}

	plist_safe_free (rcv_data );
	OutPutStringToFile("photo add 14");

	/************************************************************************/
	/*							Importing pictures...						*/
	/************************************************************************/

	/* Copy image file to /Airlock/Photo/<uuid> */
	for (i = 0; i < (int)photoEntities.size(); i++)
	{
		char dev_path[MAX_FNAME] = "/Airlock/Photo/";
		strcat(dev_path, photoEntities[i].getUUID().get());

#if 0
		fileRef = NULL;
		g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, dev_path, 3, &fileRef);
		if (fileRef == NULL)
			printf("\nDevice local file open failed!\n\n\n");
		else
			printf("\nDevice local file open succeeded!\n\n\n");

		pBuf = new char[dose + 1];

		fp = utf8_fopen(photoEntities[i].getFileName(), "rb");
		if (fp == NULL)
			continue;

		while (!feof(fp))
		{
			memset(pBuf, 0, dose);
			len = fread(pBuf, sizeof(char), dose, fp);
			pBuf[len] = '\0';
			g_pDllsWrapper->AFCFileRefWrite(m_AfcConnection, fileRef, pBuf, len);
		}

		g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, fileRef);
		SAFE_FCLOSE(fp);

		delete pBuf;
		pBuf = NULL;



#else
		char szTmpPath[MAX_STR];
		if ( !bDefault )
		{
			sprintf(szTmpPath, "%s\\tempImage", m_ExtractFolderPath);
			char *pBuf = (char*)malloc(photoEntities[i].m_fsize);
			//myfread(pBuf, 0x000000000008907c, photoEntities[i].m_fp, (uint64)0x0000000000089327	);
			myfread(pBuf, photoEntities[i].m_fsize, photoEntities[i].m_fp, photoEntities[i].m_offset);
			SetFP(szTmpPath, pBuf, photoEntities[i].m_fsize);
		}

		if ( bDefault )
			WriteToDevice(NULL, photoEntities[i].getFileName(), dev_path);
		else
			WriteToDevice(NULL, szTmpPath, dev_path);

		char szStatus[MAX_STR];
		sprintf_s(szStatus, sizeof(szStatus),"Restoring Photo... [%d/%d]", i + 1, (int)photoEntities.size());//photoEntities[i].getFileName());
		PrintStatusString(szStatus);
// 		else
// 			WriteFileToDevice(photoEntities[i].m_fp, photoEntities[i].m_offset, photoEntities[i].m_fsize, dev_path);
#endif

		//szPath = GetWC(photoEntities[i].getFileName());
		if (MakePhotoMultiThumbfile( get_Unic_from_utf8( bDefault ? photoEntities[i].getFileName() : szTmpPath , wstr) ? wstr : NULL
			, photoEntities[i].getUUID()
			, &muiltthumbfile) != 0 ||
			muiltthumbfile.length() == 0)
		{
			// Error
			free(szPath);
			printf("Can not create thumbnail");
			continue;
			//return ERR_INVALID_PARAM;
		}

		free(szPath);

// 		cstr = new char[muiltthumbfile.length()];
// 		memcpy(cstr, muiltthumbfile.c_str(), muiltthumbfile.length());

#if 1
		g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, dev_path, 2, &fileRef);
		g_pDllsWrapper->AFCFileRefSeek(m_AfcConnection, fileRef, 0, 2, 0);
		g_pDllsWrapper->AFCFileRefWrite(m_AfcConnection, fileRef, (void*)muiltthumbfile.c_str(), muiltthumbfile.length());
		g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, fileRef);
#else
		WriteContentToDeviceFile(NULL, cstr, muiltthumbfile.length(), dev_path);
#endif
		//delete[] cstr;
		muiltthumbfile.empty();

		if (Thumbnail(photoEntities[i].getUUID(), &thumb_list) != ERR_OK)
			return ERR_INVALID_PACKET;

		NO_NULL_GOTO(SendPlistMsgAtc(thumb_list), LOC_COMMON_END);
	}
	OutPutStringToFile("photo add 15");

#if 1
	NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);

	while (rcv_data != NULL)
	{
		if (FromPlist_IsSyncFinished(rcv_data))
			break;

		if (FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID) == 0)
		{
			MakePlist_FileErrorData(&tmpData, pDataClass, pAssetID);
			NO_NULL_GOTO(SendPlistMsgAtc(tmpData), LOC_COMMON_END);

			plist_safe_free(tmpData);
		}

		plist_safe_free(rcv_data);
		rcv_data = NULL;
		NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);
	}

#endif
	OutPutStringToFile("photo add 16");

/*
	if (RecvPlistMsgAtc(&rcv_data) != ERR_OK)
		return ERR_INVALID_PACKET;
	plist_safe_free(rcv_data);
*/
LOC_COMMON_END:
	m_rjwTest = -1;
	OutPutStringToFile("photo add 17");
	// Deleting plist objects
	{
			plist_safe_free(pa_list);
			plist_safe_free(rsd_list);
			plist_safe_free(pl_list);
			plist_safe_free(thumb_list);
			plist_safe_free(fsmd_list);
			plist_safe_free(fe_list);
			plist_safe_free(sf_list);
			plist_safe_free(fe_media);

			SAFE_FREE(pDataClass);
			SAFE_FREE(pAssetID);
			SAFE_FREE(pLibID);
			SAFE_FREE(pBuf);
	}
	//////////////////////////////////////////////////
	return nRet;
}

int CMobileDeviceWrapper::RestorePhoto(PhotoData* pPhotoData)
{
	int nRet = ERR_OK;
	WCHAR wstr[MAX_STR];
	plist_t pa_list = NULL, rsd_list = NULL, pl_list = NULL, thumb_list = NULL;
	plist_t fsmd_list = NULL, fe_list = NULL, sf_list = NULL, rcv_data = NULL, fe_media = NULL;
	uint32_t pa_size = 0, rsd_size = 0, pl_size = 0, fsmd_size = 0, fe_size = 0;

	AFCFileRef fileRef = NULL;
	FILE *fp = NULL;
	plist_t tmpData = NULL;

	m_rjwTest = 0;

	string muiltthumbfile;
	WCHAR *szPath = NULL;

	int dose = 10000;
	uint32_t len = 0, i = 0, j = 0;
	char *pBuf = NULL, *cstr = NULL, *pDataClass = NULL, *pAssetID = NULL, *pLibID = NULL;
	bool bTmpFlag = false, bAssetID = false;

	vector<PhotoEntity> photoEntities;

	photos->m_arrPhotos = pPhotoData->m_arrPhotos;
	photos->m_arrAlbums = pPhotoData->m_arrAlbums;

	photoEntities = photos->m_arrPhotos;


	if (photoEntities.empty())
		return ERR_OK;//ERR_INVALID_PARAM;

	/************************************************************************/
	/*							Begin to Import								*/
	/************************************************************************/
	if (!StartServiceAtc())
		return ERR_START_SERVICE;

	pLibID = getPhotoLibUUID();

	/************************************************************************/
	/*								Detecting Data							*/
	/************************************************************************/

	if (MakePlist_PowerAsset(&pa_list) != ERR_OK)
		return ERR_INVALID_PACKET;

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
	{
		NO_NULL_GOTO(SendPlistMsgAtc(pa_list), LOC_COMMON_END);
		::Sleep(1);
	}

	::Sleep(15);

	if (MakePlist_RequestSyncData(&rsd_list) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(rsd_list), LOC_COMMON_END);	// 17

	// Waiting for the ready for sync response
	NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END)		// 18

	while (rcv_data != NULL)
	{
		if (IsReadyForSync(rcv_data))
		{
			bTmpFlag = true;
			break;
		}

		plist_safe_free(rcv_data);
		rcv_data = NULL;
		NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);
	}
	plist_safe_free(rcv_data);

	if (!bTmpFlag)
		return ERR_END + 3;//ERR_INVALID_PACKET;



	/************************************************************************/
	/*							Updating data...							*/
	/************************************************************************/

	/* Update Photo Library */
	pl_list = GetPhotoLibrary(photos->m_arrPhotos, photos->m_arrAlbums, pLibID);

	if (pl_list == NULL)
		return ERR_END + 4;//ERR_INVALID_PARAM;

	pBuf = NULL;
	plist_to_bin(pl_list, &pBuf, &len);



#if 0
	{
		char *ttt = NULL;
		uint32_t l = 0;
		plist_to_xml(pl_list, &ttt, &l);
		l = 0;
	}
#endif



	// WRITE PhotoLibrary.Plist
	COND_FAIL_GOTO(!WriteContentToDeviceFile(NULL, pBuf, len, "/Photos/Sync/PhotoLibrary.plist"), ERR_END + 5, LOC_COMMON_END);
	/******************************************************************************************/
	SAFE_FREE(pBuf);

	/* Send Power Assertion */
	NO_NULL_GOTO(SendPlistMsgAtc(pa_list), LOC_COMMON_END);		// 21
	
	::Sleep(1);

	/* Send FinishedSyncing meta data */
	if (MakePlist_FinishSyncMetaData(&fsmd_list) != ERR_OK)
		return ERR_END + 6;//ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(fsmd_list), LOC_COMMON_END);		// 22 : Finished Syncing Meta Data
	//	return ERR_INVALID_PACKET;


	// Receive while Photo Asset Manifest response
	NO_NULL_GOTO (RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);

	if (rcv_data == NULL)
		return ERR_END + 8;//ERR_INVALID_PACKET;

	while (1)
	{
		if (FromPlist_GetAssetID_Photo(rcv_data) == 1)
		{
#if 0
			char *ttt = NULL;
			uint32_t l = 0;
			plist_to_xml(rcv_data, &ttt, &l);
#endif
			break;
		}

		pAssetID = NULL;
		pDataClass = NULL;

		if (FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID) == 0)
		{
			MakePlist_FileErrorData(&tmpData, pDataClass, pAssetID);
			NO_NULL_GOTO(SendPlistMsgAtc(tmpData), LOC_COMMON_END);

			plist_safe_free(tmpData);
		}
// 		else if (FromPlist_GetAssetID_Media(rcv_data, &pAssetID_Media) == 0)
// 		{
// 			MakePlist_FileErrorMedia(&tmpData, pAssetID_Media);
// 			NO_NULL_GOTO(SendPlistMsgAtc(tmpData), LOC_COMMON_END);
// 
// 			plist_safe_free(tmpData);
// 		}

		plist_safe_free(rcv_data);
		NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);
	}

	plist_safe_free (rcv_data );

	/************************************************************************/
	/*							Importing pictures...						*/
	/************************************************************************/

	/* Copy image file to /Airlock/Photo/<uuid> */
	for (i = 0; i < (int)photoEntities.size(); i++)
	{
		char dev_path[MAX_FNAME] = "/Airlock/Photo/";
		strcat(dev_path, photoEntities[i].getUUID().get());

		char szTmpPath[MAX_STR];
		
		sprintf(szTmpPath, "%s\\tempImage", m_ExtractFolderPath);
		char *pBuf = (char*)malloc(photoEntities[i].m_fsize);
		//myfread(pBuf, 0x000000000008907c, photoEntities[i].m_fp, (uint64)0x0000000000089327	);
		if (!hasEnoughSize(photoEntities[i].m_fsize))
		{
			nRet = ERR_LOW_DISKSPACE;
			SAFE_FREE(pBuf);
			goto LOC_COMMON_END;
		}

		myfread(pBuf, photoEntities[i].m_fsize, photoEntities[i].m_fp, photoEntities[i].m_offset);
		SetFP(szTmpPath, pBuf, photoEntities[i].m_fsize);
		SAFE_FREE(pBuf);

		WriteToDevice(NULL, szTmpPath, dev_path);

		char szStatus[MAX_FNAME];
		sprintf_s(szStatus, sizeof(szStatus),"Restoring Photo... [%d/%d]", i + 1, (int)photoEntities.size());//photoEntities[i].getFileName());
		//sprintf_s(szStatus, sizeof(szStatus),"Restoring Photo... [%s]", photoEntities[i].getFileName());
		PrintStatusString(szStatus);

		//szPath = GetWC(photoEntities[i].getFileName());
		if (MakePhotoMultiThumbfile( get_Unic_from_utf8(szTmpPath, wstr) ? wstr : NULL
			, photoEntities[i].getUUID()
			, &muiltthumbfile) != 0 ||
			muiltthumbfile.length() == 0 )
		{
			// Error
			SAFE_FREE(szPath);
			//printf("Can not create thumbnail");
			nRet = ERR_INVALID_PARAM;
			goto LOC_COMMON_END;
		}

		SAFE_FREE(szPath);

		g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, dev_path, 2, &fileRef);
		g_pDllsWrapper->AFCFileRefSeek(m_AfcConnection, fileRef, 0, 2, 0);
		g_pDllsWrapper->AFCFileRefWrite(m_AfcConnection, fileRef, (void*)muiltthumbfile.c_str(), muiltthumbfile.length());
		g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, fileRef);

		muiltthumbfile.empty();
		plist_safe_free(thumb_list);
		if (Thumbnail(photoEntities[i].getUUID(), &thumb_list) != ERR_OK)
			return ERR_INVALID_PACKET;

		NO_NULL_GOTO(SendPlistMsgAtc(thumb_list), LOC_COMMON_END);
	}

	plist_safe_free(rcv_data);
	NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);

	while (rcv_data != NULL)
	{
		if (FromPlist_IsSyncFinished(rcv_data))
			break;

		if (FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID) == 0)
		{
			MakePlist_FileErrorData(&tmpData, pDataClass, pAssetID);
			NO_NULL_GOTO(SendPlistMsgAtc(tmpData), LOC_COMMON_END);

			plist_safe_free(tmpData);
		}

		plist_safe_free(rcv_data);
		rcv_data = NULL;
		NO_NULL_GOTO(RecvPlistMsgAtc(&rcv_data), LOC_COMMON_END);
	}

	// Deleting plist objects
	{
LOC_COMMON_END:
			plist_safe_free(pa_list);
			plist_safe_free(rsd_list);
			plist_safe_free(pl_list);
			plist_safe_free(thumb_list);
			plist_safe_free(fsmd_list);
			plist_safe_free(fe_list);
			plist_safe_free(sf_list);
			plist_safe_free(fe_media);
			SAFE_FREE(pBuf);
			SAFE_FREE(pDataClass);
			SAFE_FREE(pAssetID);
			SAFE_FREE(pLibID);
			m_rjwTest = -1;

	}
	//////////////////////////////////////////////////
	return nRet;
}


int CMobileDeviceWrapper::DeletePhotos(const vector<CUuid>& uuid_data)
{
	/* Deleting photo from the list */
	if (uuid_data.size() == 0)
		return ERR_INVALID_PARAM;

	for (int k = 0; k < (int)uuid_data.size(); k++)
	{
		for (int i = 0; i < (int)photos->m_arrAlbums.size(); i++)
		{
			for (int j = 0; j < (int)photos->m_arrAlbums[i].getPhotosCount(); j++)
			{
				if (photos->m_arrAlbums[i].GetPhoto(j) == uuid_data[k])
				{
					photos->m_arrAlbums[i].DeletePhoto(j);
					break;
				}
			}
		}
	}

	for (int k = 0; k < (int)uuid_data.size(); k++)
	{
		for (uint32_t i = 0; i < photos->m_arrPhotos.size(); i++)
		{
			if (photos->m_arrPhotos[i].getUUID().get() != NULL && 
				photos->m_arrPhotos[i].getUUID() == uuid_data[k])
			{
				photos->m_arrPhotos.erase(photos->m_arrPhotos.begin() + i);
				break;
			}
		}
	}
	/***************************************************************************************/
	int nRet = ERR_OK;
	
	AGAIN_RUN_INVALID_SOCKET(nRet = UpdateDeviceDB())

	return nRet;
}

int CMobileDeviceWrapper::DeleteAllPhotosAlbums()
{
	if ( !photos->m_arrAlbums[0].getPhotosCount() )
		return ERR_OK;

	photos->m_arrAlbums[0].DeleteAllPhotos();
	while ( photos->m_arrAlbums.size() > 1 )
	{
		photos->m_arrAlbums.erase(photos->m_arrAlbums.begin() + 1);
	}
	photos->m_arrPhotos.clear();
	int nRet = ERR_OK;
	AGAIN_RUN_INVALID_SOCKET(nRet = UpdateDeviceDB())
	return nRet;
}

int CMobileDeviceWrapper::DeleteAllPhotos()
{
	vector<CUuid> arrUuids;
	for (uint32_t i = 0; i < photos->m_arrPhotos.size(); i++)
		arrUuids.push_back(photos->m_arrPhotos[i].getUUID());

	return DeletePhotos(arrUuids);
}

// KimHM. 20130717
int CMobileDeviceWrapper::DeleteAlbums(const vector<CUuid>& uuid_data, bool even_photos)
{
	if (uuid_data.size() == 0)
		return ERR_INVALID_PARAM;

	if (even_photos)
	{
		vector<CUuid> arrIDs;
		for (uint32_t i = 0; i < uuid_data.size(); i++)
		{
			for (uint32_t j = 0; j < photos->m_arrAlbums.size(); j++)
			{
				if (photos->m_arrAlbums[j].getUuid() != uuid_data[i])
					continue;

				for (uint32_t k = 0; k < photos->m_arrAlbums[j].getPhotosCount(); k++)
				{
#if 1
					vector<CUuid>::iterator iter = find(arrIDs.begin(), arrIDs.end(), photos->m_arrAlbums[j].GetPhoto(k));
					if (iter == arrIDs.end())
						arrIDs.push_back(photos->m_arrAlbums[j].GetPhoto(k));
#else
					bool bExist = false;
					for (uint32_t ii = 0; ii < arrIDs.size(); ii++)
					{
						if (arrIDs[ii] == photos->m_arrAlbums[j].GetPhoto(k))
						{
							bExist = true;
							break;
						}
					}

					if (!bExist)
						arrIDs.push_back(photos->m_arrAlbums[j].GetPhoto(k));
#endif
				}
			}
		}

		for (int i = 0; i < photos->m_arrPhotos.size(); i++)
		{
			bool bExist = false;
			for (uint32_t j = 0; j < arrIDs.size(); j++)
			{
				if (photos->m_arrPhotos[i].getUUID() == arrIDs[j])
				{
					bExist = true;
					break;
				}
			}

			if (bExist)
			{
				photos->m_arrPhotos.erase(photos->m_arrPhotos.begin() + i);
				i--;
			}
		}

		for (uint32_t i = 0; i < photos->m_arrAlbums.size(); i++)
		{
			AlbumEntity& albumEntity = photos->m_arrAlbums[i];
			if (albumEntity.getUuid() == DEFAULT_ALBUM_ID)
			{
				for (uint32_t j = 0; j < arrIDs.size(); j++)
				{
					for (uint32_t k = 0; k < albumEntity.getPhotosCount(); k++)
					{
						if (arrIDs[j] == albumEntity.GetPhoto(k))
						{
							albumEntity.DeletePhoto(k);
							break;
						}
					}
				}
			}
		}
	}

	for (int i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		bool bExist = false;
		for (uint32_t j = 0; j < uuid_data.size(); j++)
		{
			if (photos->m_arrAlbums[i].getUuid() == uuid_data[j])
			{
				bExist = true;
				break;
			}
		}

		if (bExist)
		{
			photos->m_arrAlbums.erase(photos->m_arrAlbums.begin() + i);
			i--;
		}
	}

	int nRet = ERR_OK;
	AGAIN_RUN_INVALID_SOCKET(nRet = UpdateDeviceDB())
	return nRet;
}

int CMobileDeviceWrapper::DeleteAllAlbums()
{
	vector<CUuid> arrAlbums;
	for (uint32_t i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		if (photos->m_arrAlbums[i].getUuid() == DEFAULT_ALBUM_ID)
		{
			photos->m_arrAlbums[i].DeleteAllPhotos();
			continue;
		}

		arrAlbums.push_back(photos->m_arrAlbums[i].getUuid());
	}

	return DeleteAlbums(arrAlbums, false);
}

ERROR_DEVIO CMobileDeviceWrapper::ExportPhotoFile(BYTE *uuid, FILE *fp)
{
	ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};

	if (fp == NULL)
		retCode.mainError = ERR_INVALID_PARAM;
	else if (m_AfcConnection == NULL)
		retCode.mainError = ERR_FILE_MANAGE;
	else 
	{
		char srcpath[MAX_FNAME] = "\0";
		PhotoEntity photoInfo;

		for (unsigned int i = 0; i < photos->m_arrPhotos.size(); i++)
		{
			if (memcmp(photos->m_arrPhotos[i].getUUID().getbptr(), uuid, UUID_BYTE_SIZE) == 0)
			{
				sprintf_s(srcpath,
					MAX_FNAME,
					"%s/%s",
					photos->m_arrPhotos[i].getDirectory(),
					photos->m_arrPhotos[i].getFileName());

				break;
			}
		}

		if (srcpath[0] == '\0')
			retCode.mainError = ERR_INVALID_PARAM;
		else
		{
			return ReadToFileFromDevice(srcpath, fp);			
		}
	}

	return retCode;
}

int CMobileDeviceWrapper::ExportPhoto(BYTE* uuid, char *dstpath)
{
	int nErrCode = ERR_OK;

	if (dstpath == NULL)
		nErrCode = ERR_INVALID_PARAM;
	else if (m_AfcConnection == NULL)
		nErrCode = ERR_FILE_MANAGE;
	else 
	{
		FILE *fp = utf8_fopen(dstpath, "wb");
		if ( fp )
		{		
			nErrCode = ExportPhotoFile(uuid, fp).afcError;
			fclose(fp);
		}
	}

	return nErrCode;
}

bool CMobileDeviceWrapper::ExportAddressBook()
{
	ContactsContactEntity* cce=contacts->GetContactsNameEntity(0);
	return true;
}

char* CMobileDeviceWrapper::ExportSMS()
{
	
	int result;
	
	int i,retcode;
	char* str;
	//FILE* file;
	sqlite3* myDb=NULL;
	sqlite3_stmt* stmtcount=NULL;
	sqlite3_stmt* stmt=NULL;
	sqlite3_stmt* stmt_chat_join = NULL;
	sqlite3_stmt* stmt_chat = NULL;
	char dbName[MAX_PATH];
	char buffer[30000];
	
	_snprintf(dbName, sizeof(dbName), "%s\\sms.db", (m_ExtractRandomFolderPath));
	std::string strSMSXml;
	int no = 1;
	int countrow;
	char date[50];
	char *rowid,*text,*subject,*country, *phonenum, *chatid, sql[1024];
	int isFromMe;
	int type;
	int hour;
	char apm[3];
	unsigned int datetime32;
	INT64 datetime64;
	char datetimestr[30];
	retcode=g_pDllsWrapper->sqlite3_open(dbName, &myDb);
	if (retcode != SQLITE_OK)
	{
		g_pDllsWrapper->sqlite3_close(myDb);
		return false;
	}
	//char fileName[MAX_PATH];

	//_snprintf(fileName, sizeof(fileName), "%s\\sms.xml", (m_BackupFolderPath));
	//file = fopen(fileName,"wb");
	//if(file == NULL)
// 	{
// 		g_pDllsWrapper->sqlite3_close(myDb);
// 		return false;
// 	}
	strSMSXml+="<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>\x0d\x0a<?xml-stylesheet type=\"text/xsl\" href=\"sms.xsl\"?>\x0d\x0a";
	//fprintf(file,"<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>\x0d\x0a<?xml-stylesheet type=\"text/xsl\" href=\"sms.xsl\"?>\x0d\x0a");
	retcode = g_pDllsWrapper->sqlite3_prepare(myDb,"SELECT count(*) FROM message",-1,&stmtcount,0);
	if (g_pDllsWrapper->sqlite3_step(stmtcount) == SQLITE_ROW)
	{
		countrow=g_pDllsWrapper->sqlite3_column_int(stmtcount, 0);
	}
	sprintf(buffer,"<smses count=\"%d\">\x0d\x0a",countrow);
	strSMSXml+=buffer;
	//fprintf(file, "<smses count=\"%d\">\x0d\x0a",countrow);
	g_pDllsWrapper->sqlite3_finalize(stmtcount);
	retcode = g_pDllsWrapper->sqlite3_prepare(myDb,"SELECT ROWID,date,text,subject,country,is_from_me FROM message",-1,&stmt,0);
	INT64 hiInt;
	while(g_pDllsWrapper->sqlite3_step(stmt)==SQLITE_ROW)
	{
		rowid=eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt, 0));
		datetime32=g_pDllsWrapper->sqlite3_column_int(stmt, 1);
		//struct tm myTm;
		struct tm* myTm;
		int res;

		if (datetime32 != 0xFFFFFFFF && datetime32 != 0)
		{
			datetime64=(INT64)datetime32;
			myTm = localtime((time_t*) &datetime64);
			if (myTm)
			{
				hour=myTm->tm_hour;
				if( hour >= 12 )
				{
					strcpy( apm, "PM" );
					hour -= 12;
				}
				else
					strcpy( apm, "AM" );
				if( hour == 0 )  /* Adjust if midnight hour. */
					hour = 12;
				datetime64=(datetime64+978307200)*1000;
				hiInt=datetime64/1000000000;
				datetime64=datetime64-hiInt*1000000000;
				if (hiInt!=0)
					sprintf_s(datetimestr,"%d%09d",(DWORD)hiInt,(DWORD)datetime64);
				else
					sprintf_s(datetimestr,"%d",(DWORD)datetime64);
				sprintf(date,"%s %d, %d %d:%02d:%02d %s",strMonth[myTm->tm_mon],myTm->tm_mday,myTm->tm_year+1931,hour,myTm->tm_min,myTm->tm_sec,apm);
				//strftime(date, 20,"%Y/%m/%d", myTm);
			}
			else
				strcpy(date,"");
		}

		else
		{
			strcpy(date,"");
		}

		//m_pDeviceWrapper->getFormattedDate(k, false,"%Y/%m/%d", date, sizeof(date));
		text=eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt, 2));
		subject=eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt, 3));
		country=eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt, 4));
		isFromMe=g_pDllsWrapper->sqlite3_column_int(stmt, 5);
		isFromMe++;
		_snprintf(sql, sizeof(sql), "SELECT chat_id FROM chat_message_join WHERE message_id=%s", rowid);
		retcode = g_pDllsWrapper->sqlite3_prepare(myDb, sql, -1, &stmt_chat_join, 0);
		if (g_pDllsWrapper->sqlite3_step(stmt_chat_join) == SQLITE_ROW)
		{
			chatid = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_chat_join,0));
			if (*chatid != '\0')
			{
				sql[0] = '\0';
				_snprintf(sql, sizeof(sql), "SELECT chat_identifier, service_name FROM chat WHERE ROWID=%s", chatid);
				retcode =g_pDllsWrapper->sqlite3_prepare(myDb, sql, -1, &stmt_chat, 0);
				if (g_pDllsWrapper->sqlite3_step(stmt_chat) == SQLITE_ROW)
					phonenum = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_chat,0));
			}
		}

		sprintf(buffer, "  <sms protocol=\"0\" address=\"%s\" date=\"%s\" type=\"%d\" subject=\"null\" body=\"%s\" toa=\"null\" sc_toa=\"null\" service_center=\"null\" read=\"1\" status=\"-1\" locked=\"0\" date_sent=\"0\" readable_date=\"%s\" contact_name=\"(Unknown)\" />\x0d\x0a",eliminateNull(phonenum), datetimestr ,isFromMe,text,date);
		g_pDllsWrapper->sqlite3_finalize(stmt_chat_join);
		g_pDllsWrapper->sqlite3_finalize(stmt_chat);
		strSMSXml+=buffer;
		//fprintf(file,buffer);
		no++;
	}
	strSMSXml+="</smses>";
	//fprintf(file, "</smses>");
	//fclose(file);
	g_pDllsWrapper->sqlite3_finalize(stmt);
	g_pDllsWrapper->sqlite3_close(myDb);
	char* retStr;
	int lenSMS=strSMSXml.length();
	retStr=new char[lenSMS+1];
	strcpy(retStr,strSMSXml.c_str());
	return retStr;
	
	/*
	char defaultxlsFilePath[MAX_PATH];
	char newxlsFilePath[MAX_PATH];
	char* dest=strrchr(fileName,'\\');
	if (dest)
	{
		i=dest-fileName+1;
		strncpy(newxlsFilePath,fileName,i);
		newxlsFilePath[i]=0;
		strcat(newxlsFilePath,"sms.xsl");
		sprintf(defaultxlsFilePath,"%s\\sms.xsl",m_tmpPath);
		CopyFile(defaultxlsFilePath,newxlsFilePath,FALSE);
	}
	*/
	//DeleteTemp();

	//return true;
}
CUuid CMobileDeviceWrapper::AddAlbum(char* name)
{
	CUuid retval;
	if (name == NULL)
		return retval;

	for (uint32_t i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		if (photos->m_arrAlbums[i].getTitle() == NULL)
			continue;

		//if (safe_strcmp(photos->m_arrAlbums[i].getTitle(), name) == 0)
		//	return retval;
	}

	AlbumEntity album;
	album.setTitle(name);
	album.setUuid(new_album_uuid());
	photos->m_arrAlbums.push_back(album);

	int nRet = ERR_OK;

	AGAIN_RUN_INVALID_SOCKET(nRet = UpdateDeviceDB())
	if (nRet != ERR_OK)
		return retval;

	return album.getUuid();
}

int CMobileDeviceWrapper::RenameAlbum(const CUuid& uuid, char* new_name)
{
	if (new_name == NULL || !uuid.isValid())
		return ERR_INVALID_PARAM;

	for (uint32_t i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		if (photos->m_arrAlbums[i].getUuid() == uuid)
		{
			photos->m_arrAlbums[i].setTitle(new_name);

			int nRet = ERR_OK;
			AGAIN_RUN_INVALID_SOCKET(nRet = UpdateDeviceDB())
			return nRet;
		}
	}

	return ERR_INVALID_PARAM;
}

int CMobileDeviceWrapper::UpdateDeviceDB()
{
	int nRet = ERR_OK;
	uint32_t i = 0;

	m_rjwTest = 0;
	plist_t pa_list = NULL, rsd_list = NULL, pl_list = NULL, fe_media = NULL;
	plist_t fsmd_list = NULL, fe_list = NULL, sf_list = NULL, rcv_data = NULL;

	/*char *sz_palist = NULL, *sz_pllist = NULL, sz_fsmdlist = NULL, sz_felist = NULL;*/
	uint32_t pa_size = 0, rsd_size = 0, pl_size = 0, fsmd_size = 0, fe_size = 0;
	char *pDataClass = NULL, *pAssetID = NULL, *pLibID = NULL;
	bool bAssetID = false;
	char *strAssetID = NULL;
	char *buf = NULL;
	uint32_t len = 0;

	pLibID = getPhotoLibUUID();
	NO_NULL_GOTO (MakePlist_PowerAsset(&pa_list), LOC_COMMON_END)
	//return ERR_INVALID_PACKET;

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(pa_list), LOC_COMMON_END);			// SEND	14,15,16,17

	OutPutStringToFile("UpdateDeviceDB 1");

	NO_NULL_GOTO (MakePlist_RequestSyncData(&rsd_list), LOC_COMMON_END);
		//	return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(rsd_list), LOC_COMMON_END);	// SEND 18
	//	return ERR_INVALID_PACKET;

	NO_NULL_GOTO (RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data) , LOC_COMMON_END);		// 18

	OutPutStringToFile("UpdateDeviceDB 2");

	while (rcv_data != NULL)
	{
		OutPutStringToFile("UpdateDeviceDB 3");

		if (IsReadyForSync(rcv_data))
		{
			plist_safe_free(rcv_data);
			break;
		}
		else if (FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID) == 0)
		{
			MakePlist_FileErrorData(&fe_media, pDataClass, pAssetID);
			NO_NULL_GOTO(SendPlistMsgAtc(fe_media), LOC_COMMON_END);
			bAssetID = true;
		}

		//plist_safe_free(rcv_data);
		if ( rcv_data )
		{
			OutPutStringToFile("UpdateDeviceDB free before");
			plist_free(rcv_data);
			OutPutStringToFile("UpdateDeviceDB free after");
			rcv_data = NULL;
		}
		NO_NULL_GOTO(RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data), LOC_COMMON_END);

		OutPutStringToFile("UpdateDeviceDB 4");

	}

	pl_list = GetPhotoLibrary(photos->m_arrPhotos, photos->m_arrAlbums, pLibID);	// READ CurrentLibaryUUID
	if (pl_list == NULL)
	{
		nRet = ERR_INVALID_PARAM;
		goto LOC_COMMON_END;
	}


	plist_to_bin(pl_list, &buf, &len);
	if (len == 0 || buf == NULL)
		goto LOC_COMMON_END;

	buf[len] = NULL;

	NO_NULL_GOTO(!WriteContentToDeviceFile(NULL, buf, len, "/Photos/Sync/PhotoLibrary.plist"), LOC_COMMON_END);	// WRITE PhotoLibrary.Plist

	/* Send Power Assertion */
	NO_NULL_GOTO(SendPlistMsgAtc(pa_list), LOC_COMMON_END);	//SEND 22
	//	return ERR_INVALID_PACKET;

	/* Send finish synchronize meta data */
	NO_NULL_GOTO (MakePlist_FinishSyncMetaData(&fsmd_list), LOC_COMMON_END)
		//	return ERR_INVALID_PACKET;

		NO_NULL_GOTO(SendPlistMsgAtc(fsmd_list), LOC_COMMON_END);	//SEND 23
	//	return ERR_INVALID_PACKET;


	do {
		plist_safe_free(rcv_data);
		NO_NULL_GOTO(RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data), LOC_COMMON_END)		// 23 : Asset Manifest receive (data)		
	}while(FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &strAssetID) != 0);

	/* Send File Error data */
	NO_NULL_GOTO(MakePlist_FileErrorData(&fe_list, pDataClass, strAssetID), LOC_COMMON_END)
	SAFE_FREE(pDataClass);

	NO_NULL_GOTO(SendPlistMsgAtc(fe_list), LOC_COMMON_END);	// SEND 28

	BOOL bFirst = TRUE;

	if (FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID) <= 0 && !bAssetID)
	{
		while (rcv_data != NULL)
		{
			if (pDataClass != NULL && !bFirst)
			{
				MakePlist_FileErrorData(&fe_media, pDataClass, pAssetID);
				NO_NULL_GOTO(SendPlistMsgAtc(fe_media), LOC_COMMON_END);
				bAssetID = true;
				break;
			}

			bFirst = FALSE;

			if (FromPlist_IsSyncFinished(rcv_data))
				break;

			plist_safe_free(rcv_data);

			NO_NULL_GOTO(RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data), LOC_COMMON_END);

			SAFE_FREE(pAssetID);
			SAFE_FREE(pDataClass);
			FromPlist_GetAssetID_MediaData(rcv_data, &pDataClass, &pAssetID);
		}

		if (bAssetID)
		{
			if (FromPlist_IsSyncFinished(rcv_data))
			{
			}

			plist_safe_free(rcv_data);
			NO_NULL_GOTO(RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data), LOC_COMMON_END);
		}
	}
	else
	{
		while (rcv_data != NULL)
		{
			plist_safe_free(rcv_data);
			if (FromPlist_IsSyncFinished(rcv_data))
			{
				break;
			}

			NO_NULL_GOTO(RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data), LOC_COMMON_END);
		}
		plist_safe_free(rcv_data);
	}

#if 0
		if (RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data) != ERR_OK)		// 18
			return ERR_INVALID_PACKET;

		while (rcv_data != NULL)
		{
			if (FromPlist_IsSyncFinished(rcv_data))
			{
				plist_safe_free(rcv_data);
				break;
			}

			plist_safe_free(rcv_data);
			RecvPlistMsgAtcWithCheckSyncFinishPlist(&rcv_data);
		}
#endif
LOC_COMMON_END:
		m_rjwTest = -11;
		OutPutStringToFile("UpdateDeviceDB End - 1");
		plist_safe_free(pa_list);
		OutPutStringToFile("UpdateDeviceDB End - 2");
		plist_safe_free(rsd_list);
		OutPutStringToFile("UpdateDeviceDB End - 3");
		plist_safe_free(pl_list);
		OutPutStringToFile("UpdateDeviceDB End - 4");
		plist_safe_free(fe_media);
		OutPutStringToFile("UpdateDeviceDB End - 5");
		plist_safe_free(fsmd_list);
		OutPutStringToFile("UpdateDeviceDB End - 6");
		plist_safe_free(fe_list);
		OutPutStringToFile("UpdateDeviceDB End - 7");
		plist_safe_free(sf_list);
		OutPutStringToFile("UpdateDeviceDB End - 8");
		plist_safe_free(rcv_data);

		OutPutStringToFile("UpdateDeviceDB End - 9");
		SAFE_FREE(strAssetID);
		OutPutStringToFile("UpdateDeviceDB End - 10");
		SAFE_FREE(pDataClass);
		OutPutStringToFile("UpdateDeviceDB End - 11");
		SAFE_FREE(pAssetID);
		OutPutStringToFile("UpdateDeviceDB End - 12");
		SAFE_FREE(pLibID);

		//SAFE_DELETE(buf);
		OutPutStringToFile("UpdateDeviceDB End");

		return nRet;
}

int CMobileDeviceWrapper::DeletePartMedia(int mediaType)
{
	int nRet = ERR_OK;
	std::vector<Itdb_Track *> allTracks;
	if ( m_pItdbManagerByML->m_pItdb->tracks )
	{
		GList *hTrack = m_pItdbManagerByML->m_pItdb->tracks;
		
		for (GList *gl=hTrack; gl; gl=gl->next)  /* Write each track */
		{
			Itdb_Track *track = (Itdb_Track*)gl->data;
			if ( (mediaType & RESTORE_MUSIC) && track->mediatype == 1 )
				allTracks.push_back(track);
			else if ( (mediaType & RESTORE_VIDEO) && track->mediatype == 2 )
				allTracks.push_back(track);
		}
	}

	//hTrack = m_pItdbManagerByML->m_pItdb->playlists;

	std::vector<Itdb_Playlist *> delPlaylists;
	if ( mediaType & RESTORE_PLAYLIST )
	{
		int i;
		for (i = 0; i < (int)playlists->m_entities.size(); i ++)
		{
			delPlaylists.push_back((Itdb_Playlist *)(playlists->m_entities[i]->GetPlaylistPtr()));
		}
	}

	AGAIN_RUN_INVALID_SOCKET(DeleteTracksAndPlaylists(allTracks, delPlaylists))

	return nRet;
}

int CMobileDeviceWrapper::DeleteTracks(std::vector<Itdb_Track *> tracks)
{
	int nRet = ERR_OK;
	plist_t assertPlist = NULL;
	plist_t reqSyncPlist = NULL;
	plist_t recvPlist = NULL;
	plist_t syncFinishPlist = NULL;
	int i = 0;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;
	guint64 itdb_id;
	std::vector<TrackIDsInfo *> trackIDsInfoList;

	m_rjwTest = 0;
	if (tracks.size() == 0)
		return ERR_INVALID_PARAM;

	itdb_id = m_pItdbManagerByML->GetItdbID();

	MakePlist_PowerAsset(&assertPlist);

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			

	MakePlist_MusicRequestSyncData(&reqSyncPlist);

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);	

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		plist_safe_free(recvPlist);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END);

		if (IsReadyForSync(recvPlist))
		{
			break;
		}
	}
	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Track deletion error: IsReadyForSync() failed.\n");
		nRet = ERR_INVALID_PACKET;
		goto LOC_COMMON_END;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;
	Itdb_Track *track = tracks[0];

	//write sync .plist
	m_pItdbManagerByML->DeleteTrack(tracks, &trackIDsInfoList);
	//m_pRItdbManager->DeleteTrack(tracks, NULL);
	//(Itdb_Track*)m_pRItdbManager->m_pItdb->tracks->data
	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);

	plist_t syncplist;

	MakePlist_DeleteMediaSync(m_pItdbManagerByML->GetMainPlaylistID(), itdb_id, trackIDsInfoList, nIDMediaSync, &syncplist);
	

	for (i = 0; i < (int)trackIDsInfoList.size(); i ++)
		SAFE_DELETE(trackIDsInfoList[i]);

	
	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
#ifdef RJW_DEBUG
	plist_to_file(syncplist, "c:\\temp1\\delSync.plist");
#endif
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Track deletion error: GetCigFileContent() returns zero length and null contents.\n");
		nRet = ERR_INVALID_PARAM;
		goto LOC_COMMON_END;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);

	//send assert
	NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);		
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	NO_NULL_GOTO(SendPlistMsgAtc(syncFinishPlist), LOC_COMMON_END);
	
	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(5);
		plist_safe_free(recvPlist);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END);
		
		vector<char*> assetIDStr;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(5);
				NO_NULL_GOTO(SendPlistMsgAtc(errorPlist), LOC_COMMON_END);
				plist_safe_free(errorPlist);
			}

			for( i = 0; i < (int)assetIDStr.size(); i++ )
				SAFE_FREE(assetIDStr[i]);

			//bBreak = true;
		}
		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			bBreak = true;
		}

		if (bBreak)
			break;
	}


	if (i >= MAX_RECV_TRY_NUM)
		nRet = ERR_INVALID_PACKET;

	//compress and write cdb
//	m_pRItdbManager->WriteItdb();

LOC_COMMON_END:
	m_rjwTest = -1;
	plist_safe_free(assertPlist);
	plist_safe_free(reqSyncPlist);
	plist_safe_free(recvPlist);
	plist_safe_free(syncFinishPlist);

	return nRet;
}

int CMobileDeviceWrapper::DeleteTracksAndPlaylists(std::vector<Itdb_Track *> &tracks, std::vector<Itdb_Playlist *> &playlists)
{
	int nRet = ERR_OK;
	plist_t assertPlist = NULL;
	plist_t reqSyncPlist = NULL;
	plist_t recvPlist = NULL;
	int i = 0;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;
	guint64 itdb_id;
	std::vector<guint64> delPlaylistIDs;
	std::vector<TrackIDsInfo *> trackIDsInfoList;
// 	if (tracks.size() == 0)
// 		return ERR_INVALID_PARAM;

	if ( !tracks.size() && !playlists.size() )
		return ERR_OK;

	itdb_id = m_pItdbManagerByML->GetItdbID();

	MakePlist_PowerAsset(&assertPlist);

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			

	MakePlist_MusicRequestSyncData(&reqSyncPlist);

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);	
	//	return ERR_INVALID_PACKET;

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END);

		if (IsReadyForSync(recvPlist))
		{
			break;
		}

		plist_safe_free(recvPlist);
	}
	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Track & Playlist deletion error: IsReadyForSync() failed.\n");
		plist_safe_free(assertPlist);
		return ERR_INVALID_PACKET;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;
	//Itdb_Track *track = tracks[0];

	//write sync .plist
	m_pItdbManagerByML->DeleteTrack(tracks, &trackIDsInfoList);
	
	guint64 mainplaylist_id = m_pItdbManagerByML->GetMainPlaylistID();

	for (i = 0; i < (int)playlists.size(); i ++)
	{
		delPlaylistIDs.push_back(playlists[i]->id);
		AGAIN_RUN_INVALID_SOCKET(m_pItdbManagerByML->DeletePlaylist(playlists[i]))
	}

	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);
	plist_safe_free(recvPlist);

	plist_t syncplist;

	MakePlist_DeleteTracksAndPlaylistsSync(mainplaylist_id, itdb_id, trackIDsInfoList, delPlaylistIDs, nIDMediaSync, &syncplist);


	for (i = 0; i < (int)trackIDsInfoList.size(); i ++)
		SAFE_DELETE(trackIDsInfoList[i]);


	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Track & Playlist deletion error: GetCigFileContent() returns zero length and null contents.\n");
		return ERR_INVALID_PARAM;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);

	//send assert
	NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	plist_t syncFinishPlist;
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	NO_NULL_GOTO(SendPlistMsgAtc(syncFinishPlist), LOC_COMMON_END);
	plist_safe_free(syncFinishPlist);

	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(5);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END);

		vector<char*> assetIDStr;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(5);
				NO_NULL_GOTO(SendPlistMsgAtc(errorPlist), LOC_COMMON_END);
				plist_safe_free(errorPlist);
			}

			for( i = 0; i < (int)assetIDStr.size(); i++ )
				SAFE_FREE(assetIDStr[i]);
			break;

		}
		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			bBreak = true;
		}

		plist_safe_free(recvPlist);
		if (bBreak)
			break;
	}


	if (i >= MAX_RECV_TRY_NUM)
		return ERR_INVALID_PACKET;

	//compress and write cdb
	m_pItdbManagerByML->WriteItdb();
LOC_COMMON_END:
	return nRet;
}

#include "itdb.h"

int	CMobileDeviceWrapper::AddMusic(vector<char*>& arrayPaths, vector<Itdb_Track *> *newTracks)
{
	int nRet = ERR_OK;
	plist_t assertPlist = NULL;
	plist_t reqSyncPlist = NULL;
	plist_t plist_FinishedSyncingMetadata = NULL;
	plist_t recvPlist = NULL;
	plist_t syncPlist = NULL;
	char *syncPlistBin = NULL;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	int i = 0;
	int j = 0;
	uint32_t len = 0;
	AddTrackSynPlistInfo syncPlistBaseData;
	char syncPlistPath[MAX_FNAME];
	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;
	uint32_t syncplist_len = 0;
	vector<char*> assetIDStr;
	vector<Itdb_Track*> addTrackPtrs;
	int nCountSend = 1;
	BOOL bErrorMessage = TRUE;

	m_rjwTest = 0;
	//add track to iTunesCDB
	std::vector<TRACK_HEADER*> tempv;
	memset(&syncPlistBaseData, 0, sizeof(AddTrackSynPlistInfo));
	m_pItdbManagerByML->AddTrack(true, arrayPaths,NULL, tempv, &syncPlistBaseData, newTracks);

	//----------------- get ready for data syncing -----------------
	{
		OutPutStringToFile("Music 1");
		//send power asset msg for 4 times
		COND_FAIL_GOTO (MakePlist_PowerAsset(&assertPlist) != ERR_OK, ERR_INVALID_PARAM, LOC_COMMON_END);
		for (i = 0; i < 4; i++)
			NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);

		//send requesting sync msg
		MakePlist_MusicRequestSyncData(&reqSyncPlist);
		NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);

		OutPutStringToFile("Music 2");
		//receive ready sync msg
		for(i = 0; i < MAX_RECV_TRY_NUM; i++)
		{
			Sleep(5);
			NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END);
			if (IsReadyForSync(recvPlist))	// get grappa key
				break;

			plist_safe_free(recvPlist);
		}
		COND_FAIL_GOTO(i >= MAX_RECV_TRY_NUM, ERR_INVALID_PARAM, LOC_COMMON_END);

		//get grappa data
		COND_FAIL_GOTO(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET, LOC_COMMON_END);
		plist_safe_free(recvPlist);
	}/* get ready for data syncing */

	//----------------- write sync plist & cig file -----------------
	{
		//get sync plist
		{
			OutPutStringToFile("Music 3");
			SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
			OutPutStringToFile("Music 33");

			//initialize base data of sync plist
			syncPlistBaseData.revision = nIDMediaSync;
			OutPutStringToFile("Music 34");



			COND_FAIL_GOTO(!arrayPaths.size(), ERR_INVALID_PARAM, LOC_COMMON_END);
			
			MakePlist_AddMediaSync(&syncPlistBaseData, &syncPlist);
			OutPutStringToFile("Music 35");
			plist_to_bin(syncPlist, &syncPlistBin, &syncplist_len);
			OutPutStringToFile("Music 36");
			plist_free(syncPlist);
		}
		OutPutStringToFile("Music 4");

		//get cig
		{
			int errType = GetCigFileContent((BYTE*)syncPlistBin, syncplist_len, &pCigContent, &nCig);
			COND_RETURN(errType != ERR_OK, errType);
		}

		memset(syncPlistPath, 0, sizeof(syncPlistPath));
		sprintf(syncPlistPath, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
		COND_RETURN(!WriteContentToDeviceFile(NULL, syncPlistBin, syncplist_len, syncPlistPath), ERR_INVALID_PACKET);
		strcat(syncPlistPath, ".cig");
		COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, syncPlistPath), ERR_INVALID_PACKET);

		OutPutStringToFile("Music 5");

		SAFE_FREE(syncPlistBin);
	}/* write sync plist & cig file */

	//----------------- write cdb -----------------
	{
		OutPutStringToFile("Music 6");
		//send power assert
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);

		//send 'FinishedSyncingMetadata' msg
		OutPutStringToFile("Music 6A");
		MakePlist_FinishedSync(nIDMediaSync, &plist_FinishedSyncingMetadata);
		OutPutStringToFile("Music 6B");
		NO_NULL_GOTO(SendPlistMsgAtc(plist_FinishedSyncingMetadata), LOC_COMMON_END);		
		OutPutStringToFile("Music 6C");
		plist_safe_free(plist_FinishedSyncingMetadata);
		m_pItdbManagerByML->WriteItdb();
	}/* write cdb */

	char airlockPath[MAX_FNAME];
	plist_t plistComplete = NULL;
	plist_t errorPlist = NULL;

	OutPutStringToFile("Music 7");
	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END);			// 25

		//char * xml=NULL;
		//plist_to_xml(recvPlist, &xml, &len);

		len = 0;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_safe_free(recvPlist);
			break;
		}

		plist_safe_free(recvPlist);
	}
	
	OutPutStringToFile("Music 8B");
	COND_FAIL_GOTO(i >= MAX_RECV_TRY_NUM, ERR_INVALID_PARAM, LOC_COMMON_END);
	// -------------------Copying (%ld/%ld): %s-------------------	* N

	for ( i = 0; i < (int)assetIDStr.size() ; i++ )
	{
		bErrorMessage = TRUE;
		for ( j = 0; j < arrayPaths.size(); j++ )
		{
			if ( _atoi64(assetIDStr[i]) == syncPlistBaseData.newTracks[j]->dbid )
			{
				sprintf(airlockPath, "/Airlock/Media/%s", assetIDStr[i]);
				if ( WriteToDevice(NULL, arrayPaths[j], airlockPath
					, assetIDStr[i], (double)(nCountSend) / (double)(arrayPaths.size() )) )
				{
					if ( ERR_OK == MakePlist_SendFileComplete(&plistComplete, assetIDStr[i], syncPlistBaseData.newTracks[j]->ipod_path) )
					{
						OutPutStringToFile("Music 8B %d", i);
						SendPlistMsgAtc(plistComplete);
						plist_safe_free(plistComplete);
					}
				}
				bErrorMessage = FALSE;
				nCountSend++;
			}
		}
		if ( bErrorMessage )
		{
			if (MakeFileErrorPlist(assetIDStr[i], &errorPlist) == ERR_OK)
			{
				Sleep(5);
				SendPlistMsgAtc(errorPlist);
				plist_safe_free(errorPlist);
			}
		}
	}

	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)	

		if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			plist_safe_free(recvPlist);
			break;
		}

		plist_safe_free(recvPlist);
	}
	COND_FAIL_GOTO(i >= MAX_RECV_TRY_NUM, ERR_INVALID_PARAM, LOC_COMMON_END);

	// -------------------Imported.-------------------
LOC_COMMON_END:
	m_rjwTest = -1;
	plist_safe_free(assertPlist);
	plist_safe_free(reqSyncPlist);
	return nRet;
}

int	CMobileDeviceWrapper::AddMusicsAndPlaylists(char *strIBDPath, vector<TRACK_HEADER*> &arrTrackDatas, PlayListData *pPlayListData)
{
	int nRet = ERR_OK;
	plist_t assertPlist = NULL;
	plist_t reqSyncPlist = NULL;
	plist_t plist_FinishedSyncingMetadata = NULL;
	plist_t recvPlist = NULL;
	plist_t syncPlist = NULL;
	char *syncPlistBin = NULL;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	int i = 0;
	int j = 0;
	uint32_t len = 0;
	AddTrackSynPlistInfo syncPlistBaseData;
	char syncPlistPath[MAX_FNAME];
	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;
	uint32_t syncplist_len = 0;
	vector<char*> assetIDStr;
	vector<Itdb_Track*> addTrackPtrs;
	char airlockPath[MAX_FNAME];
	plist_t plistComplete = NULL;
	plist_t errorPlist = NULL;

	bool bFinished = false;

	int numTrack = arrTrackDatas.size();
	//COND_FAIL_GOTO( !numTrack || !strIBDPath, ERR_INVALID_PARAM, LOC_COMMON_END);
	m_rjwTest = 0;

	memset(&syncPlistBaseData, 0, sizeof(AddTrackSynPlistInfo));
	syncPlistBaseData.revision = nIDMediaSync;

	//add track to iTunesCDB
	std::vector<char*> arrayPaths;
	m_pItdbManagerByML->AddTrack(false, arrayPaths, strIBDPath, arrTrackDatas, &syncPlistBaseData, NULL);

	//----------------- get ready for data syncing -----------------
	{
		//send power asset msg for 4 times
		COND_FAIL_GOTO (MakePlist_PowerAsset(&assertPlist) != ERR_OK, ERR_INVALID_PARAM, LOC_COMMON_END);
		for (i = 0; i < 4; i++)
			NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);

		//send requesting sync msg
		MakePlist_MusicRequestSyncData(&reqSyncPlist);
		NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);

		OutPutStringToFile("AddMusicPlay ------------- send 0");

		//receive ready sync msg
		for(i = 0; i < MAX_RECV_TRY_NUM; i++)
		{
			Sleep(100);
			NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)
			OutPutStringToFile("AddMusicPlay ------------- recv : %d", m_rjwTest);

			if (IsReadyForSync(recvPlist))	// get grappa key
				break;

			plist_safe_free(recvPlist);
		}
		COND_FAIL_GOTO(i >= MAX_RECV_TRY_NUM, ERR_INVALID_PARAM, LOC_COMMON_END);
		OutPutStringToFile("AddMusicPlay ------------- 1");
		//get grappa data
		COND_FAIL_GOTO(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET, LOC_COMMON_END);
		plist_safe_free(recvPlist);
	}/* get ready for data syncing */

	//----------------- write sync plist & cig file -----------------
	{
		//get sync plist
		{
			SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);

			//initialize base data of sync plist


			//rjw
			AddPlaylistInfo playlistInfo;
			m_pItdbManagerByML->AddPlayLists(pPlayListData, &playlistInfo);
			
			if ( !syncPlistBaseData.newTracks.size() && !pPlayListData->getCount() )
			{
				LoadItdb();
				goto LOC_COMMON_END;
			}

			MakePlist_AddMediaAndPlaylistsSync(&syncPlistBaseData, &playlistInfo, &syncPlist);
			plist_to_bin(syncPlist, &syncPlistBin, &syncplist_len);
		}

		//get cig
		{
			int errType = GetCigFileContent((BYTE*)syncPlistBin, syncplist_len, &pCigContent, &nCig);
			COND_RETURN(errType != ERR_OK, errType);
		}

		memset(syncPlistPath, 0, sizeof(syncPlistPath));
		sprintf(syncPlistPath, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
		COND_RETURN(!WriteContentToDeviceFile(NULL, syncPlistBin, syncplist_len, syncPlistPath), ERR_INVALID_PACKET);
		strcat(syncPlistPath, ".cig");
		COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, syncPlistPath), ERR_INVALID_PACKET);
	}/* write sync plist & cig file */

	//----------------- write cdb -----------------
	{
		//send power assert
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);

		//send 'FinishedSyncingMetadata' msg
		MakePlist_FinishedSync(nIDMediaSync, &plist_FinishedSyncingMetadata);
		NO_NULL_GOTO(SendPlistMsgAtc(plist_FinishedSyncingMetadata), LOC_COMMON_END);		
		plist_safe_free(plist_FinishedSyncingMetadata);
		if ( syncPlistBaseData.newTracks.size() )
			m_pItdbManagerByML->WriteItdb();
	}/* write cdb */


	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		plist_safe_free(recvPlist);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)			// 25

		//char * xml=NULL;
		//plist_to_xml(recvPlist, &xml, &len);

		len = 0;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_safe_free(recvPlist);
			break;
		}
		if (IsSyncFinishedPlist(recvPlist) == ERR_OK)		// plist만 추가할때 여기서 Finished가 들어올때가 있다.
		{
			bFinished = true;
			break;
		}
	}
	COND_FAIL_GOTO(i >= MAX_RECV_TRY_NUM, ERR_INVALID_PARAM, LOC_COMMON_END);
	if ( bFinished )
		goto LOC_FINISHED;
	// -------------------Copying (%ld/%ld): %s-------------------	* N
	FILE *fpIBD = NULL;
//	if ( !bDefault )
	{
		fpIBD = utf8_fopen(strIBDPath, "rb");
		COND_FAIL_GOTO(!fpIBD, ERR_INVALID_PARAM, LOC_COMMON_END);
	}

	int nCountSend = 1;
	BOOL bErrorMessage = TRUE;
	for ( i = 0; i < assetIDStr.size() ; i++ )
	{
		bErrorMessage = TRUE;
		for ( j = 0; j < syncPlistBaseData.newTracks.size(); j++ )
		{
			if ( _atoi64(assetIDStr[i]) == syncPlistBaseData.newTracks[j]->dbid )
			{
				sprintf(airlockPath, "/Airlock/Media/%s", assetIDStr[i]);
				char *filePath;
				//wchar_t *ext, *track_name;
				char status[MAX_FNAME];
				filePath = syncPlistBaseData.newTracks[j]->ipod_path;
// 				ext = GetWC(filePath + safe_strlen(filePath) - 3);
// 				track_name = (wchar_t *)g_utf8_to_utf16 (syncPlistBaseData.newTracks[j]->title, -1, NULL, NULL, NULL);
//				sprintf_s(status, sizeof(status), "Restoring Media File... [%s]", syncPlistBaseData.newTracks[j]->title);
				sprintf_s(status, sizeof(status), "Restoring Media File... [%d/%d]", i + 1, (int)syncPlistBaseData.newTracks.size());
				PrintStatusString(status);

				if (!hasEnoughSize(arrTrackDatas[j]->sizetrack))
					return ERR_LOW_DISKSPACE;

				if ( WriteFileToDevice(NULL, fpIBD, arrTrackDatas[j]->offset, arrTrackDatas[j]->sizetrack, airlockPath, assetIDStr[i], (double)nCountSend / (double)numTrack)) 
				{
					if ( ERR_OK == MakePlist_SendFileComplete(&plistComplete, assetIDStr[i], syncPlistBaseData.newTracks[j]->ipod_path) )
					{
						SendPlistMsgAtc(plistComplete);
						plist_safe_free(plistComplete);
					}
				}
				bErrorMessage = FALSE;
				nCountSend++;
			}
		}
		if ( bErrorMessage )
		{
			if (MakeFileErrorPlist(assetIDStr[i], &errorPlist) == ERR_OK)
			{
				Sleep(5);
				SendPlistMsgAtc(errorPlist);
				plist_safe_free(errorPlist);
			}
		}
	}
	SAFE_FCLOSE(fpIBD);

	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		plist_safe_free(recvPlist);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)	

		if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			break;
		}
	}
	COND_FAIL_GOTO(i >= MAX_RECV_TRY_NUM, ERR_INVALID_PARAM, LOC_COMMON_END);

LOC_FINISHED:

	if ( !syncPlistBaseData.newTracks.size() )
		m_pItdbManagerByML->WriteItdb();


	// -------------------Imported.-------------------
LOC_COMMON_END:
	m_rjwTest = -1;

	plist_safe_free(assertPlist);
	plist_safe_free(reqSyncPlist);
	plist_safe_free(recvPlist);
	return nRet;
}

int CMobileDeviceWrapper::DeletePlaylist(Itdb_Playlist *playlist)
{
	int nRet = ERR_OK;
	plist_t assertPlist;
	plist_t reqSyncPlist;
	plist_t recvPlist;
	int i;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;

	char *xml = 0;
	guint64 itdb_id, playlist_id;

	itdb_id = m_pItdbManagerByML->GetItdbID();
	if (MakePlist_PowerAsset(&assertPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			// SEND	24, 25, 26, 27

	if (MakePlist_MusicRequestSyncData(&reqSyncPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);	//SEND 28

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)
		if (IsReadyForSync(recvPlist))
		{
			break;
		}

		plist_safe_free(recvPlist);
	}
	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Playlist deletion error: IsReadyForSync() failed.\n");
		plist_safe_free(assertPlist);
		return ERR_INVALID_PACKET;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;

	playlist_id = playlist->id;
	AGAIN_RUN_INVALID_SOCKET(m_pItdbManagerByML->DeletePlaylist(playlist))

	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);
	plist_safe_free(recvPlist);

	//write sync .plist
	plist_t syncplist;

	MakePlist_PlaylistDeleteMediaSync(m_pItdbManagerByML->GetMainPlaylistID(), itdb_id, playlist_id, nIDMediaSync, &syncplist);

	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Playlist deletion error: GetCigFileContent() returns zero length and null contents.\n");
		return ERR_INVALID_PARAM;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);
	//send assert
	NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	plist_t syncFinishPlist;
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	NO_NULL_GOTO(SendPlistMsgAtc(syncFinishPlist), LOC_COMMON_END);
	plist_safe_free(syncFinishPlist);

	//receive AssetManifest, send Err and receive SyncFinished
	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		vector<char *> assetIDStr;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(100);
				SendPlistMsgAtc(errorPlist);
				plist_safe_free(errorPlist);
			}

			SAFE_FREE(assetIDStr[0]);
		}
		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			bBreak = true;
		}

		plist_safe_free(recvPlist);
		if (bBreak)
			break;
	}

	if (i >= MAX_RECV_TRY_NUM)
		return ERR_INVALID_PACKET;

	//compress and write cdb
	m_pItdbManagerByML->WriteItdb();

	
	/*
	int i;
	Itdb_Track *track;

	for (i = 0; i < playlist->GetTrackSize(); i ++)
	{
		track = (Itdb_Track *)playlist->GetTrack(i);
		DeleteMusic(track);
	}
	*/
LOC_COMMON_END:
	return nRet;
}

int CMobileDeviceWrapper::AddPlaylist(char *playlistname)
{
	int nRet = ERR_OK;
	plist_t assertPlist;
	plist_t reqSyncPlist;
	plist_t recvPlist;
	int i;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;

	char *xml = 0;
	guint64 itdb_id;

	itdb_id = m_pItdbManagerByML->GetItdbID();

	if (MakePlist_PowerAsset(&assertPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			// SEND	24, 25, 26, 27

	if (MakePlist_MusicRequestSyncData(&reqSyncPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);	//SEND 28
	//	return ERR_INVALID_PACKET;

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)
		if (IsReadyForSync(recvPlist))
		{
			break;
		}

		plist_safe_free(recvPlist);
	}
	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Playlist addition error: IsReadyForSync() failed.\n");
		plist_safe_free(assertPlist);
		return ERR_INVALID_PACKET;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;

	
	Itdb_Playlist *playlist = new Itdb_Playlist();
	playlist->header_size = 0x8C;
	playlist->mhod_num = 1;
	MHODData mhod;
	mhod.type = 1; //MHOD_ID_TITLE;
	mhod.data.string = playlistname;
	mhod_to_bin(&mhod, &playlist->mhod[0], &playlist->mhod_size[0]);

	AGAIN_RUN_INVALID_SOCKET(m_pItdbManagerByML->AddPlaylist(playlist))

	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);
	plist_safe_free(recvPlist);

	//write sync .plist
	plist_t syncplist;
	MakePlist_PlaylistAddMediaSync(m_pMediaDBMgr->tbl_db_info_row.primary_container_pid, itdb_id, playlist->id, playlistname, nIDMediaSync, &syncplist);

	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
	//plist_to_file(syncplist, "C:\\addPlist.xml");
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Playlist addition error: GetCigFileContent() returns zero length and null contents.\n");
		return ERR_INVALID_PARAM;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);
	//send assert
	SendPlistMsgAtc(assertPlist);
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	plist_t syncFinishPlist;
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	SendPlistMsgAtc(syncFinishPlist);
	plist_safe_free(syncFinishPlist);

	//receive AssetManifest, send Err and receive SyncFinished
	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		vector<char*> assetIDStr ;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(100);
				SendPlistMsgAtc(errorPlist);
				plist_safe_free(errorPlist);
			}

			SAFE_FREE(assetIDStr[0]);
		}
		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			bBreak = true;
		}

		plist_safe_free(recvPlist);
		if (bBreak)
			break;
	}

	if (i >= MAX_RECV_TRY_NUM)
		return ERR_INVALID_PACKET;

	//compress and write cdb
	m_pItdbManagerByML->WriteItdb();
LOC_COMMON_END:

	return ERR_OK;
	
}

int	CMobileDeviceWrapper::AddMainPlaylist()
{
	int nRet = ERR_OK;
	plist_t assertPlist;
	plist_t reqSyncPlist;
	plist_t recvPlist;
	int i;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;

	char *xml = 0;
	guint64 itdb_id;

	itdb_id = m_pMediaDBMgr->tbl_db_info_row.db_pid;

	if (MakePlist_PowerAsset(&assertPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	/* Send Power Assertion for 4 times */
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			// SEND	24, 25, 26, 27

	if (MakePlist_MusicRequestSyncData(&reqSyncPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);	//SEND 28

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)
		if (IsReadyForSync(recvPlist))
		{
			break;
		}

		plist_safe_free(recvPlist);
	}
	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Main playlist addition error: IsReadyForSync() fails.\n");
		plist_safe_free(assertPlist);
		return ERR_INVALID_PACKET;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;


	Itdb_Playlist *playlist = new Itdb_Playlist();
	playlist->header_size = 0x8C;
	playlist->mhod_num = 1;
	MHODData mhod;
	mhod.type = 1; //MHOD_ID_TITLE;
	mhod.data.string = (gchar *)getDeviceName();
	mhod_to_bin(&mhod, &playlist->mhod[0], &playlist->mhod_size[0]);

	AGAIN_RUN_INVALID_SOCKET(m_pItdbManagerByML->AddPlaylist(playlist))

	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);
	plist_safe_free(recvPlist);

	//write sync .plist
	plist_t syncplist;
	MakePlist_PlaylistAddMediaSync(m_pMediaDBMgr->tbl_db_info_row.primary_container_pid, itdb_id, m_pMediaDBMgr->tbl_db_info_row.primary_container_pid, getDeviceName(), nIDMediaSync, &syncplist, true);

	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
	//plist_to_file(syncplist, "C:\\addPlist.xml");
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Main playlist addition error: GetCigFileContent() returns zero length and null contents.\n");
		return ERR_INVALID_PARAM;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);
	//send assert
	NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	plist_t syncFinishPlist;
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	NO_NULL_GOTO(SendPlistMsgAtc(syncFinishPlist), LOC_COMMON_END);
	plist_safe_free(syncFinishPlist);

	//receive AssetManifest, send Err and receive SyncFinished
	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		vector<char*> assetIDStr ;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(100);
				NO_NULL_GOTO(SendPlistMsgAtc(errorPlist), LOC_COMMON_END);
				plist_safe_free(errorPlist);
			}

			SAFE_FREE(assetIDStr[0]);
		}
		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			bBreak = true;
		}

		plist_safe_free(recvPlist);
		if (bBreak)
			break;
	}

	if (i >= MAX_RECV_TRY_NUM)
		return ERR_INVALID_PACKET;

	//compress and write cdb
	m_pItdbManagerByML->WriteItdb();
LOC_COMMON_END:
	return nRet;
}

int CMobileDeviceWrapper::UpdatePlayLists(PlayListData *playlistData)
{
	int i = 0;
	int nRet = ERR_OK;

	for ( i = 0; i < playlistData->getCount(); i++ )
	{
		std::vector<Itdb_Track*> tracks;
		 m_pItdbManagerByML->GetTracksByPaths(playlistData->m_entities[i], tracks);
		 AGAIN_RUN_INVALID_SOCKET(MoveTracksToPlaylist(tracks, (Itdb_Playlist*)playlistData->m_entities[i]->GetPlaylistPtr()))
		 tracks.clear();
	}
	return nRet;
}

int	CMobileDeviceWrapper::MoveTracksToPlaylist(std::vector<Itdb_Track *> tracks, Itdb_Playlist *playlist)
{
	int nRet = ERR_OK;
	plist_t assertPlist = NULL;
	plist_t reqSyncPlist = NULL;
	plist_t recvPlist = NULL;
	int i = 0;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;
	guint64 itdb_id;
	UpdatePlaylistSyncPlistInfo syncBaseData;

	m_rjwTest = 0;
	if (tracks.size() == 0 || !playlist)
		return ERR_INVALID_PARAM;

	itdb_id = m_pItdbManagerByML->GetItdbID();

	if (MakePlist_PowerAsset(&assertPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	// Send Power Assertion for 4 times
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);

	if (MakePlist_MusicRequestSyncData(&reqSyncPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);
	//	return ERR_INVALID_PACKET;

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		plist_safe_free(recvPlist);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		if (IsReadyForSync(recvPlist))
		{
			break;
		}

	}

	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Move track error: IsReadyForSync() failed.\n");
		plist_safe_free(assertPlist);
		return ERR_INVALID_PACKET;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;
	Itdb_Track *track = tracks[0];
	
	//write sync plist & cig file
	if ( m_pItdbManagerByML->MoveTracksToPlaylist(tracks, playlist) <= 0 )
	{
		plist_safe_free(recvPlist);
		plist_safe_free(assertPlist);
		return ERR_OK;
	}
	
	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);
	plist_safe_free(recvPlist);

	plist_t syncplist;

	memset(&syncBaseData, 0, sizeof(UpdatePlaylistSyncPlistInfo));
	syncBaseData.itdb_id = m_pItdbManagerByML->GetItdbID();
	syncBaseData.mainplist_id = m_pItdbManagerByML->GetMainPlaylistID();
	syncBaseData.revision = nIDMediaSync;
	syncBaseData.tracks = tracks;
	syncBaseData.ext_playlist = playlist;
	
	MakePlist_UpdatePlaylistSync(&syncBaseData, &syncplist);

	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
	plist_to_file(syncplist, "C:\\temp1\\MoveTrack.xml");
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Move track error: GetCigFileContent() returns zero length and null contents.\n");
		return ERR_INVALID_PARAM;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);

	//send assert
	NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	plist_t syncFinishPlist;
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	NO_NULL_GOTO(SendPlistMsgAtc(syncFinishPlist), LOC_COMMON_END);
	plist_safe_free(syncFinishPlist);

	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(5);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		vector<char*> assetIDStr;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(5);
				SendPlistMsgAtc(errorPlist);
				plist_safe_free(errorPlist);
			}

			for( i = 0; i < (int)assetIDStr.size(); i++ )
				SAFE_FREE(assetIDStr[i]);
			//break;
		}
 		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
 		{
 			bBreak = true;
 		}

		plist_safe_free(recvPlist);
		if (bBreak)
			break;
	}


	if (i >= MAX_RECV_TRY_NUM)
		return ERR_INVALID_PACKET;

	//compress and write cdb
	m_pItdbManagerByML->WriteItdb();
LOC_COMMON_END:
	m_rjwTest = -1;
 
	return nRet;
}

int	CMobileDeviceWrapper::DeleteTracksFromPlaylist(std::vector<Itdb_Track *> tracks, Itdb_Playlist *playlist)
{
	int nRet = ERR_OK;
	plist_t assertPlist = NULL;
	plist_t reqSyncPlist = NULL;
	plist_t recvPlist = NULL;
	int i = 0;
	char *pBplist = NULL;
	uint32_t len = 0;
	uint32_t syncplist_len;
	BYTE *pCigContent = NULL;
	DWORD nCig = 0;
	bool bBreak;
	guint64 itdb_id;
	UpdatePlaylistSyncPlistInfo syncBaseData;

	if (tracks.size() == 0 || !playlist)
		return ERR_INVALID_PARAM;

	itdb_id = m_pItdbManagerByML->GetItdbID();

	if (MakePlist_PowerAsset(&assertPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	// Send Power Assertion for 4 times
	for (i = 0; i < 4; i++)
		NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);

	if (MakePlist_MusicRequestSyncData(&reqSyncPlist) != ERR_OK)
		return ERR_INVALID_PACKET;

	NO_NULL_GOTO(SendPlistMsgAtc(reqSyncPlist), LOC_COMMON_END);	

	plist_safe_free(reqSyncPlist);

	for(i = 0; i < MAX_RECV_TRY_NUM; i++)
	{
		Sleep(100);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		if (IsReadyForSync(recvPlist))
		{
			break;
		}

		plist_safe_free(recvPlist);
	}

	if ( i >= MAX_RECV_TRY_NUM )
	{
		TRACE(traceAppMsg, 0, "RJW Track deletion error: IsReadyForSync() failed.\n");
		plist_safe_free(assertPlist);
		return ERR_INVALID_PACKET;
	}

	DWORD nIDMediaSync = 0;
	LPVOID pMediaGrappa = NULL;
	DWORD nlenGrappa = 0;
	Itdb_Track *track = tracks[0];

	//write sync plist & cig file
	m_pItdbManagerByML->DeleteTracksFromPlaylist(tracks, playlist);
	COND_RETURN(ERR_OK != FromPlist_GetDeviceMediaIDandGrappa(recvPlist, &nIDMediaSync, &pMediaGrappa, &nlenGrappa), ERR_INVALID_PACKET);
	plist_safe_free(recvPlist);

	plist_t syncplist;

	memset(&syncBaseData, 0, sizeof(UpdatePlaylistSyncPlistInfo));
	syncBaseData.itdb_id = m_pItdbManagerByML->GetItdbID();
	syncBaseData.mainplist_id = m_pItdbManagerByML->GetMainPlaylistID();
	syncBaseData.revision = nIDMediaSync;
	syncBaseData.tracks = tracks;
	syncBaseData.ext_playlist = playlist;

	MakePlist_UpdatePlaylistSync(&syncBaseData, &syncplist);

	len = 0;
	syncplist_len = 0;
	plist_to_bin(syncplist, &pBplist, &syncplist_len);
	plist_safe_free(syncplist);

	//get cig file	
	SetGrappaValue(m_GrappaCKey, pMediaGrappa, nlenGrappa);
	int errType = GetCigFileContent((BYTE*)pBplist, syncplist_len, &pCigContent, &nCig);
	COND_RETURN(errType != ERR_OK, errType);

	if (nCig == 0)
	{
		TRACE(traceAppMsg, 0, "RJW Track deletion error: GetCigFileContent() returns zero length and null contents.\n");
		return ERR_INVALID_PARAM;
	}

	char strSyncPlist[MAX_FNAME];
	sprintf(strSyncPlist, "/iTunes_Control/Sync/Media/Sync_%08ld.plist", nIDMediaSync);
	COND_RETURN(!WriteContentToDeviceFile(NULL, pBplist, syncplist_len, strSyncPlist), ERR_INVALID_PACKET);
	SAFE_FREE(pBplist);

	strcat(strSyncPlist, ".cig");
	COND_RETURN(!WriteContentToDeviceFile(NULL, pCigContent, nCig, strSyncPlist), ERR_INVALID_PACKET);

	//send assert
	NO_NULL_GOTO(SendPlistMsgAtc(assertPlist), LOC_COMMON_END);			
	plist_safe_free(assertPlist);

	//send FinishedSyncingMetadata
	plist_t syncFinishPlist;
	MakePlist_FinishedSync(nIDMediaSync, &syncFinishPlist);
	NO_NULL_GOTO(SendPlistMsgAtc(syncFinishPlist), LOC_COMMON_END);
	plist_safe_free(syncFinishPlist);

	for (i = 0; i < MAX_RECV_TRY_NUM; i ++)
	{
		Sleep(5);
		NO_NULL_GOTO(RecvPlistMsgAtc(&recvPlist), LOC_COMMON_END)

		vector<char*> assetIDStr;
		bBreak = false;
		if (IsAssetManifestPlist(recvPlist, assetIDStr) == ERR_OK)
		{
			plist_t errorPlist = NULL;
			if (MakeFileErrorPlist(assetIDStr[0], &errorPlist) == ERR_OK)
			{
				Sleep(5);
				SendPlistMsgAtc(errorPlist);
				plist_safe_free(errorPlist);
			}

			for( i = 0; i < (int)assetIDStr.size(); i++ )
				SAFE_FREE(assetIDStr[i]);
			break;

		}
		else if (IsSyncFinishedPlist(recvPlist) == ERR_OK)
		{
			bBreak = true;
		}

		plist_safe_free(recvPlist);
		if (bBreak)
			break;
	}


	if (i >= MAX_RECV_TRY_NUM)
		return ERR_INVALID_PACKET;

	//compress and write cdb
	m_pItdbManagerByML->WriteItdb();
LOC_COMMON_END:
	return nRet;
}

int CMobileDeviceWrapper::IsAssetManifestPlist(plist_t plist, vector<char*> &assetIDStr)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return ERR_INVALID_PARAM;

	int i = 0;
	plist_t paramsDic = NULL;
	plist_t assetManifestDic = NULL;
	plist_t mediaArray = NULL;
	plist_t assetDic = NULL;
	plist_t assetID = NULL;
	char *strVal = NULL;

	char *assetIDBuf = NULL;
	paramsDic = plist_dict_get_item(plist, "Params");
	
	if (paramsDic)
	{
		assetManifestDic = plist_dict_get_item(paramsDic, "AssetManifest");
		COND_RETURN (!assetManifestDic, ERR_INVALID_PARAM);

		mediaArray = plist_dict_get_item(assetManifestDic, "Media");
		COND_RETURN(!mediaArray, ERR_INVALID_PARAM);

		uint32_t numAsset = plist_array_get_size(mediaArray);
		COND_RETURN(!numAsset, ERR_INVALID_PARAM);

		for(i = 0; i < (int)numAsset; i++)
		{
			assetDic = plist_array_get_item(mediaArray, i);
			assetID = plist_dict_get_item(assetDic, "AssetID");
			plist_get_string_val(assetID, &assetIDBuf);
			assetIDStr.push_back(assetIDBuf);
		}
	}
	else
	{
		return ERR_INVALID_PARAM;
	}

	return ERR_OK;
}

int CMobileDeviceWrapper::MakeFileErrorPlist(char* assetIDStr, plist_t *outplist)
{
	plist_t mainDic, subDic;
	
	if (!outplist)
		return ERR_INVALID_PARAM;

	mainDic = plist_new_dict();
	subDic = plist_new_dict();

	plist_dict_insert_item(subDic, "Dataclass", plist_new_string("Media"));
	plist_dict_insert_item(subDic, "ErrorCode", plist_new_uint(3));
	//sprintf(assetIDStr, "%016I64X", assetID);
	plist_dict_insert_item(subDic, "AssetID", plist_new_string(assetIDStr));

	plist_dict_insert_item(mainDic, "Params", subDic);
	plist_dict_insert_item(mainDic, "Command", plist_new_string("FileError"));
	plist_dict_insert_item(mainDic, "Session", plist_new_uint(1));

	*outplist = mainDic;
	return ERR_OK;
}

int	CMobileDeviceWrapper::IsSyncFinishedPlist(plist_t plist)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return ERR_INVALID_PARAM;

	char *commandStr = NULL;
	plist_t command = plist_dict_get_item(plist, "Command");
	plist_get_string_val(command, &commandStr);

	if (!commandStr)
		return ERR_INVALID_PARAM;

	if (!safe_strcmp("SyncFinished", commandStr))
	{
		return ERR_OK;
	}
	return ERR_INVALID_PARAM;
}

plist_t CMobileDeviceWrapper::browseData()
{
	plist_t root = plist_new_dict(), child = plist_new_dict();

	plist_dict_insert_item(root, "Command", plist_new_string("Browse"));

	plist_dict_insert_item(child, "ApplicationType", plist_new_string("User"));
	plist_dict_insert_item(root, "ClientOptions", child);

	return root;
}

//rjw
int CMobileDeviceWrapper::GetCigFileContent(BYTE *pSync, DWORD nlenSync, BYTE **pOutCig, DWORD *nlenCig)
{
	COND_RETURN(!pSync||!nlenCig||!pOutCig||!nlenCig, ERR_INVALID_PARAM);

	g_pDllsWrapper->GetCigKey(m_GrappaCKey, pSync, nlenSync, pOutCig, nlenCig);
	return ERR_OK;
}

int CMobileDeviceWrapper::SetGrappaValue(DWORD keyGrappa, LPVOID grappaValue, DWORD nLen)
{
	COND_RETURN(!keyGrappa || !grappaValue || !nLen, ERR_INVALID_PARAM);
	g_pDllsWrapper->SetGrappaValue(keyGrappa, (BYTE*)grappaValue, nLen);
	return ERR_OK;
}


int CMobileDeviceWrapper::GetGrappaValue(BYTE **out_grappa, DWORD *out_size) 
{
	if (out_grappa == NULL || out_size == NULL)
		return ERR_INVALID_PARAM;

	BYTE hostInfo[0x90];
	memset(hostInfo, 0, 0x90);

	OutPutStringToFile("GetGrappaValue 1");
	*(DWORD*)(hostInfo) = 1;
	*(DWORD*)(hostInfo + 8) = 1;
	memcpy(hostInfo + 0x10, m_DeviceIDChar, safe_strlen(m_DeviceIDChar));
	//U libaryID = 0;
	OutPutStringToFile("GetGrappaValue 2 : %s", m_DeviceIDChar);
	char *strLibaryID = getLibraryID();
	OutPutStringToFile("GetGrappaValue 3");
	COND_RETURN(!strLibaryID, ERR_START_SERVICE);
	
	OutPutStringToFile("GetGrappaValue 4 : %s", strLibaryID);
	memcpy(hostInfo + 0x50, strLibaryID, safe_strlen(strLibaryID));

	SetFP("C:\\grappa.bin", (char*)hostInfo, 0x90);
	COND_RETURN ( !g_pDllsWrapper->GetGrappaKey(hostInfo, &m_GrappaCKey, out_grappa, out_size), ERR_INVALID_PACKET )
		OutPutStringToFile("GetGrappaValue 5");
	return ERR_OK;
}


// KimHM. 20130717
CUuid CMobileDeviceWrapper::new_photo_uuid() const
{
	BYTE uuid[16];
	memset(uuid, 0, 16);

	uuid[15] = 0x66;
	CUuid new_id = CUuid(uuid);
	int i;
	while (!is_new_uuid(new_id))
	{
		BYTE nCarry = 0;
		for (i = 15; i >= 0; i--)
		{
			if (uuid[i] + 1 + nCarry <= 0xFF)
			{
				uuid[i] += 1;
				break;
			}

			nCarry = 1;
			uuid[i] = 0;
		}

		if (i < 0)
		{
			memset(uuid, 0, 16);
			return uuid;
		}

		new_id = CUuid(uuid);
	}

	return new_id;
}

CUuid CMobileDeviceWrapper::new_album_uuid() const
{
	BYTE uuid[16];
	memset(uuid, 0, 16);

	if (photos->m_arrPhotos.empty())
		uuid[15] = 0x64;
	else
	{
		for (int i = 0; i < 16; i++)
			uuid[i] = photos->m_arrPhotos[0].getUUID().get()[i];
	}

	CUuid new_id = CUuid(uuid);
	int i;
	while (!is_new_uuid(new_id))
	{
		BYTE nCarry = 0;
		for (i = 15; i >= 0; i--)
		{
			if (uuid[i] + 1 + nCarry <= 0xFF)
			{
				uuid[i] += 1;
				break;
			}

			uuid[i] = 0;
			nCarry = 1;
		}

		if (i < 0)
		{
			memset(uuid, 0, 16);
			return uuid;
		}

		new_id = CUuid(uuid);
	}

	return new_id;

}

// KimHM. 20130717

bool CMobileDeviceWrapper::is_new_uuid(const CUuid& uuid) const
{
	bool bNew = true;

	for (uint32_t i = 0; i < photos->m_arrAlbums.size(); i++)
	{
		if (photos->m_arrAlbums[i].getUuid() == uuid)
		{
			bNew = false;
			break;
		}
	}

	if (bNew)
	{
		for (uint32_t i = 0; i < photos->m_arrPhotos.size(); i++)
		{
			if (photos->m_arrPhotos[i].getUUID() == uuid)
			{
				bNew = false;
				break;
			}
		}
	}

	return bNew;
}

int CMobileDeviceWrapper::hostInfo(plist_t *outlist)
{
#define HOSTNAME_MAX_LEN		100
	char strUtf8[MAX_STR];
	plist_t pa_list = plist_new_dict();

	plist_t params = plist_new_dict();
	{
		plist_t hostinfo = plist_new_dict();
		{
			char *hostname = new char[HOSTNAME_MAX_LEN];
			gethostname(hostname, HOSTNAME_MAX_LEN);
			plist_dict_insert_item(hostinfo, "SyncHostName", plist_new_string(hostname));
			delete[] hostname;

			plist_t sync_class = plist_new_array();
			plist_dict_insert_item(hostinfo, "SyncedDataclasses", sync_class);

			plist_dict_insert_item(hostinfo, "Version", plist_new_string(get_utf8_from_unic(g_pDllsWrapper->itunesVersion, strUtf8) ? strUtf8 : ""));
			char dupLibraryID[20];
			safe_strcpy(dupLibraryID, getLibraryID());
			plist_dict_insert_item(hostinfo, "LibraryID", plist_new_string(dupLibraryID));		// ?????
		}
		plist_dict_insert_item(params, "HostInfo", hostinfo);
	}

	plist_dict_insert_item(pa_list, "Params", params);
	plist_dict_insert_item(pa_list, "Command", plist_new_string("HostInfo"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(0));

	if (outlist != NULL)
		*outlist = pa_list;

	return ERR_OK;
}

int CMobileDeviceWrapper::MakePlist_FileErrorData(plist_t *out_list, char *DataClass, char *pAssetID)
{
	if (out_list == NULL)
		return ERR_INVALID_PACKET;

	plist_t pa_list = plist_new_dict();

	plist_t params = plist_new_dict();
	{
		plist_dict_insert_item(params, "Dataclass", plist_new_string(DataClass));
		plist_dict_insert_item(params, "ErrorCode", plist_new_uint(3)); 
		plist_dict_insert_item(params, "AssetID", plist_new_string(pAssetID));
	}

	plist_dict_insert_item(pa_list, "Params", params);
	plist_dict_insert_item(pa_list, "Command", plist_new_string("FileError"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	*out_list = pa_list;

	return ERR_OK;
}


int CMobileDeviceWrapper::MakePlist_FinishSyncMetaData(plist_t *out_list)
{
	if (out_list == NULL)
		return ERR_INVALID_PARAM;

	plist_t pa_list = plist_new_dict();

	plist_t params = plist_new_dict();
	{
		plist_t sync_types = plist_new_dict();
		{
			plist_dict_insert_item(sync_types, "Photo", plist_new_uint(1));
			plist_dict_insert_item(sync_types, "Keybag", plist_new_uint(1));
			plist_dict_insert_item(sync_types, "Data", plist_new_uint(2));
			plist_dict_insert_item(sync_types, "Book", plist_new_uint(0));
			plist_dict_insert_item(sync_types, "Media", plist_new_uint(1));
		}
		plist_dict_insert_item(params, "SyncTypes", sync_types);

		plist_t dataclass_anchors = plist_new_dict();
		{
			plist_dict_insert_item(dataclass_anchors, "Photo", plist_new_string("1"));
			plist_dict_insert_item(dataclass_anchors, "Data", plist_new_string("0"));
			plist_dict_insert_item(dataclass_anchors, "Book", plist_new_string("0"));
			plist_dict_insert_item(dataclass_anchors, "Media", plist_new_string("0"));	//rjwD
		}
		plist_dict_insert_item(params, "DataclassAnchors", dataclass_anchors);
	}

	plist_dict_insert_item(pa_list, "Params", params);
	plist_dict_insert_item(pa_list, "Command", plist_new_string("FinishedSyncingMetadata"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	*out_list = pa_list;

	return ERR_OK;
}

int CMobileDeviceWrapper::FromPlist_GetAssetID_MediaData(plist_t node, char **dataClass, char **outVal)
{
	if (outVal == NULL)
		return ERR_INVALID_PARAM;

	if (node == NULL)
		return ERR_INVALID_PARAM;

	plist_t child = plist_dict_get_item(node, "Params");

	if (child == NULL)
		return -1;

	if (plist_get_node_type(child) != PLIST_DICT)
		return -1;

	plist_t grandChild = plist_dict_get_item(child, "AssetManifest");
	if (grandChild == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild) != PLIST_DICT)
		return -1;

	plist_dict_iter iter = NULL;
	plist_t grandChild2 = NULL;
	plist_dict_new_iter(grandChild, &iter);

	plist_t val = NULL;
	bool bEmpty = true;
	while (iter != NULL)
	{
		val = NULL;
		plist_dict_next_item(grandChild, iter, dataClass, &val);

		if (*dataClass == NULL || val == NULL)
			break;
		bEmpty = false;
		if (safe_strcmp(*dataClass, "Media") == 0 || safe_strcmp(*dataClass, "Data") == 0)
		{
			grandChild2 = val;
			break;
		}
	}

	SAFE_FREE(iter);

	if (grandChild2 == NULL)
	{
		if (!bEmpty)
			return -1;
		else
			return 1;
	}

	if (plist_get_node_type(grandChild2) != PLIST_ARRAY)
		return -1;

	if (plist_array_get_size(grandChild2) == 0)
		return -1;

	plist_t grandChild3 = plist_array_get_item(grandChild2, 0);
	if (grandChild3 == NULL)
	{
		return -1;
	}

	plist_t grandChild4 = plist_dict_get_item(grandChild3, "AssetID");
	if (grandChild4 == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild4) != PLIST_STRING)
	{
		return -1;
	}

	plist_get_string_val(grandChild4, outVal);

	return 0;
}

int CMobileDeviceWrapper::MakePlist_SyncFinish(plist_t *out_list)
{
	if (out_list == NULL)
		return ERR_INVALID_PARAM;

	plist_t pa_list = plist_new_dict();

	plist_dict_insert_item(pa_list, "Command", plist_new_string("SyncFinished"));
	plist_dict_insert_item(pa_list, "Session", plist_new_uint(1));

	*out_list = pa_list;

	return ERR_OK;
}

int CMobileDeviceWrapper::Thumbnail(const CUuid& uuid, plist_t *out_list)
{
	if (out_list == NULL)
		return ERR_INVALID_PACKET;

	plist_t thumb_list = plist_new_dict();

	plist_t param = plist_new_dict();
	{
		char *thumb_path = new char[MAX_FNAME];
		safe_strcpy(thumb_path, "Photos/Thumbs/");
		strcat(thumb_path, uuid.get());
		strcat(thumb_path, ".mthmb");

		plist_dict_insert_item(param, "Dataclass", plist_new_string("Photo"));
		plist_dict_insert_item(param, "AssetPath", plist_new_string(thumb_path));
		plist_dict_insert_item(param, "AssetID", plist_new_string(uuid.get()));
	}
	plist_dict_insert_item(thumb_list, "Params", param);

	plist_dict_insert_item(thumb_list, "Command", plist_new_string("FileComplete"));
	plist_dict_insert_item(thumb_list, "Session", plist_new_uint(1));

	*out_list = thumb_list;

	return ERR_OK;
}



int CMobileDeviceWrapper::UnlinkDevice()
{
	if ( m_bSessionStarted )
		g_pDllsWrapper->AMDeviceStopSession(m_Device);
	m_bSessionStarted = FALSE;
	return g_pDllsWrapper->AMDeviceDisconnect(m_Device) == 0;

}


int CMobileDeviceWrapper::LinkDevice()
{
	if ( !g_pDllsWrapper->AMDeviceConnect(m_Device))
	{
		if ( !g_pDllsWrapper->AMDeviceIsPaired(m_Device))
			g_pDllsWrapper->AMDevicePair(m_Device);
		if ( !g_pDllsWrapper->AMDeviceValidatePairing(m_Device))
			return 1;
		g_pDllsWrapper->AMDeviceDisconnect(m_Device);
	}

	return 0;
}

/*
SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND
FROM ZGENERICALBUM
WHERE ZKIND = 1550 OR ZKIND = 2 OR ZKIND = 1000 ORDER BY ZUUID;
*/
int CMobileDeviceWrapper::RestoringContacs(ContactsData *newData)
{
	int nRet = ERR_OK;
	ContactsData *groupInfo = NULL;
	bool bGroup = false;
	//if ( modeGroup & GROUP_MODE_ADD )
	//	bGroup = true;
	NO_NULL_GOTO_M(SaveContactItem(newData, GROUP_NONE, true), LOC_COMMON_END_M);

	if ( newData->m_pContact->m_groupEntities.size() > 0 )
	{
		groupInfo = new ContactsData;
		groupInfo->m_pContact = new ContactsContact;
		groupInfo->m_pContact->m_groupEntities = newData->m_pContact->m_groupEntities;

		//NO_NULL_GOTO_M(SaveContactItem(groupInfo, GROUP_ADD, true), LOC_COMMON_END_M);		
		NO_NULL_GOTO_M(SaveContactItem(groupInfo, GROUP_USING, false), LOC_COMMON_END_M);		
	}
LOC_COMMON_END_M:
	if ( groupInfo )
	{
		groupInfo->m_pContact->m_groupEntities.clear();
		delete groupInfo;
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::AddContactInfo(ContactsData *newData)
{
	int nRet = ERR_OK;
	ContactsData *groupInfo = NULL;
	bool bGroup = false;
	//if ( modeGroup & GROUP_MODE_ADD )
	//	bGroup = true;
	NO_NULL_GOTO_M(SaveContactItem(newData, GROUP_NONE, true), LOC_COMMON_END_M);

	if ( newData->m_pContact->m_groupEntities.size() > 0 )
	{
		groupInfo = new ContactsData;
		groupInfo->m_pContact = new ContactsContact;
		groupInfo->m_pContact->m_groupEntities = newData->m_pContact->m_groupEntities;

		NO_NULL_GOTO_M(SaveContactItem(groupInfo, GROUP_USING, false), LOC_COMMON_END_M);		
	}
LOC_COMMON_END_M:
	if ( groupInfo )
	{
		groupInfo->m_pContact->m_groupEntities.clear();
		delete groupInfo;
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::ImportContactInfo(ContactsData *newData)
{
	int nRet = ERR_OK;
	ContactsData *groupInfo = NULL;
	bool bGroup = false;
	int i, j;
	//if ( modeGroup & GROUP_MODE_ADD )
	//	bGroup = true;
	NO_NULL_GOTO_M(SaveContactItem(newData, GROUP_NONE, true), LOC_COMMON_END_M);

	if ( newData->m_pContact->m_groupEntities.size() > 0 )
	{		
		groupInfo = new ContactsData;
		groupInfo->m_pContact = new ContactsContact;

		std::vector<ContactsGroupEntity*> addGroups;
		std::vector<ContactsGroupEntity*> addedGroups;
		if ( contacts->m_pContact )
		{
			for(i = 0; i < newData->m_pContact->m_groupEntities.size(); i++)
			{
				// 같은 이름의 그룹이 있는가 검색한다.
				int orgIndex = -1;
				ContactsGroupEntity* newEntity = newData->m_pContact->m_groupEntities[i];
				for(j = 0; j < contacts->m_pContact->m_groupEntities.size(); j++)
				{
					if ( safe_strcmp(newEntity->GetName(), contacts->m_pContact->m_groupEntities[j]->GetName()) == 0 )
					{
						orgIndex = j;
						break;
					}
				}

				//같은 이름의 그룹이 있는 경우 그곳에다 성원 contacts를 넘긴다 
				if ( orgIndex >= 0 ){
					ContactsGroupEntity* orgEntity = contacts->m_pContact->m_groupEntities[orgIndex];
					
					for(j = 0; j < newEntity->GetNumMembers(); j++)
					{
						orgEntity->AddMember(newEntity->GetMember(j), newData->m_pContact);
					}
					
					addedGroups.push_back(orgEntity);
				}
				else{ // 새로 창조해야 할 경우
					addGroups.push_back(newData->m_pContact->m_groupEntities[i]);
					addedGroups.push_back(newData->m_pContact->m_groupEntities[i]);
				}
			}
		}	
		else
		{
			addedGroups = newData->m_pContact->m_groupEntities;
		}

		if ( !addGroups.empty() )
		{
			groupInfo->m_pContact->m_groupEntities = addGroups;
			NO_NULL_GOTO_M(SaveContactItem(groupInfo, GROUP_ADD, true), LOC_COMMON_END_M);	
			groupInfo->ClearAll();
		}

		if ( !addedGroups.empty() )
		{
			groupInfo->m_pContact->m_groupEntities = addedGroups;
			NO_NULL_GOTO_M(SaveContactItem(groupInfo, GROUP_USING, false), LOC_COMMON_END_M);	
			groupInfo->ClearAll();
		}
	}

LOC_COMMON_END_M:
	if ( groupInfo )
	{
		delete groupInfo;
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::ImportContactInfo(char *filePath)
{
	void *pr = NULL;
	DWORD fSize = GetFP(filePath, &pr);

	plist_t pImport = NULL;
	plist_from_xml((const char*)pr, fSize, &pImport);

	ContactsData importContacts;

	importContacts.LoadData(pImport, true);
	ImportContactInfo(&importContacts);
	plist_safe_free(pImport);
	SAFE_FREE(pr);
	return ERR_OK;
}

int CMobileDeviceWrapper::SaveContactItem(ContactsData *newData, GROUP_MODE groupMode, bool bNew)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	m_rjwTest = 0;

	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	//m_sk_mobile = StartServices(SYNC_SERVICE,NULL);
	//if ( !m_sk_mobile)
	//	return ERR_START_SERVICE;

	if (!newData->m_pContact)
		return ERR_INVALID_PARAM;

	NO_NULL_GOTO_M(StartSync4Info(IT_CONTACT), LOC_COMMON_END_M);

	m_hThread = CreateThread(NULL, 0, MobileSyncThreadProc, (LPVOID)this, 0, NULL);	

	// Get Change message.
	//plist_t get_change = plist_new_array();
	//plist_array_append_item(get_change, plist_new_string(IDM_SDM_GETCHANGE));
	//plist_array_append_item(get_change, plist_new_string(IMD_CLASS_NAME_CONTACT));
	//NO_NULL_GOTO_M(SendPlistMsgMS(get_change), LOC_COMMON_END_M);
	//plist_safe_free(get_change);

	//while(1)
	//{
	//	plist_t changes=NULL;
	//	NO_NULL_GOTO_M(GetFirstRecvMsg(&changes), LOC_COMMON_END_M);		
	//	//NO_NULL_GOTO_M(RecvPlistMsgMS(&changes), LOC_COMMON_END_M);
	//	if ( changes == NULL)
	//	{
	//		nRet = ERR_INVALID_PACKET;
	//		goto LOC_COMMON_END_M;
	//	}

	//	if ( plist_array_get_size(changes) <= 0 )
	//	{
	//		plist_safe_free(changes);
	//		nRet = ERR_INVALID_PACKET;
	//		goto LOC_COMMON_END_M;
	//	}
	//	plist_t sdm = plist_array_get_item(changes, 0);
	//	if ( plist_get_node_type(sdm) != PLIST_STRING)
	//	{
	//		plist_safe_free(changes);
	//		nRet = ERR_INVALID_PACKET;
	//		goto LOC_COMMON_END_M;
	//	}

	//	char * strkind = NULL;
	//	plist_get_string_val(sdm, &strkind);
	//	if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
	//	{
	//		plist_safe_free(changes);
	//		nRet = ERR_INVALID_PACKET;
	//		goto LOC_COMMON_END_M;
	//	}
	//	if ( strkind )
	//		free(strkind);

	//	// Get Changed Contacts
	//	plist_t dictcontacts = plist_array_get_item(changes, 2);
	//	if ( plist_get_node_type(dictcontacts) == PLIST_DICT)
	//	{
	//		if (pContactsChange)
	//		{
	//			pContactsChange->AddEntity(dictcontacts, changes);
	//		}
	//	}

	//	plist_t continueitem = plist_array_get_item(changes, 3);
	//	if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
	//	{
	//		plist_safe_free(changes);
	//		nRet = ERR_INVALID_PACKET;
	//		goto LOC_COMMON_END_M;
	//	}

	//	BYTE bContinue=0;
	//	plist_get_bool_val(continueitem, &bContinue);
	//	// Acknowledge
	//	plist_t continuecontacts = plist_new_array();
	//	plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
	//	plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CONTACT));
	//	NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
	//	plist_safe_free(continuecontacts);

	//	if ( !bContinue)
	//	{
	//		plist_safe_free(changes);
	//		break;
	//	}
	//}

	plist_t ping = plist_new_array();
	plist_array_append_item(ping, plist_new_string(IDM_DL_PING));
	plist_array_append_item(ping, plist_new_string(IMD_CLASS_NAME_CONTACT));
	NO_NULL_GOTO_M(SendPlistMsgMS(ping), LOC_COMMON_END_M);
	plist_safe_free(ping);

	plist_t dataPlist = NULL;
	plist_t save_body = NULL;
	plist_t cmds = NULL;
	plist_t arrclass = NULL;

	//ContactsContact
	if (newData->m_pContact)
	{
		if ( newData->m_pContact->m_contactEntities.size() > 0 )
		{
			save_body = plist_new_array();
			plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
			plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
			dataPlist = newData->m_pContact->GetContactsPlist(bNew);
			plist_array_append_item(save_body, dataPlist);
			plist_array_append_item(save_body, plist_new_bool(TRUE));

			cmds = plist_new_dict();
			arrclass = plist_new_array();
			plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_NAME));
			plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_GROUP));
			plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
			plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
			plist_array_append_item(save_body, cmds);
			NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);			

			NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
			
			if ( bNew )
			{
				NO_NULL_GOTO_M(newData->m_pContact->RemapContactsKey(pRecv), LOC_COMMON_END_M);
			}
			else
			{
				if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
				{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }
			}

			plist_safe_free(pRecv);
			plist_safe_free(save_body);
		}

		if ( groupMode && newData->m_pContact->m_groupEntities.size() > 0 )
		{
			save_body = plist_new_array();
			plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
			plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
			dataPlist = newData->m_pContact->GetGroupsPlist(groupMode);
			plist_array_append_item(save_body, dataPlist);
			plist_array_append_item(save_body, plist_new_bool(TRUE));

			cmds = plist_new_dict();
			arrclass = plist_new_array();
			plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_NAME));
			plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_GROUP));
			plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
			plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
			plist_array_append_item(save_body, cmds);
			NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);			

			NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
			
			if ( groupMode == GROUP_ADD )
			{
				NO_NULL_GOTO_M(newData->m_pContact->RemapGroupsKey(pRecv), LOC_COMMON_END_M);
			}
			else
			{
				if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
				{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }
			}

			plist_safe_free(pRecv);

			plist_safe_free(save_body);
		}
		//Sleep(350);
	}

	//ContactsEmail
	if (newData->m_pEmail && newData->m_pEmail->m_entities.size() > 0)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
		dataPlist = newData->m_pEmail->GetPlist();
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_EMAIL));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

		plist_to_file(save_body, "c:\\temp1\\aaO.plist");

		plist_safe_free(save_body);

		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }
		plist_safe_free(pRecv);
		//Sleep(350);
	}

	//ContactsPhoneNumber
	if (newData->m_pPhoneNumber && newData->m_pPhoneNumber->m_entities.size() > 0 )
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
		dataPlist = newData->m_pPhoneNumber->GetPlist();
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_PHONENUMBER));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

		plist_safe_free(save_body);
		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }

		plist_safe_free(pRecv);
		//Sleep(350);
	}

	//ContactsStreetAddress
	if (newData->m_pStreetAddress && newData->m_pStreetAddress->m_entities.size() > 0 )
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
		dataPlist = newData->m_pStreetAddress->GetPlist();
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_STREETADDRESS));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

		plist_safe_free(save_body);

		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }

		plist_safe_free(pRecv);
		//Sleep(350);
	}

	//ContactsURL
	if (newData->m_pURL && newData->m_pURL->m_entities.size() > 0)
	{
		dataPlist = newData->m_pURL->GetPlist();
		if ( dataPlist )
		{
			save_body = plist_new_array();
			plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
			plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
			plist_array_append_item(save_body, dataPlist);
			plist_array_append_item(save_body, plist_new_bool(TRUE));

			cmds = plist_new_dict();
			arrclass = plist_new_array();
			plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_URL));
			plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
			plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
			plist_array_append_item(save_body, cmds);
			NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

			plist_safe_free(save_body);

			NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
			if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
			{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }

			plist_safe_free(pRecv);
			//Sleep(350);
		}
	}

	//ContactsDate
	if (newData->m_pDate && newData->m_pDate->m_entities.size() > 0)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
		dataPlist = newData->m_pDate->GetPlist();
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_DATE));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

		plist_safe_free(save_body);

		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }

		plist_safe_free(pRecv);
		//Sleep(350);
	}

	//ContactsDate
	if (newData->m_pRelatedNames && newData->m_pRelatedNames->m_entities.size() > 0)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
		dataPlist = newData->m_pRelatedNames->GetPlist();
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_RELATED_NAME));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

		plist_safe_free(save_body);

		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }

		plist_safe_free(pRecv);
		//Sleep(350);
	}

	if (newData->m_pIM && newData->m_pIM->m_entities.size() > 0)
	{
		save_body = plist_new_array();
		plist_array_append_item(save_body, plist_new_string(IDM_SDM_PROCCHANGE) );
		plist_array_append_item(save_body, plist_new_string(IMD_CLASS_NAME_CONTACT));
		dataPlist = newData->m_pIM->GetPlist();
		plist_array_append_item(save_body, dataPlist);
		plist_array_append_item(save_body, plist_new_bool(TRUE));

		cmds = plist_new_dict();
		arrclass = plist_new_array();
		plist_array_append_item(arrclass, plist_new_string(CONTACT_ENTITY_IM));
		plist_dict_insert_item(cmds, IDM_SYNC_DEVLINK, arrclass);
		plist_dict_insert_item(cmds, IDM_SYNC_DEVALLRECORDS, plist_new_bool(TRUE));
		plist_array_append_item(save_body, cmds);
		NO_NULL_GOTO_M(SendPlistMsgMS(save_body), LOC_COMMON_END_M);

		plist_safe_free(save_body);

		NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
		if ( !IsSDMRemapRecordIdentifiers(pRecv) )	
		{	nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M; }

		plist_safe_free(pRecv);
		//Sleep(350);
	}

	//Sleep(m_updateWaitTime);
	plist_t finishcontact = plist_new_array();
	plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
	plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CONTACT));
	NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);
	plist_safe_free(finishcontact);	

	NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
	if ( !IsSDMFinishedSession(pRecv) )
		nRet = ERR_INVALID_PACKET;
	
LOC_COMMON_END_M:
	//Sleep(2000);
	m_rjwTest = -1;

	plist_safe_free(pRecv);
	FinishServiceMobileSync();
	return nRet;
}

int	CMobileDeviceWrapper::DeleteAllContacts()
{
	ContactsData *contacts = new ContactsData();
	int i, nRet = 0;
	int contactsNum, groupsNum;
	AGAIN_RUN_INVALID_SOCKET(LoadContactsData(contacts));

	ContactsContact *contact = contacts->m_pContact;
	if (contact)
	{
		//delete contacts
		contactsNum = contact->m_contactEntities.size();
		std::vector<char *> delItemKeys;

		for (i = 0; i < contactsNum; i ++)
			delItemKeys.push_back(contact->m_contactEntities[i]->GetKey());

		if (contactsNum > 0)
		{
			AGAIN_RUN_INVALID_SOCKET(DeleteContactItem(delItemKeys, contactsNum, NULL));
		}

		//delete groups
		delItemKeys.clear();
		groupsNum = contact->m_groupEntities.size();
		for (i = 0; i < groupsNum; i ++)
			delItemKeys.push_back(contact->m_groupEntities[i]->GetKey());

		if (groupsNum > 0)
		{
			AGAIN_RUN_INVALID_SOCKET(DeleteContactItem(delItemKeys, groupsNum, NULL));
		}
	}

LOC_COMMON_END:
	SAFE_DELETE(contacts);

	return nRet;
}

int CMobileDeviceWrapper::DeleteContactItem(std::vector<char *> arrNos, int count, ContactsData * pContactsChange)
{
	int nRet = ERR_OK;
	
	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	//m_sk_mobile = StartServices(SYNC_SERVICE,NULL);
	//if ( !m_sk_mobile )
	//	return ERR_START_SERVICE;

	NO_NULL_GOTO_M(StartSync4Info(IT_CONTACT), LOC_COMMON_END_M);

	m_hThread = CreateThread(NULL, 0, MobileSyncThreadProc, (LPVOID)this, 0, NULL);	
	// Send Get Change message.
	//plist_t get_change = plist_new_array();
	//plist_array_append_item(get_change, plist_new_string(IDM_SDM_GETCHANGE));
	//plist_array_append_item(get_change, plist_new_string(IMD_CLASS_NAME_CONTACT));
	//NO_NULL_GOTO_M(SendPlistMsgMS(get_change), LOC_COMMON_END_M);
	//plist_safe_free(get_change);

	//while(1)
	//{
	//	plist_t changes=NULL;
	//	NO_NULL_GOTO_M(GetFirstRecvMsg(&changes), LOC_COMMON_END_M);		
	//	//NO_NULL_GOTO_M(RecvPlistMsgMS(&changes), LOC_COMMON_END_M);
	//	if ( changes == NULL )
	//		return ERR_INVALID_PACKET;

	//	if ( plist_array_get_size(changes) <= 0 )
	//	{
	//		plist_safe_free(changes);
	//		return ERR_INVALID_PACKET;
	//	}
	//	plist_t sdm = plist_array_get_item(changes, 0);
	//	if ( plist_get_node_type(sdm) != PLIST_STRING)
	//	{
	//		plist_safe_free(changes);
	//		return ERR_INVALID_PACKET;
	//	}

	//	char * strkind = NULL;
	//	plist_get_string_val(sdm, &strkind);
	//	if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
	//	{
	//		plist_safe_free(changes);
	//		return ERR_INVALID_PACKET;
	//	}
	//	if ( strkind )
	//		free(strkind);

	//	// Get Changed Contacts
	//	plist_t dictcontacts = plist_array_get_item(changes, 2);
	//	if ( plist_get_node_type(dictcontacts) == PLIST_DICT)
	//	{
	//		if (pContactsChange)
	//			pContactsChange->AddEntity(dictcontacts, changes);
	//	}

	//	plist_t continueitem = plist_array_get_item(changes, 3);
	//	if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
	//	{
	//		plist_safe_free(changes);
	//		return ERR_INVALID_PACKET;
	//	}

	//	BYTE bContinue=0;
	//	plist_get_bool_val(continueitem, &bContinue);

	//	// Acknowledge
	//	plist_t continuecontacts = plist_new_array();
	//	plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
	//	plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CONTACT));
	//	NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
	//	plist_safe_free(continuecontacts);

	//	if ( !bContinue)
	//	{
	//		plist_safe_free(changes);
	//		break;
	//	}
	//}

	plist_t pRecv = NULL;

	plist_t ping = plist_new_array();
	plist_array_append_item(ping, plist_new_string(IDM_DL_PING));
	plist_array_append_item(ping, plist_new_string(IMD_CLASS_NAME_CONTACT));
	NO_NULL_GOTO_M(SendPlistMsgMS(ping), LOC_COMMON_END_M);

	plist_safe_free(ping);

	plist_t delete_body=plist_new_array();

	plist_array_append_item(delete_body, plist_new_string(IDM_SDM_PROCCHANGE) );
	plist_array_append_item(delete_body, plist_new_string(IMD_CLASS_NAME_CONTACT));

	plist_t cmds = plist_new_dict();
	int i;
	for ( i = 0 ; i < count; i++ )
	{
		plist_dict_insert_item(cmds, arrNos[i], plist_new_string(IDM_PARAM_END));
	}
	plist_array_append_item(delete_body, cmds);
	NO_NULL_GOTO_M(SendPlistMsgMS(delete_body), LOC_COMMON_END_M);
	plist_safe_free(delete_body);

	NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
	if ( !IsSDMRemapRecordIdentifiers(pRecv) )
	{ nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M;	}

	plist_safe_free(pRecv);
	//Sleep(m_updateWaitTime);

	plist_t finishcontact = plist_new_array();
	plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
	plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CONTACT));
	NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);

	NO_NULL_GOTO_M(GetFirstRecvMsg(&pRecv), LOC_COMMON_END_M);
	if ( !IsSDMFinishedSession(pRecv) )
	{ nRet = ERR_INVALID_PACKET; goto LOC_COMMON_END_M;	}

LOC_COMMON_END_M:
	//Sleep(2000);
	plist_safe_free(finishcontact);
	plist_safe_free(pRecv);
	FinishServiceMobileSync();

	return nRet;
}

int	CMobileDeviceWrapper::LoadContactsData()
{
	SAFE_DELETE(contacts);
	contacts = new ContactsData();

	ResetTetheredSync("Contacts");

	//m_rjwTest = 0;
	int nRet;
	AGAIN_RUN_INVALID_SOCKET(LoadContactsData(contacts));
	//m_rjwTest = -1;
	return nRet;
}

int	CMobileDeviceWrapper::LoadContactsData(ContactsData *pContactsData)
{
	int nRet = ERR_OK;
	
	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	NO_NULL_GOTO_M(StartSync4Info(IT_CONTACT), LOC_COMMON_END_M);	

	m_hThread = CreateThread(NULL, 0, MobileSyncThreadProc, (LPVOID)this, 0, NULL);	

	NO_NULL_GOTO_M(GetAllContactItems(pContactsData), LOC_COMMON_END_M);

	//if ( !(nRet = StartSync4Info(IT_CONTACT)) &&
	//	 !( nRet = GetAllContactItems(pContactsData)) )
		pContactsData->LoadData(false);

	//socket close
LOC_COMMON_END_M:
	
	FinishServiceMobileSync();

	return nRet;
}

int CMobileDeviceWrapper::LoadNotesData()
{
	SAFE_DELETE(notes);
	notes = new NotesData(this);
	int nRet = ERR_OK;
	//if ( !iCloudIsUsed(STR_NOTES) )
	{
		ResetTetheredSync("Notes");
		AGAIN_RUN_INVALID_SOCKET(LoadNotesData(notes));
		return nRet;
	}
}

int	CMobileDeviceWrapper::LoadNotesData(NotesData *pNotesData)
{
	int nRet = ERR_OK;

	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;
	
	NO_NULL_GOTO_M(StartSync4Info(IT_NOTE), LOC_COMMON_END_M);
	NO_NULL_GOTO_M(GetLoadAllNoteItems(pNotesData), LOC_COMMON_END_M);

	pNotesData->LoadData();

	//socket close
LOC_COMMON_END_M:
	FinishServiceMobileSync();

	return nRet;
}

int CMobileDeviceWrapper::LoadCalendarData()
{
	SAFE_DELETE(calendar);
	calendar = new CalendarData();

	int nRet;
	AGAIN_RUN_INVALID_SOCKET( LoadCalendarData(calendar) );
	return nRet;	
}

int CMobileDeviceWrapper::LoadCalendarData(CalendarData *pCalendarData)
{
	int nRet = ERR_OK;

	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	NO_NULL_GOTO_M(StartSync4Info(IT_CALENDAR), LOC_COMMON_END_M);

	NO_NULL_GOTO_M(GetLoadAllCalendarItems(pCalendarData), LOC_COMMON_END_M);

	pCalendarData->LoadData();

	
	//socket close
LOC_COMMON_END_M:
	FinishServiceMobileSync();

	return nRet;
}


int CMobileDeviceWrapper::GenerateUserDatasZip(char *userdataszipPath)
{
	int nRet = ERR_OK;
	int pktlen = 0, mem_pktlen = 0;
	int readLen = 0;
	char *content = NULL;		

	m_rjwTest = 0;
	HSOCKET hSock = StartServices(SYNC_SERVICE_SMS, NULL);// SYNC_SERVICE_SMS
	if ( !hSock || !userdataszipPath)
		return ERR_START_SERVICE;

#if 0
	AFCConnectionRef ref1 = NULL;
	//HSOCKET hSock1 = StartServices("com.apple.afc2", NULL);
	g_pDllsWrapper->AFCConnectionOpen((void*)hSock, 0, &ref1);
	AFCFileRef ref2 = NULL;

	AFCDirectoryRef dir1 = NULL;
	g_pDllsWrapper->AFCDirectoryOpen(ref1, "/", &dir1);
	if ( dir1 )
	{
		TRACE(traceAppMsg, 0, "RJW asd fsdf\n");
	}
	AFCFileRef fref1 = NULL;
	nRet = g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, "/var/wireless/Library/CallHistory/call_history.db", 1, &fref1);
	if ( ref1 )
	{
		TRACE(traceAppMsg, 0, "RJW asd fsdf\n");
	}
#endif

	plist_t cur = plist_new_dict();
	plist_t arr = plist_new_array();
	//plist_array_append_item(arr, plist_new_string("SystemConfiguration"));
	plist_array_append_item(arr, plist_new_string(IMD_SMS_USERDATABASES));

	plist_dict_insert_item(cur, IMD_SMS_SOURCES, arr);

	SendMsgMobile(hSock, cur, TRUE);
	plist_safe_free(cur);

	plist_t recvdumy = NULL;
	RecvMsgMobile(hSock, &recvdumy, true);
	plist_safe_free(recvdumy);


	readLen = recv(hSock, (char*)&pktlen, sizeof(pktlen),0);
	if (readLen < 4) 
	{
		// initial read failed
		return ERR_INVALID_SOCKET;
	}

	FILE *fp = utf8_fopen(userdataszipPath, "wb");
	if ( !fp )
		return ERR_FILE_OPEN;

	mem_pktlen = pktlen;
	content = (char*)malloc(1000);	// 1000byte
	memset((void*)content, 0, 1000);

	memcpy(content, &mem_pktlen, sizeof(mem_pktlen));
	
	readLen = sizeof(mem_pktlen);
	do
	{
		fwrite(content, 1, readLen, fp);	// Generating UserData.zip

		readLen = recv(hSock, content,  1000, 0);
		if (readLen <= 0) {
			break;
		}
		
	} while (readLen > 0);
	
	SAFE_FCLOSE(fp);

	free(content);

	//socket close
	closesocket(hSock);
	m_rjwTest = -1;

	return nRet;
}

int CMobileDeviceWrapper::RunExtractCommand(char *extractUserDatasPath)
{
	char str[MAX_STR] = {0};

	strcpy_s(str, sizeof(str)-1, extractUserDatasPath);

	if (!runCommand(str, 0))
	{
		setErrorCode(8);
		setErrorMessage("IOSHelper is not able to get data from the device. Make sure you are not syncing with iTunes at the same time or try to restart both your device and your computer.");
		unlockDevice();
		return 0;
	}
	else
	{
		m_bBackupRefresh = true;
		unlockDevice();
		return 1;
	}

	return 1;
}


int	CMobileDeviceWrapper::MakePhotoMultiThumbfile(const WCHAR * photofile, CUuid & uuid,	string *muiltthumbfile)
{
	if (photofile == NULL || muiltthumbfile == NULL)
		return ERR_INVALID_PARAM;

	int		bThumb20h = 1;
	int		bThumb40h = 0;
	int		bThumb4Fh = 1;
	int		bThumb9Eh = 1;
	int		bThumbA6h = 1;
	int		bThumbF0h = 0;
	int		bThumb14Ch = 0;
	int		var_74	= 0;
	int		var_58 = 0;

	BYTE	var_30[8] = { 0, 0, 0xF, 0xC3, 0, 0, 0, 0 };
	BYTE	var_38[8] = { 0, 0, 0xF, 0xC5, 0, 0, 0, 0 };
	BYTE	var_40[8] = { 0, 0, 0xF, 0xC4, 0, 0, 0, 0 };
	BYTE	var_28[20] = { 0, 0, 0, 0, 0, 0, 0, 0x20, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0xC } ;
	BYTE	var_E0[4] = { 0, 3, 0x67, 0x80 };
	BYTE	var_DC[4] = { 0, 0, 0xF, 0xBF };
	BYTE	var_D8[4] = { 0, 0, 0x31, 0x60 };
	BYTE	var_D4[4] = { 0, 0, 0x70, 0x80 };
	BYTE	var_D0[4] = { 0, 0, 0xC5, 0x80 };
	BYTE	var_CC[4] = { 0, 0, 0x80, 0xC0 };
	BYTE	var_C8[4] = { 0, 0, 0xB, 0xE1 };
	BYTE	var_C4[4] = { 0, 0, 8, 0 };
	BYTE	var_C0[4] = { 0, 0, 0xD9, 0xE0 };
	BYTE	var_BC[4] = { 0, 0, 0x10, 0x23 };
	BYTE	var_B8[4] = { 0, 0, 0x10, 0x2C };
	BYTE	var_B4[4] = { 0, 1, 0xC2, 0 };
	BYTE	var_B0[4] = { 0, 0, 0xC, 0x45 };
	BYTE	var_AC[4] = { 0, 0, 0x10, 0x24 };
	BYTE	var_A8[4] = { 0, 0, 0xF, 0xC8 };
	BYTE	var_A4[4] = {0, 0, 0x20, 0 };

	setDeviceModel();

	switch(m_dwDeviceModelNo)
	{
	case 0x80000001:	case 0x80000002:	case 0x80000004:	case 0x40000001:
	case 0x40000004:	case 0x40000002:
		bThumb4Fh = 1;
		bThumb9Eh = 0;
		var_74 = 1;
		break;

	case 0x20000001:	case 0x20000002:	case 0x20000004:	case 0x20000008:	
	case 0x20000800:	case 0x20001000:	case 0x20002000:
		bThumb4Fh = 1;
		bThumb9Eh = 0;
		break;

	case 0x80000008:	case 0x80000010:	case 0x80000020:	case 0x80000040:	
	case 0x80000080:	case 0x80000100:	case 0x40000008:
		bThumb4Fh = 1;
		bThumb9Eh = 1;
		break;

	case 0x20000020:	case 0x20000040:	case 0x20000080:	case 0x20000100:	
	case 0x20000200:	case 0x20000400:
		bThumb20h = 0;
		bThumb40h = 1;
		bThumb4Fh = 0;
		bThumbA6h = 0;
		bThumbF0h = 1;
		bThumb14Ch = 1;
		bThumb9Eh = 1;
		var_58 = 1;
		break;

	case 0x40000010:
	case 0x20000010:
	default:
		break;
		
	}

	Bitmap * orgfile = new Bitmap(photofile); 

	// Image rotation
	int nImageOrient = 0;
	UINT sz =orgfile->GetPropertyItemSize(PropertyTagOrientation);

	if ( sz > 0 )
	{
		PropertyItem * tagorient = (PropertyItem*)malloc(sz);
		if ( orgfile->GetPropertyItem(PropertyTagOrientation, sz, tagorient) == Ok )
		{
			nImageOrient = (int)*((WORD*)(tagorient->value));
		}
		free(tagorient);
	}

	if ( nImageOrient >=2 && nImageOrient <=8 )
	{
		const RotateFlipType RotateParams[]={
			RotateNoneFlipX,
			Rotate180FlipNone,
			Rotate180FlipX,
			Rotate270FlipX,
			Rotate90FlipNone,
			Rotate90FlipX,
			Rotate270FlipNone,};
		
		orgfile->RotateFlip(RotateParams[nImageOrient-2]);
	}

	UINT filesize = GetFileSize(photofile);
	
	if ( filesize > 0 )
	{
		string write_buf;
		
		write_buf.clear();
		// Align 4
		BYTE left = filesize & 0x3;
		if ( left != 0 )
			write_buf.append(4-left,0);

		DWORD var_48 = htonl(filesize);
		DWORD var_64 = 0;

		if ( bThumb4Fh )
		{
			var_64 = htonl(filesize+write_buf.length());
			MakeThumbImage(orgfile, 0x4F, write_buf);
		}

		DWORD var_6C = 0;
		if ( bThumb9Eh )
		{
			var_6C = htonl(filesize+write_buf.length());
			MakeThumbImage(orgfile, 0x9E, write_buf);
		}

		DWORD var_5C = 0;
		if ( bThumb14Ch )
		{
			var_5C = htonl(filesize+write_buf.length());
			MakeThumbImage(orgfile, 0x14C, write_buf);
		}

		DWORD var_78 = 0;
		if ( bThumbA6h )
		{
			var_78 = htonl(filesize + write_buf.length());
			MakeThumbImage(orgfile, 0xA6, write_buf);
		}

		DWORD var_44 = htonl(filesize + write_buf.length());
		MakeThumbImage(orgfile, 0x78, write_buf);

		DWORD var_7C = 0;
		if ( bThumb20h )
		{
			var_7C = htonl(filesize + write_buf.length());
			MakeThumbImage(orgfile, 0x20, write_buf);
		}

		DWORD var_68 = 0;
		if ( bThumbF0h )
		{
			var_68 = htonl(filesize + write_buf.length());
			MakeThumbImage(orgfile, 0xF0, write_buf);
		}

		DWORD var_60 = 0;
		if ( bThumb40h )
		{
			var_60 = htonl(filesize + write_buf.length());
			MakeThumbImage(orgfile, 0x40, write_buf);
		}

		DWORD var_50 = htonl(filesize + write_buf.length());

		if ( var_74 == 0 )
		{
			if ( var_58 == 0 )
			{
				write_buf.append((char*)var_30, 8);
			}
			else
			{
				write_buf.append((char*)var_38, 8);
			}
		}
		else
		{
			write_buf.append((char*)var_40, 8);
		}

		write_buf.append((char*)&var_48, 4);
		
		if ( bThumb4Fh )
		{
			write_buf.append((char*)var_C8, 4);
			write_buf.append((char*)&var_64, 4);
			write_buf.append((char*)var_D8, 4);
		}

		if ( bThumb9Eh )
		{
			write_buf.append((char*)var_B0, 4);
			write_buf.append((char*)&var_6C, 4);
			write_buf.append((char*)var_D0, 4);
		}

		if ( bThumb14Ch )
		{
			write_buf.append((char*)var_B8, 4);
			write_buf.append((char*)&var_5C, 4);
			write_buf.append((char*)var_E0, 4);
		}

		if ( bThumbA6h )
		{
			write_buf.append((char*)var_A8, 4);
			write_buf.append((char*)&var_78, 4);
			write_buf.append((char*)var_C0, 4);
		}

		write_buf.append((char*)var_DC, 4);
		write_buf.append((char*)&var_44, 4);
		write_buf.append((char*)var_D4, 4);

		if ( bThumb20h )
		{
			write_buf.append((char*)var_CC, 4);
			write_buf.append((char*)&var_7C, 4);
			write_buf.append((char*)var_C4, 4);
		}

		if ( bThumbF0h )
		{
			write_buf.append((char*)var_BC, 4);
			write_buf.append((char*)&var_68, 4);
			write_buf.append((char*)var_B4, 4);
		}

		if ( bThumb40h )
		{
			write_buf.append((char*)var_AC, 4);
			write_buf.append((char*)&var_60, 4);
			write_buf.append((char*)var_A4, 4);
		}

		write_buf.append((char*) var_28, 20);
		write_buf.append((char*)&var_50, 4);

		write_buf.append((char*)uuid.getbptr(), UUID_BYTE_SIZE);

		DWORD totallen =htonl(write_buf.length() + filesize + 0xC);
		write_buf.append((char*)&totallen, 4);
		DWORD var_F0 = 0x20000000;
		write_buf.append((char*)&var_F0, 4);
		write_buf.append("imth", 4);

		*muiltthumbfile = write_buf;
	}

	delete orgfile;

	return 0;
}


struct RGBTriplet
{
    int r;
    int g;
    int b;
    RGBTriplet(int _r = 0, int _g = 0, int _b = 0) : r(_r), g(_g), b(_b) {};
};

int	CMobileDeviceWrapper::MakeThumbImage(Bitmap * orgfile, DWORD thumbtype, string & retarray)
{
	UINT o_height = orgfile->GetHeight();
	UINT o_width = orgfile->GetWidth();
	double ratio = ((double)o_width) / ((double)o_height);

	int nMargin = 0;
	if (thumbtype == 0x9E)
		nMargin = 8;
	else if (thumbtype == 0x4F)
		nMargin = 4;

	Bitmap *bkBmp = new Bitmap(thumbtype, thumbtype, orgfile->GetPixelFormat());
	Graphics *graphics = new Graphics(bkBmp);
	SolidBrush *black_brush = new SolidBrush(Color::Black);
	SolidBrush *white_brush = new SolidBrush(Color::White);

	graphics->FillRectangle(white_brush, 0, 0, thumbtype, thumbtype);
	graphics->FillRectangle(black_brush, 0, 0, thumbtype - nMargin, thumbtype - nMargin);

	delete white_brush;
	delete black_brush;

	int nLeft, nTop, nWidth = thumbtype - nMargin, nHeight = thumbtype - nMargin;
	if (ratio >= 1)
	{
		nWidth = thumbtype - nMargin;
		nHeight = (int)(nWidth / ratio);
	}
	else
	{
		nHeight = thumbtype - nMargin;
		nWidth = (int)(nHeight * ratio);
	}

	nLeft = (thumbtype - nMargin - nWidth) / 2;
	nTop = (thumbtype - nMargin - nHeight) / 2;

	Bitmap *newBitmap = (Bitmap *)orgfile->GetThumbnailImage(nWidth, nHeight, NULL, NULL);
	graphics->DrawImage(newBitmap, nLeft, nTop, nWidth, nHeight);

	Color clrPixel;
	WORD newVal = 0;
	char tmp[3];
	tmp[2] = '\0';
	size_t zerolen = 0;
	switch ( thumbtype )
	{
	case 0x9E:
		zerolen = 4;
		break;
	case 0x4F:
		zerolen = 2;
		break;
	case 0x14C:
		zerolen = 8;
		break;
	default:
		if ( thumbtype & 0x3 )
			zerolen = 2 * (4 - (thumbtype & 0x3));
		else
			zerolen = 0;
		break;
	}

#if 1
	for (DWORD i = 0; i < thumbtype; i++)		// height
	{
		for (DWORD j = 0; j < thumbtype; j++)	// width
		{
			bkBmp->GetPixel(j, i, &clrPixel);
			newVal = RGB24to16(clrPixel);
			tmp[1]= newVal >> 8;
			tmp[0] = newVal & 0xFF;

			retarray.append(tmp, 2);
		}

		if ( zerolen )
			retarray.append(zerolen,(char)0);
	}
#else
	int width = thumbtype, height = thumbtype;
	vector<RGBTriplet> oldErrors(width + 2);
    for (int y = 0;  y < height;  ++y)
    {
        vector<RGBTriplet> newErrors(width + 2);
        RGBTriplet errorAhead;
        for (int x = 0;  x < width;  ++x)
        {
			bkBmp->GetPixel(x, y, &clrPixel);
			newVal = clrPixel.ToCOLORREF();
            int b = (int)GetRValue(newVal) + (errorAhead.b + oldErrors[x+1].b) / 16;
            int g = (int)GetGValue(newVal) + (errorAhead.g + oldErrors[x+1].g) / 16;
            int r = (int)GetBValue(newVal) + (errorAhead.r + oldErrors[x+1].r) / 16;
            int bAfter = b >> 3;
            int gAfter = g >> 2;
            int rAfter = r >> 3;
            int pixel16 = (rAfter << 11) | (gAfter << 5) | bAfter;

			tmp[0] = (BYTE) pixel16;
            tmp[1] = (BYTE) (pixel16 >> 8);
			retarray.append(tmp, 2);

			int error = r - ((rAfter * 255) / 31);
            errorAhead.r = error * 7;
            newErrors[x].r += error * 3;
            newErrors[x+1].r += error * 5;
            newErrors[x+2].r = error * 1;
            error = g - ((gAfter * 255) / 63);
            errorAhead.g = error * 7;
            newErrors[x].g += error * 3;
            newErrors[x+1].g += error * 5;
            newErrors[x+2].g = error * 1;
            error = b - ((bAfter * 255) / 31);
            errorAhead.b = error * 7;
            newErrors[x].b += error * 3;
            newErrors[x+1].b += error * 5;
            newErrors[x+2].b = error * 1;
        }

        /*pIn += strideIn;
        pOut += strideOut;*/

		oldErrors.swap(newErrors);
    }

#endif
	
	return 0;
}

WORD CMobileDeviceWrapper::RGB24to16(Color clrPixel)
{
	WORD res = 0;
	BYTE r = 0, g = 0, b = 0;

	DWORD clrVal = clrPixel.ToCOLORREF();

#if 0
	r = (clrVal & 0x00FF0000) >> 16;
	g = (clrVal & 0x0000FF00) >> 8;
	b = (clrVal & 0x000000FF);
#else
	r = GetRValue(clrVal);
	g = GetGValue(clrVal);
	b = GetBValue(clrVal);
#endif

	res = 1 << 15;

	BYTE r_part = r >> 3;
	BYTE g_part = g >> 3;
	BYTE b_part = b >> 3;

	res |= r_part << 10;
	res |= g_part << 5;
	res |= b_part;

	return res;
}

bool CMobileDeviceWrapper::IsReadyForSync(plist_t node)
{
	if (node == NULL)
		return false;

	bool bRet = true;
	plist_t child = plist_dict_get_item(node, "Command");
	char *pBuf = NULL;
	if (child == NULL)
		bRet = false;
	else
	{
		if (plist_get_node_type(child) != PLIST_STRING)
			bRet = false;
		else
		{
			plist_get_string_val(child, &pBuf);
			if (pBuf == NULL)
				bRet = false;
			else
				bRet = (safe_strcmp(pBuf, "ReadyForSync") == 0);
		}
	}

	return bRet;
}

bool CMobileDeviceWrapper::IsSyncAllowed(plist_t node)
{
	if (node == NULL)
		return false;

	bool bRet = true;
	plist_t child = plist_dict_get_item(node, "Command");
	char *pBuf = NULL;
	if (child == NULL)
		bRet = false;
	else
	{
		if (plist_get_node_type(child) != PLIST_STRING)
			bRet = false;
		else
		{
			plist_get_string_val(child, &pBuf);
			if (pBuf == NULL)
				bRet = false;
			else
				bRet = (safe_strcmp(pBuf, "SyncAllowed") == 0);
		}
	}

	return bRet;
}

bool CMobileDeviceWrapper::IsIdleExit(plist_t node)
{
	if ( plist_get_node_type(node) != PLIST_DICT )
		return false;
	plist_t child = plist_dict_get_item(node, "Command");
	if ( !child || plist_get_node_type(child) != PLIST_STRING )
		return false;
	char *strCommand = NULL;
	plist_get_string_val(child, &strCommand);
	if ( strCommand 
		&& _strcmpi(strCommand, "IdleExit") == 0 )
		return true;
	return false;
}

// int CMobileDeviceWrapper::FromPlist_GetAssetID_Data(plist_t node, char **outVal)
// {
// 	if (outVal == NULL)
// 		return ERR_INVALID_PARAM;
// 
// 	if (node == NULL)
// 		return ERR_INVALID_PARAM;
// 
// 	plist_t child = plist_dict_get_item(node, "Params");
// 
// 	if (child == NULL)
// 		return -1;
// 
// 	if (plist_get_node_type(child) != PLIST_DICT)
// 		return -1;
// 
// 	plist_t grandChild = plist_dict_get_item(child, "AssetManifest");
// 	if (grandChild == NULL)
// 	{
// 		return -1;
// 	}
// 
// 	if (plist_get_node_type(grandChild) != PLIST_DICT)
// 		return -1;
// 
// 	plist_dict_iter iter = NULL;
// 	plist_t grandChild2 = NULL;
// 	plist_dict_new_iter(grandChild, &iter);
// 
// 	char *key = NULL;
// 	plist_t val = NULL;
// 	bool bEmpty = true;
// 	while (iter != NULL)
// 	{
// 		key = NULL;
// 		val = NULL;
// 		plist_dict_next_item(grandChild, iter, &key, &val);
// 
// 		if (key == NULL || val == NULL)
// 			break;
// 		bEmpty = false;
// 		if (safe_strcmp(key, "Data") == 0)
// 		{
// 			grandChild2 = val;
// 			break;
// 		}
// 	}
// 
// 	SAFE_FREE(iter);
// 
// 	if (grandChild2 == NULL)
// 	{
// 		if (!bEmpty)
// 			return -1;
// 		else
// 			return 1;
// 	}
// 
// 	if (plist_get_node_type(grandChild2) != PLIST_ARRAY)
// 		return -1;
// 
// 	if (plist_array_get_size(grandChild2) == 0)
// 		return -1;
// 
// 	plist_t grandChild3 = plist_array_get_item(grandChild2, 0);
// 	if (grandChild3 == NULL)
// 	{
// 		return -1;
// 	}
// 
// 	plist_t grandChild4 = plist_dict_get_item(grandChild3, "AssetID");
// 	if (grandChild4 == NULL)
// 	{
// 		return -1;
// 	}
// 
// 	if (plist_get_node_type(grandChild4) != PLIST_STRING)
// 	{
// 		return -1;
// 	}
// 
// 	plist_get_string_val(grandChild4, outVal);
// 
// 	return 0;
// }

int CMobileDeviceWrapper::FromPlist_GetAssetID_Photo(plist_t node)
{
	if (node == NULL)
		return -1;

	plist_t child = plist_dict_get_item(node, "Params");

	if (child == NULL)
		return -1;

	if (plist_get_node_type(child) != PLIST_DICT)
		return -1;

	plist_t grandChild = plist_dict_get_item(child, "AssetManifest");
	if (grandChild == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild) != PLIST_DICT)
		return -1;

	plist_dict_iter iter = NULL;
	plist_t grandChild2 = NULL;
	plist_dict_new_iter(grandChild, &iter);

	char *key = NULL;
	plist_t val = NULL;
	bool bEmpty = true;
	while (iter != NULL)
	{
		key = NULL;
		val = NULL;
		plist_dict_next_item(grandChild, iter, &key, &val);

		if (key == NULL || val == NULL)
			break;
		bEmpty = false;
		if (safe_strcmp(key, "Photo") == 0)
		{
			grandChild2 = val;
			break;
		}
	}

	SAFE_FREE(iter);

	if (grandChild2 == NULL)
	{
		if (!bEmpty)
			return -1;
	}

	if (plist_get_node_type(grandChild2) != PLIST_ARRAY)
		return -1;

	if (plist_array_get_size(grandChild2) == 0)
		return -1;

#if 1
	return 1;
#else
	plist_t grandChild3 = plist_array_get_item(grandChild2, 0);
	if (grandChild3 == NULL)
	{
		return -1;
	}

	plist_t grandChild4 = plist_dict_get_item(grandChild3, "AssetID");
	if (grandChild4 == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild4) != PLIST_STRING)
	{
		return -1;
	}
#endif

	return 0;
}

int CMobileDeviceWrapper::FromPlist_GetAssetID_Media_ForDelete(plist_t node, char **outVal)
{
	if (outVal == NULL)
		return ERR_INVALID_PARAM;

	if (node == NULL)
		return ERR_INVALID_PARAM;

	plist_t child = plist_dict_get_item(node, "Params");

	if (child == NULL)
		return -1;

	if (plist_get_node_type(child) != PLIST_DICT)
		return -1;

	plist_t grandChild = plist_dict_get_item(child, "AssetManifest");
	if (grandChild == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild) != PLIST_DICT)
		return -1;

	plist_dict_iter iter = NULL;
	plist_t grandChild2 = NULL;
	plist_dict_new_iter(grandChild, &iter);

	char *key = NULL;
	plist_t val = NULL;
	while (iter != NULL)
	{
		key = NULL;
		val = NULL;
		plist_dict_next_item(grandChild, iter, &key, &val);

		if (key == NULL || val == NULL)
			break;

		if (safe_strcmp(key, "Media") == 0)
		{
			grandChild2 = val;
			break;
		}
	}
	SAFE_FREE(iter);

	/*grandChild2 = plist_dict_get_item(grandChild, "Media");*/
	if (grandChild2 == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild2) != PLIST_ARRAY)
		return -1;

	if (plist_array_get_size(grandChild2) == 0)
		return -1;

	plist_t grandChild3 = plist_array_get_item(grandChild2, 0);
	if (grandChild3 == NULL)
	{
		return -1;
	}

	plist_t grandChild4 = plist_dict_get_item(grandChild3, "AssetID");
	if (grandChild4 == NULL)
	{
		return -1;
	}

	if (plist_get_node_type(grandChild4) != PLIST_STRING)
	{
		return -1;
	}

	plist_get_string_val(grandChild4, outVal);

	return 0;
}

int CMobileDeviceWrapper::FromPlist_IsSyncFinished(plist_t node)
{
	char *pBuf = NULL;
	COND_RETURN(!node, 0);

	OutPutStringToFile("FromPlist_IsSyncFinished 1");
	plist_t child = plist_dict_get_item(node, "Command");
	if (child == NULL)
		return 0;

	OutPutStringToFile("FromPlist_IsSyncFinished 2");
	if (plist_get_node_type(child) != PLIST_STRING)
	{
		return 0;
	}

	OutPutStringToFile("FromPlist_IsSyncFinished 3");
	plist_get_string_val(child, &pBuf);
	if (safe_strcmp(pBuf, "SyncFinished") == 0)
		return 1;
	else if (safe_strcmp(pBuf, "SyncFailed") == 0)
		return -1;

	return 0;
}

int CMobileDeviceWrapper::FromPlist_IsSigData(plist_t node, int nCount)
{
	plist_t child = NULL;

	child = plist_dict_get_item(node, "Sig");
	if (child == NULL)
		return 0;

	child = plist_dict_get_item(node, "Params");
	plist_t grandChild = plist_dict_get_item(child, "AssetManifest");
	plist_t arrIDs = plist_dict_get_item(grandChild, "Photo");

	if (plist_array_get_size(arrIDs) != nCount)
		return 0;

	return 1;
}

bool CMobileDeviceWrapper::IsAbleToRead()
{
	if ( !Get_AMDeviceCopyValue(NULL, "SerialNumber") )
	{
		if ( g_pDllsWrapper->AMDeviceStartSession(m_Device) )
		{
			g_pDllsWrapper->AMDeviceStopSession(m_Device);
			g_pDllsWrapper->AMDeviceDisconnect(m_Device);

			if ( !g_pDllsWrapper->AMDeviceConnect(m_Device) )
			{
				if ( !g_pDllsWrapper->AMDeviceIsPaired(m_Device) )
					g_pDllsWrapper->AMDevicePair(m_Device);
				if ( !g_pDllsWrapper->AMDeviceValidatePairing(m_Device) )
					return g_pDllsWrapper->AMDeviceStartSession(m_Device) == 0;
			}
		}
		else
			return true;
	}
	else
		return true;

	return false;
}



bool CMobileDeviceWrapper::GetPlistCFString(__CFDictionary *strVal, char *dicTitle, char *cmpContent, int nNode)
{	
	bool bRet = false;
	int i;
	DWORD dwCn;
	DWORD dwType = g_pDllsWrapper->CFGetTypeID(strVal);
	char *strKey = NULL;

	if ( g_pDllsWrapper->CFDictionaryGetTypeID() == dwType )
	{
		dwCn = g_pDllsWrapper->CFDictionaryGetCount(strVal);
		if ( dwCn > 0 )
		{
			DWORD *arrayVal = new DWORD[dwCn];
			__CFStringRef *arrayKey = new __CFStringRef[dwCn];
			g_pDllsWrapper->CFDictionaryGetKeysAndValues((__CFDictionary*)strVal, arrayKey, arrayVal);
			for(i = 0; i < dwCn; i++)
			{
				if ( arrayKey[i] && g_pDllsWrapper->CFGetTypeID(arrayKey[i]) == g_pDllsWrapper->CFStringGetTypeID() )
				{
					//GetPlistCFString((__CFStringRef)arrayVal[i]);
					strKey = getStringFromCFString((__CFDictionary*)arrayKey[i]);	
				}

				unsigned int valType = g_pDllsWrapper->CFGetTypeID((__CFStringRef)arrayVal[i]);

				if ( nNode || _strcmpi(strKey, dicTitle) == 0 )
				{					
					bRet = GetPlistCFString((__CFDictionary* )arrayVal[i], dicTitle, cmpContent, nNode + 1);
					SAFE_FREE(strKey);
					break;
				}

				SAFE_FREE(strKey);
			}
			SAFE_DELETE(arrayVal);
			SAFE_DELETE(arrayKey);
		}
	}
	else if ( g_pDllsWrapper->CFArrayGetTypeID() == dwType )
	{
		dwCn = g_pDllsWrapper->CFArrayGetCount(strVal);

		for(i = 0; i < dwCn; i++)
		{
			__CFDictionary* cfArrayItem = g_pDllsWrapper->CFArrayGetValueAtIndex(strVal, i);
			bRet = GetPlistCFString(cfArrayItem, dicTitle, cmpContent, nNode + 1);	
		}
	}
	else if ( g_pDllsWrapper->CFStringGetTypeID() == dwType )
	{
		strKey = getStringFromCFString(strVal);	
		if ( strKey && _strcmpi(cmpContent, strKey) == 0 )
			return true;

		SAFE_FREE(strKey);
	}
	else if ( g_pDllsWrapper->CFNumberGetTypeID() == dwType )
	{
		dwCn = g_pDllsWrapper->CFNumberGetByteSize(strVal);
		int dwNumType = g_pDllsWrapper->CFNumberGetType(strVal);
		UINT64 dwNum = 0;
		g_pDllsWrapper->CFNumberGetValue(strVal, dwNumType, &dwNum);
		switch (dwNumType)
		{
		case 1:
		case 2:
		case 3:
		case 7:
		case 8:
		case 9:
		case 10:
		case 14:
			break;
		case 4:
		case 11:
			break;
		case 5:
		case 6:
		case 12:
		case 13:

			break;
		}
	}
	else if ( g_pDllsWrapper->CFDateGetTypeID() == dwType )
	{
		double dbBuf = g_pDllsWrapper->CFDateGetAbsoluteTime((__CFString*)strVal);
	}
	else if ( g_pDllsWrapper->CFDataGetTypeID() == dwType )
	{
		DWORD dwlen = g_pDllsWrapper->CFDataGetLength(strVal);

	}
	else if ( g_pDllsWrapper->CFBooleanGetTypeID() == dwType )
	{
		BOOL bResult = g_pDllsWrapper->CFBooleanGetValue(strVal);
	}
	return bRet;
}


bool CMobileDeviceWrapper::iCloudIsUsed(char *dicTitle)
{
	if ( !IsAbleToRead() )
		return true;

	__CFDictionary * strVal = (__CFDictionary*)g_pDllsWrapper->AMDeviceCopyValue(m_Device
		, g_pDllsWrapper->__CFStringMakeConstantString("com.apple.mobile.data_sync")
		, NULL);

	if ( !strVal )	
		return false;
	return GetPlistCFString(strVal, dicTitle, "iCloud");
}

void CMobileDeviceWrapper::AllFindService()
{
	//MessageBoxA(NULL, "Start", "Start", MB_OK);

	//OutPutStringToFile("%d CFDictionaryGetTypeID				", g_pDllsWrapper->CFDictionaryGetTypeID());
	//OutPutStringToFile("%d CFArrayGetTypeID					", g_pDllsWrapper->CFArrayGetTypeID());
	//OutPutStringToFile("%d CFStringGetTypeID					", g_pDllsWrapper->CFStringGetTypeID());
	//OutPutStringToFile("%d CFAllocatorGetTypeID				", g_pDllsWrapper->CFAllocatorGetTypeID());
	//OutPutStringToFile("%d CFAttributedStringGetTypeID			", g_pDllsWrapper->CFAttributedStringGetTypeID());
	//OutPutStringToFile("%d CFBagGetTypeID						", g_pDllsWrapper->CFBagGetTypeID());
	//OutPutStringToFile("%d CFBinaryHeapGetTypeID				", g_pDllsWrapper->CFBinaryHeapGetTypeID());
	//OutPutStringToFile("%d CFBitVectorGetTypeID				", g_pDllsWrapper->CFBitVectorGetTypeID());
	//OutPutStringToFile("%d CFBooleanGetTypeID            	", g_pDllsWrapper->CFBooleanGetTypeID());
	//OutPutStringToFile("%d CFBundleGetTypeID             	", g_pDllsWrapper->CFBundleGetTypeID());
	//OutPutStringToFile("%d CFCalendarGetTypeID           	", g_pDllsWrapper->CFCalendarGetTypeID());
	//OutPutStringToFile("%d CFCharacterSetGetTypeID       	", g_pDllsWrapper->CFCharacterSetGetTypeID());
	//OutPutStringToFile("%d CFDataGetTypeID               	", g_pDllsWrapper->CFDataGetTypeID());
	//OutPutStringToFile("%d CFDateFormatterGetTypeID      	", g_pDllsWrapper->CFDateFormatterGetTypeID());
	//OutPutStringToFile("%d CFDateGetTypeID               	", g_pDllsWrapper->CFDateGetTypeID());
	//OutPutStringToFile("%d CFErrorGetTypeID              	", g_pDllsWrapper->CFErrorGetTypeID());
	//OutPutStringToFile("%d CFLocaleGetTypeID             	", g_pDllsWrapper->CFLocaleGetTypeID());
	//OutPutStringToFile("%d CFMessagePortGetTypeID        	", g_pDllsWrapper->CFMessagePortGetTypeID());
	//OutPutStringToFile("%d CFNotificationCenterGetTypeID 	", g_pDllsWrapper->CFNotificationCenterGetTypeID());
	//OutPutStringToFile("%d CFNullGetTypeID               	", g_pDllsWrapper->CFNullGetTypeID());
	//OutPutStringToFile("%d CFNumberFormatterGetTypeID    	", g_pDllsWrapper->CFNumberFormatterGetTypeID());
	//OutPutStringToFile("%d CFNumberGetTypeID             	", g_pDllsWrapper->CFNumberGetTypeID());
	//OutPutStringToFile("%d CFPlugInGetTypeID             	", g_pDllsWrapper->CFPlugInGetTypeID());
	//OutPutStringToFile("%d CFPlugInInstanceGetTypeID     	", g_pDllsWrapper->CFPlugInInstanceGetTypeID());
	//OutPutStringToFile("%d CFRunArrayGetTypeID           	", g_pDllsWrapper->CFRunArrayGetTypeID());
	//OutPutStringToFile("%d CFRunLoopGetTypeID            	", g_pDllsWrapper->CFRunLoopGetTypeID());
	//OutPutStringToFile("%d CFRunLoopObserverGetTypeID    	", g_pDllsWrapper->CFRunLoopObserverGetTypeID());
	//OutPutStringToFile("%d CFRunLoopSourceGetTypeID      	", g_pDllsWrapper->CFRunLoopSourceGetTypeID());
	//OutPutStringToFile("%d CFRunLoopTimerGetTypeID       	", g_pDllsWrapper->CFRunLoopTimerGetTypeID());
	//OutPutStringToFile("%d CFSetGetTypeID                	", g_pDllsWrapper->CFSetGetTypeID());

	// itunes.dll
	//FindAllDict("com.apple.iTunes");
 //	FindAllDict("com.apple.antiphishing.db");
 //	FindAllDict("com.apple.springboard.wallpaperchanged");
 //	FindAllDict("com.apple.springboard.orientation");
 //	FindAllDict("com.apple.springboard.iconStateChanged");
 //	FindAllDict("com.apple.springboard.iconImageAvailable");
 //	FindAllDict("com.apple.Calendars");
 //	FindAllDict("com.apple.iTunes.ProxyAutoConfigMode");
 //	FindAllDict("com.apple.Contacts");
 //	FindAllDict("com.apple.itunes.cacontext");
 //	FindAllDict("com.apple.CoreMediaItem");
 //	FindAllDict("com.apple.fairplay");
 //	FindAllDict("com.apple.itunes-client.syncCancelRequest");
 //	FindAllDict("com.apple.itunes-client.syncSuspendRequest");
 //	FindAllDict("com.apple.itunes-client.syncResumeRequest");
 //	FindAllDict("com.apple.mobile.lockdown.phone_number_changed");
 //	FindAllDict("com.apple.lockdown.device_name_changed");
 //	FindAllDict("com.apple.mobile.lockdown.disk_usage_changed");
 //	FindAllDict("com.apple.mobile.data_sync.domain_changed");
 //	FindAllDict("com.apple.mobile.backup.domain_changed");
 //	FindAllDict("com.apple.mobile.application_installed");
 //	FindAllDict("com.apple.mobile.application_uninstalled");
 //	FindAllDict("com.apple.itunesstored.application_installed");
 //	FindAllDict("com.apple.purplebuddy.SetupStateChanged");
 //	FindAllDict("com.apple.mobile.iTunes.store");
 //	FindAllDict("com.apple.purplebuddy");
 //	FindAllDict("com.apple.itunes-mobdev.syncWillStart");
 //	FindAllDict("com.apple.itunes.lock_sync");
 //	FindAllDict("com.apple.itunes-mobdev.syncLockRequest");
 //	FindAllDict("com.apple.itunes-mobdev.syncDidStart");
 //	FindAllDict("com.apple.itunes.syncing");
 //	FindAllDict("com.apple.itunes-mobdev.syncFailedToStart");
 //	FindAllDict("com.apple.itunes-mobdev.syncDidFinish");
 //	FindAllDict("com.apple.mobile.iTunes");
 //	FindAllDict("com.apple.iBooks");
 //	FindAllDict("com.apple.podcasts");
 //	FindAllDict("com.apple.itunesu");
 //	FindAllDict("com.apple.Bookmarks");
 //	FindAllDict("com.apple.Notes");
 //	FindAllDict("com.apple.iTunes.logging_queue");
 //	FindAllDict("com.apple.iTunes.Gracenote.plist");
 //	FindAllDict("com.apple.pict");
 //	FindAllDict("com.apple.quicktime-image");
 //	FindAllDict("com.apple.icns");
 //	FindAllDict("com.apple.iAdIDRecords");
 //	FindAllDict("com.apple.iTunesStore.downloadInfo");
 //	FindAllDict("com.apple.dataaccess");
 //	FindAllDict("com.apple.dataaccess.CalDAV");
 //	FindAllDict("com.apple.dataaccess.CardDAV");
 //	FindAllDict("com.apple.dataaccess.EAS");
 //	FindAllDict("com.apple.dataaccess.IMAPNotes");
 //	FindAllDict("com.apple.mobile.iTunes.SQLMusicLibraryPostProcessCommands");
 //	FindAllDict("com.apple.iPhoto.plist");
 //	FindAllDict("com.apple.international");
 //	FindAllDict("com.apple.mobile.user_preferences");
 //	FindAllDict("com.apple.MailAccounts");
 //	FindAllDict("com.apple.mobilesafari");
 //	FindAllDict("com.apple.disk_usage");
 //
 // 	FindAllDict("com.apple.Unknown");
 // 	FindAllDict("com.apple.itunes.network-name");
 // 	FindAllDict("com.apple.itunes.mediakind");
 //	FindAllDict("com.apple.mobile.wireless_lockdown");
 // 	FindAllDict("com.apple.mobile.sync_data_class");
 // 	FindAllDict("com.apple.mobile.data_sync");
 // 	FindAllDict("com.apple.mobile.tethered_sync");
 // 	FindAllDict("com.apple.mobile.restriction");
 // 	FindAllDict("com.apple.mobile.battery");
 // 	FindAllDict("com.apple.mobile.internal");
 // 	FindAllDict("com.apple.Accessibility");
 // 	FindAllDict("com.apple.mobile.notification_proxy");
 // 	FindAllDict("com.apple.afc");
 // 	FindAllDict("com.apple.mobile.installation_proxy");
 // 	FindAllDict("com.apple.springboardservices");
 // 	FindAllDict("com.apple.mobile.integrity_relay");
 // 	FindAllDict("com.apple.fmip");
 // 	FindAllDict("com.apple.mobile.afc");
 // 	FindAllDict("com.apple.fmip");
 // 	FindAllDict("com.apple.sagad");
 // 	FindAllDict("com.apple.jalisco");
 // 	FindAllDict("com.apple.tilt");
 // 	FindAllDict("com.apple.MobileSync");

	//mobiledevice.dll
	//FindAllDict("com.apple.mobile.assertion_agent");
	//FindAllDict("com.apple.mobile.lockdown.request_pair");
	//FindAllDict("com.apple.mobile.lockdown.request_host_buid");
	//FindAllDict("com.apple.mobile.heartbeat");
	//FindAllDict("com.apple.usbmuxd");
	//FindAllDict("com.apple.disk_usage");
	//FindAllDict("com.apple.mobile.wireless_lockdown");
	//FindAllDict("com.apple.MobileDevice.WakeupOperationPrivateMode");
	//FindAllDict("com.apple.iTunes");
	//FindAllDict("com.apple.mobile.lockdown");
	//FindAllDict("com.apple.mobile.insecure_notification_proxy");
	//FindAllDict("com.apple.MobileDevice");
	//FindAllDict("com.apple.mobiledevice");
	//FindAllDict("com.apple.mobile.house_arrest");
	//FindAllDict("com.apple.afc");
	//FindAllDict("com.apple.mobile.installation_proxy");
	//FindAllDict("com.apple.misagent");
	//FindAllDict("com.apple.MobileDevice.MobileRestore");
	//FindAllDict("com.apple.mobiledevice.mobilerestore.client.%d");
	//FindAllDict("com.apple.mobiledevice.restore.events");
	//FindAllDict("com.apple.mobile.restored");
	//FindAllDict("com.apple.MobileSync");
	//FindAllDict("com.apple.DeviceLink");

	FindAllDict("com.apple.push");

	FindAllDict("com.apple.quicktime.description");

	//MessageBoxA(NULL, "End", "End", MB_OK);

}

//com.apple.mobile.lockdown.request_host_buid
//com.apple.mobile.heartbeat
//com.apple.usbmuxd
//com.apple.disk_usage
//com.apple.mobile.wireless_lockdown
//com.apple.MobileDevice.WakeupOperationPrivateMode
//com.apple.iTunes
//com.apple.mobile.lockdown
//com.apple.mobile.insecure_notification_proxy
//com.apple.MobileDevice
//com.apple.mobiledevice
//com.apple.mobile.house_arrest
//com.apple.afc
//com.apple.mobile.installation_proxy
//com.apple.misagent
//com.apple.MobileDevice.MobileRestore
//com.apple.mobiledevice.mobilerestore.client.%d
//com.apple.mobiledevice.restore.events
//com.apple.mobile.restored
//com.apple.MobileSync
//com.apple.DeviceLink
void CMobileDeviceWrapper::FindAllDict(char *strService)
{
	//Sleep(1000);
	__CFDictionary * strVal = (__CFDictionary*)g_pDllsWrapper->AMDeviceCopyValue(m_Device
		, g_pDllsWrapper->__CFStringMakeConstantString(strService)
		, NULL);
	if ( strVal )
		GetAllList(strVal);
}

bool CMobileDeviceWrapper::GetAllList(__CFDictionary *strVal, int nNode)
{	
	bool bRet = false;
	int i;
	DWORD dwCn;
	DWORD dwType = g_pDllsWrapper->CFGetTypeID(strVal);
	char *strKey = NULL;

	if ( g_pDllsWrapper->CFDictionaryGetTypeID() == dwType )
	{
		dwCn = g_pDllsWrapper->CFDictionaryGetCount(strVal);
		if ( dwCn > 0 )
		{
			DWORD *arrayVal = new DWORD[dwCn];
			__CFStringRef *arrayKey = new __CFStringRef[dwCn];
			g_pDllsWrapper->CFDictionaryGetKeysAndValues((__CFDictionary*)strVal, arrayKey, arrayVal);
			for(i = 0; i < dwCn; i++)
			{
				if ( arrayKey[i] && g_pDllsWrapper->CFGetTypeID(arrayKey[i]) == g_pDllsWrapper->CFStringGetTypeID() )
				{
					//GetPlistCFString((__CFStringRef)arrayVal[i]);
					strKey = getStringFromCFString((__CFDictionary*)arrayKey[i]);	
				}

				unsigned int valType = g_pDllsWrapper->CFGetTypeID((__CFStringRef)arrayVal[i]);

				{					
					bRet = GetAllList((__CFDictionary* )arrayVal[i], nNode + 1);
					
					//break;
				}

				SAFE_FREE(strKey);
			}
			SAFE_DELETE(arrayVal);
			SAFE_DELETE(arrayKey);
		}
	}
	else if ( g_pDllsWrapper->CFArrayGetTypeID() == dwType )
	{
		dwCn = g_pDllsWrapper->CFArrayGetCount(strVal);

		for(i = 0; i < dwCn; i++)
		{
			__CFDictionary* cfArrayItem = g_pDllsWrapper->CFArrayGetValueAtIndex(strVal, i);
			bRet = GetAllList(cfArrayItem, nNode + 1);	
		}
	}
	else if ( g_pDllsWrapper->CFBooleanGetTypeID() == dwType )
	{
		bRet = g_pDllsWrapper->CFBooleanGetValue(strVal);
	}
	else if ( g_pDllsWrapper->CFStringGetTypeID() == dwType )
	{
		char *strValue = getStringFromCFString(strVal);
	}
	else if ( g_pDllsWrapper->CFDataGetTypeID() == dwType )
	{
		DWORD dwlen = g_pDllsWrapper->CFDataGetLength(strVal);
		//g_pDllsWrapper->CFDataGetBytePtr(strVal);
	}
	else if ( g_pDllsWrapper->CFNumberGetTypeID() == dwType )
	{
		dwCn = g_pDllsWrapper->CFNumberGetByteSize(strVal);
		int dwNumType = g_pDllsWrapper->CFNumberGetType(strVal);
		UINT64 dwNum = 0;
		g_pDllsWrapper->CFNumberGetValue(strVal, dwNumType, &dwNum);

		switch (dwNumType)
		{
		case 1:
		case 2:
		case 3:
		case 7:
		case 8:
		case 9:
		case 10:
		case 14:
			break;
		case 4:
		case 11:
			break;
		case 5:
		case 6:
		case 12:
		case 13:

			break;
		}
	}
	else 
	{
		bRet = false;
	}
	return bRet;
}

bool CMobileDeviceWrapper::ResetTetheredSync(char *subTitle)
{
	if ( !IsAbleToRead() )
		return false;

	__CFString *cfStrConst = g_pDllsWrapper->__CFStringMakeConstantString("com.apple.mobile.tethered_sync");
	__CFString *cfStrSubTitle = g_pDllsWrapper->__CFStringMakeConstantString(subTitle);
	__CFDictionary * cfStrMainVal = (__CFDictionary * )g_pDllsWrapper->AMDeviceCopyValue(m_Device
		, cfStrConst
		, cfStrSubTitle);
	
	__CFDictionary* pDic = NULL;
	if ( !cfStrMainVal 
		|| g_pDllsWrapper->CFGetTypeID(cfStrMainVal) != g_pDllsWrapper->CFDictionaryGetTypeID() 
		|| !(pDic = g_pDllsWrapper->CFDictionaryCreateMutableCopy(0, 0, cfStrMainVal)) )
		return false;

	__CFDictionary* cfStrDisable = (__CFDictionary*)g_pDllsWrapper->__CFStringMakeConstantString("DisableTethered");
	__CFDictionary* cfStrTethread = (__CFDictionary*)g_pDllsWrapper->CFDictionaryGetValue(pDic, cfStrDisable);

	if ( !cfStrTethread )	return false;

	UINT64 dwVal = 0;

	if ( (g_pDllsWrapper->CFGetTypeID(cfStrTethread) == g_pDllsWrapper->CFNumberGetTypeID() 
		&& 	g_pDllsWrapper->CFNumberGetValue(cfStrTethread
		, g_pDllsWrapper->CFNumberGetType(cfStrTethread)
		, &dwVal), dwVal == 1 )
		||
		( (g_pDllsWrapper->CFGetTypeID(cfStrTethread) == g_pDllsWrapper->CFBooleanGetTypeID() 
		&&  g_pDllsWrapper->CFBooleanGetValue(cfStrTethread)) )
		)
	{		
		g_pDllsWrapper->CFDictionarySetValue(pDic
			, cfStrDisable
			//, (void*)g_pDllsWrapper->kCFBooleanTrue);
			, (void*)g_pDllsWrapper->kCFBooleanFalse);
		
		if ( kAMDSuccess == g_pDllsWrapper->AMDeviceSetValue(m_Device
			, cfStrConst
			, cfStrSubTitle
			, pDic ) )
		{
			Sleep(500);
			return true;
		}
	}
	return false;
}

int CMobileDeviceWrapper::LoadCameraData()
{
	WCHAR wstr[MAX_STR];
	char dbName[MAX_FNAME], path[MAX_FNAME], itemtime[MAX_TIMELEN] = {0};
	char *temp, *directory, *fileName, ext[16] = {0}, sizeitem[128] = {0};
	int i, length, retcode;
	__int64 modifiedTime;
	unsigned __int64 fileSize;
	sqlite3* photoDb;
	sqlite3_stmt* stmt;
	char *photodb = "\\Photos.sqlite";

	OutPutStringToFile("LoadCamera 1");
	ReadPhotoDBtoTemDir();

	SAFE_DELETE(cameras);
	cameras = new CameraData();

	OutPutStringToFile("LoadCamera 2");

	photoDb = NULL;

	_snprintf(dbName, sizeof(dbName), "%s%s", eliminateNull(m_ExtractRandomFolderPath), photodb);

	OutPutStringToFile("LoadCamera 3");
	retcode = g_pDllsWrapper->sqlite3_open(dbName, &photoDb);
	if (retcode != SQLITE_OK)
	{
		stmt = 0;
		photoDb = 0;
		g_pDllsWrapper->sqlite3_close(photoDb);
		//QMessageBox::information(this,"Warning","Cannot open the database.");

		return ERR_SQL_OPEN;
	}

	OutPutStringToFile("LoadCamera 4");
	if ( SQLITE_OK == ( retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,"SELECT A.ZDIRECTORY,A.ZFILENAME FROM ZGENERICASSET AS A,Z_PRIMARYKEY AS B WHERE A.Z_ENT=B.Z_ENT AND B.Z_NAME='Asset' ",-1,&stmt,0) ))
	{
		OutPutStringToFile("LoadCamera 5");
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			CameraEntity *cameraFile = new CameraEntity();
			directory = (char*) g_pDllsWrapper->sqlite3_column_text(stmt, 0);

			if (!directory || strncmp(directory, "DCIM", 4) != 0)
				continue;
			fileName = (char*) g_pDllsWrapper->sqlite3_column_text(stmt, 1);

			cameraFile->setFileName(fileName);
			//m_allFileNames.push_back( wcsdup((wchar_t*)get_Unic_from_utf8((const char*)fileName)) );

			if (fileName)
				_snprintf(path, sizeof(path), "%s/%s", directory, fileName);
			getFileExtension(fileName, ext, sizeof(ext));

			if(stricmp(ext,"jpg") == 0 || stricmp(ext, "jpeg")==0)
				strcpy_s(ext, "JPEG Image");
			else if(stricmp(ext,"gif")==0)
				strcpy_s(ext, "GIF Image");
			else if(stricmp(ext,"png")==0)
				strcpy_s(ext, "PNG Image");
			else if(stricmp(ext,"bmp")==0)
				strcpy_s(ext, "BITMAP Image");
			else if(stricmp(ext,"mov") == 0) //temp JUJ
			{
				//continue;
				strcpy_s(ext, "Movie");
			}
			else
				strcpy_s(ext, "Image");

			modifiedTime = getRemoteModificationTime(path);
			getFormattedDate(modifiedTime, false, "%Y/%m/%d", itemtime, sizeof(itemtime));
			fileSize = getRemoteSize(path);
			convertBytesToHumanReadable(fileSize, sizeitem, sizeof(sizeitem));

			cameraFile->setFileName(fileName);
			cameraFile->setFullPath(path);
			cameraFile->setExtStr(ext);
			cameraFile->setSize(sizeitem);
			cameraFile->setTime(itemtime);
			//rowInfo = new CAMERA_INFO_ROW();
			//rowInfo->filename = _strdup(fileName);
			//rowInfo->directory = _strdup(directory);
			//rowInfo->extStr = _strdup(ext);
			//rowInfo->strSize = _strdup(sizeitem);
			//rowInfo->strTime = _strdup(itemtime);

			cameras->AddEntity(cameraFile);
			//m_pRowsInfo.push_back(rowInfo);
		}
		OutPutStringToFile("LoadCamera 6");
		SAFE_sqlite_finalize(stmt);
	}

	g_pDllsWrapper->sqlite3_close(photoDb);
}

//#define TEST_ITOOLS_APP
//#define LIMITE_ONEINPUESIZE		10485760 // 10MB
//#define LIMITE_ONEINPUESIZE		20971520 // 20MB
#define LIMITE_ONEINPUESIZE		41943040 // 40MB
//#define LIMITE_ONEINPUESIZE		0 // 20MB

#define LIMIT_RELEAT_NUM		100

int	CMobileDeviceWrapper::AddCameraRollItems(std::vector<char *> &itemNames, CAMERA_HEADER *camHeader, FILE *fp)
//int	CMobileDeviceWrapper::AddCameraRollItems(int nPhotos, char **itemNames, CAMERA_HEADER *camHeader, FILE *fp )
{
	m_rjwTest = 0;
	char strUtf8[MAX_STR];
	int nRet = ERR_OK;
	plist_t plistFile = NULL;
	int iItems = 0;
	char *pContent = NULL;
	HSOCKET hSock = NULL;

	AFCConnectionRef haConnect = NULL;
	AFCFileRef refFile = NULL;
	BOOL bExistMA = FALSE;
	bool bErrorPlist = false;

	int szOneInputFiles = 0;
	int nOneInputFiles = 0;

	int szCurrentPhoto = 0;
	bool	bInstall = false;

	
	int nAdds;
	if ( !camHeader )
		nAdds = itemNames.size();
	else
		nAdds = camHeader->numfiles;

	if ( !nAdds )
		return false;

	for (;;)	// Check if app exist and is running 
	{
		COND_FAIL_GOTO_(IsExistMobileApp(&bExistMA, &hSock, MOBILE_APP_BUNDLEID), LOC_COMMON_END);

		while (!bExistMA )
		{
			if ( MessageBoxA(NULL, "To add camera roll, Mobile App \'PcComm\' must be run.\nWould you install \'PcComm\' on your iphone?", 
				"Notice.", MB_YESNO) != IDYES )
				return ERR_USERNOTALLOW;

			char fullPathApp[MAX_STR];
			sprintf(fullPathApp, "%s%s", get_utf8_from_unic(GetMainModuleDirPath(), strUtf8) ? strUtf8 : "", MOBILE_APP_NAME);
			if ( InstallApp(fullPathApp) )
			{
				TRACE(traceAppMsg, 0, "RJW Failed to install this application. Your machine is too old for this app.\n");
				goto LOC_COMMON_END;
			}
			
			COND_FAIL_GOTO_(IsExistMobileApp(&bExistMA, &hSock, MOBILE_APP_BUNDLEID), LOC_COMMON_END);
			bInstall = true;
		}

		COND_FAIL_GOTO(g_pDllsWrapper->AFCConnectionOpen((void*)hSock, 0, &haConnect), ERR_AFC_CONNECT, LOC_COMMON_END);
	
#ifdef TEST_ITOOLS_APP
		nRet = g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/PhotoSyncReady.plist", 1, &refFile);
#else
		nRet = g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/CameraSyncReady.plist", 1, &refFile);
#endif
		g_pDllsWrapper->AFCFileRefClose(haConnect, refFile);


		if ( ERR_OK == nRet ) // If file exist ( App is running )
		{ 
			Sleep(1000);
			break;
		}

		g_pDllsWrapper->AFCConnectionClose(haConnect);
		haConnect = NULL;

		closesocket(hSock);
		hSock = NULL;

		//closesocket(hSock);

		if ( MessageBoxA(NULL, "To add camera roll, Mobile App \'PcComm\' must be run.\nWould you run \'PcComm\' on your iphone?", 
			"Notice.", MB_YESNO) != IDYES )
		{
			nRet = ERR_USERNOTALLOW;
			goto LOC_COMMON_END;
		}
	} 

	OutPutStringToFile("AddCameraRollItems 1");

	AFCDirectoryRef dirPhotoSync = NULL;
#ifdef TEST_ITOOLS_APP
	if ( g_pDllsWrapper->AFCDirectoryOpen(haConnect, "/Documents/PhotoSync", &dirPhotoSync) )
#else
	if ( g_pDllsWrapper->AFCDirectoryOpen(haConnect, "/Documents/CameraSync", &dirPhotoSync) )
#endif
	{
#ifdef TEST_ITOOLS_APP
		COND_FAIL_GOTO(g_pDllsWrapper->AFCDirectoryCreate(haConnect, "/Documents/PhotoSync"), ERR_AFC_CONNECT, LOC_COMMON_END);
#else
		COND_FAIL_GOTO(g_pDllsWrapper->AFCDirectoryCreate(haConnect, "/Documents/CameraSync"), ERR_AFC_CONNECT, LOC_COMMON_END);
#endif
	}
	else
		g_pDllsWrapper->AFCDirectoryClose(haConnect, dirPhotoSync);

	OutPutStringToFile("AddCameraRollItems 2");

	g_pDllsWrapper->AFCRemovePath(haConnect, "/Documents/CameraSync.plist");

	szOneInputFiles = camHeader ? camHeader->camfiles[0].sizephoto : get_filesize(itemNames[iItems]);

	//if ( bInstall )
	//{
	//	if ( g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/CameraSyncReady.plist", 1, &refFile) && !bInstall ) // if fail to open CameraSyncReady.plist, app is not running
	//	{

	//	}
	//}

	for ( ; iItems < nAdds; iItems++ )
	{
		char strDevPath[MAX_STR];
		char itemName[MAX_STR];

		CAMERA_FILE_HEADER *camFile = camHeader ? &camHeader->camfiles[iItems] : NULL;

		char *posExt = camHeader ? camHeader->camfiles[iItems].type : GetFileExtPos(itemNames[iItems]);

		if ( stricmp(posExt, "mov") == 0 )
			safe_strcpy(posExt, MakeUpper(posExt));
		else
			safe_strcpy(posExt, MakeLower(posExt));


		OutPutStringToFile("AddCameraRollItems 3");
		if ( camHeader )
		{
			char szString[MAX_PATH];
			sprintf_s(szString, "Now restored camera files %d/%d", iItems + 1, nAdds);
			PrintStatusString(szString);
		}

		if ( !camHeader )
			sprintf(itemName, "%s", GetFileNamePos(itemNames[iItems]));
		else
			sprintf(itemName, "restore%d.%s", iItems, posExt);

#ifdef TEST_ITOOLS_APP
		sprintf(strDevPath, "/Documents/PhotoSync/%s", GetFileNamePos(itemNames[iItems]));
#else
		sprintf(strDevPath, "/Documents/CameraSync/%s", itemName);
#endif
		
		OutPutStringToFile("AddCameraRollItems 4");

		// write camera file to /Documents/CameraSync/
		if ( !camHeader )
		{
			nRet = WriteToDevice(haConnect, itemNames[iItems], strDevPath);
			COND_FAIL_GOTO(!nRet, ERR_AFC_CONNECT, LOC_COMMON_END);
		}
		else
		{
			COND_FAIL_GOTO(!WriteFileToDevice(haConnect, fp, camFile->offset, camFile->sizephoto, strDevPath), ERR_AFC_CONNECT, LOC_COMMON_END);
			
		}

		nOneInputFiles++;

		if ( !bInstall && iItems < nAdds - 1 ) // if not last file
		{
			if ( !camHeader )
				szCurrentPhoto = get_filesize(itemNames[iItems + 1]);	// size of next file

			szOneInputFiles += (camHeader ? camHeader->camfiles[iItems + 1].sizephoto : szCurrentPhoto);	// size of total adding files including next file

			if ( szOneInputFiles < LIMITE_ONEINPUESIZE )	//
			{
				Sleep(20);
				continue;
			}

			szOneInputFiles = (camHeader ? camHeader->camfiles[iItems + 1].sizephoto : szCurrentPhoto);
		}
		//MessageBoxA(NULL, "aaaa", "bbb", MB_OK);

		plist_safe_free(plistFile);
		MakePlist_AddFileIndexCamera(iItems + 1 - (nOneInputFiles - 1), nAdds, nOneInputFiles, &plistFile);
//		MakePlist_AddFileIndexCamera(iItems + 1, nOneInputFiles, nAdds, &plistFile);
		nOneInputFiles = 0;

		OutPutStringToFile("AddCameraRollItems 5");
		uint32_t fSize = 0;
		plist_to_xml(plistFile, &pContent, &fSize);
		SetFP( "c:\\temp1\\aaa.plist", pContent, fSize);
		//plist_to_file(plistFile, "c:\\temp1\\aaa.plist");
		COND_FAIL_GOTO(!WriteContentToDeviceFile(haConnect, pContent, fSize, "/Documents/CameraSync.plist"), ERR_AFC_CONNECT, LOC_COMMON_END);	// give writing command through creating CameraSync.plist file
		SAFE_FREE(pContent);

		if ( bInstall && iItems == 0 )
		{
			Sleep(1500);
			int nCommun = 0;
			for(; ; nCommun++ )
			{
				if ( g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/CameraSyncReady.plist", 1, &refFile) ) // if fail to open CameraSyncReady.plist, app is not running
				{
					Sleep(100);
				}
				else
					break;
			}
			if ( nCommun > 0 )
			{
				bInstall = false;
				iItems = -1;
				continue;
			}
		}


		int iRepeat = 0;
		int nLimitRepeat = 100;
		for (; iRepeat < nLimitRepeat; iRepeat++ )
		{
			OutPutStringToFile("AddCameraRollItems 7");
#ifdef TEST_ITOOLS_APP
			if ( g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/PhotoSyncReady.plist", 1, &refFile) )
#else
			if ( g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/CameraSyncReady.plist", 1, &refFile) ) // if fail to open CameraSyncReady.plist, app is not running
#endif
			{	
				bErrorPlist = true;
				break;
			}

			g_pDllsWrapper->AFCFileRefClose(haConnect, refFile);
#ifdef TEST_ITOOLS_APP
			if ( !g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/PhotoSyncError.plist", 1, &refFile) )
#else
			if ( !g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/CameraSyncError.plist", 1, &refFile) )  // if exist CameraSyncError.plist, raise error
#endif
			{
				g_pDllsWrapper->AFCFileRefClose(haConnect, refFile);
				bErrorPlist = true;
				break;
			}
			OutPutStringToFile("AddCameraRollItems 6");

#ifdef TEST_ITOOLS_APP
			if ( g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/PhotoSync.plist", 1, &refFile) )
#else
			if ( g_pDllsWrapper->AFCFileRefOpen(haConnect, "/Documents/CameraSync.plist", 1, &refFile) )	// if not exist CameraSync.plist, adding camera finished 
#endif
			{	// when add an image to camera, mobile app delete this file
				//bInstall = false;
				break;
			}
			g_pDllsWrapper->AFCFileRefClose(haConnect, refFile);


			Sleep(500);
		}

		//if ( iRepeat >= nLimitRepeat )
		//	bErrorPlist = true;

		if ( bErrorPlist )
		{
			nRet = ERR_MOBILEAPP_STATE;
			break;
		}
	}
LOC_COMMON_END:	
	OutPutStringToFile("AddCameraRollItems 8");
	m_rjwTest = -1;
	SAFE_FREE(pContent);
	plist_safe_free(plistFile);

	if ( haConnect )
		g_pDllsWrapper->AFCConnectionClose(haConnect);

	if ( hSock )
		closesocket(hSock);

	return nRet;
}

int		CMobileDeviceWrapper::IsExistMobileApp(BOOL* bExistApp, HSOCKET *hSockApp, char *bundleID)
{
	m_rjwTest = 0;
	int nRet = ERR_OK;
	HSOCKET hSock = StartServices(SYNC_SERVICE_APP, NULL);
	COND_FAIL_GOTO(!hSock, ERR_START_SERVICE, LOC_COMMON_END);

	plist_t pSend = NULL;
	plist_t pRecv = NULL;
	pSend = plist_new_dict();
	plist_dict_insert_item(pSend, "Command", plist_new_string("VendDocuments"));
#ifdef TEST_ITOOLS_APP
	plist_dict_insert_item(pSend, "Identifier", plist_new_string("cn.itools.itools"));
#else
	plist_dict_insert_item(pSend, "Identifier", plist_new_string(bundleID));
#endif

	COND_FAIL_GOTO_(SendMsgMobile(hSock, pSend, true), LOC_COMMON_END);
	COND_FAIL_GOTO_(RecvMsgMobile(hSock, &pRecv, true), LOC_COMMON_END);

	char *strStatus = NULL;
	plist_t pResult = plist_dict_get_item(pRecv, "Status");
	COND_FAIL_GOTO(!pResult, ERR_OK, LOC_COMMON_END);
	plist_get_string_val(pResult, &strStatus);
	if ( strStatus && strcmp(strStatus, "Complete") == 0 )
	{
		*bExistApp = TRUE;
	}

LOC_COMMON_END:	
	m_rjwTest = -1;
	if ( *bExistApp == FALSE )
	{
 		if ( hSock )
 			closesocket(hSock);
	}
	else
		*hSockApp = hSock;

	SAFE_FREE(strStatus);
	plist_safe_free(pSend);
	plist_safe_free(pRecv);

	return nRet;
}

int		CMobileDeviceWrapper::SendVendDocToMA(HSOCKET hSock, BOOL* bStatusRunning)
{
	int nRet = ERR_OK;

	*bStatusRunning = FALSE;
	plist_t pSend = NULL;
	plist_t pRecv = NULL;
	pSend = plist_new_dict();
	plist_dict_insert_item(pSend, "Command", plist_new_string("VendDocuments"));

	//plist_dict_insert_item(pSend, "Identifier", plist_new_string("cn.itools.itools"));
	plist_dict_insert_item(pSend, "Identifier", plist_new_string(MOBILE_APP_BUNDLEID));

	COND_FAIL_GOTO_(SendMsgMobile(hSock, pSend, true), LOC_COMMON_END);
	COND_FAIL_GOTO_(RecvMsgMobile(hSock, &pRecv, true), LOC_COMMON_END);

	char *strStatus = NULL;
	plist_t pResult = plist_dict_get_item(pRecv, "Status");
	COND_FAIL_GOTO(!pResult, ERR_OK, LOC_COMMON_END);
	plist_get_string_val(pResult, &strStatus);
	if ( strStatus && strcmp(strStatus, "Complete") == 0 )
	{
		*bStatusRunning = TRUE;
	}

LOC_COMMON_END:	
	SAFE_FREE(strStatus);
	plist_safe_free(pSend);
	plist_safe_free(pRecv);
	return nRet;
}

bool	CMobileDeviceWrapper::DeleteCameraRollItems(std::vector<wchar_t *> &itemNames)
{
	OSVERSIONINFOEX osvi;
	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));

	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
	GetVersionEx((OSVERSIONINFO*) &osvi);
	m_bDeleteCamera = true;

	if ( osvi.dwMajorVersion < 6)
	{
		if ( DELTE_CAMERA_ROLL_XP(itemNames, cameras) )
		{
			m_bDeleteCamera = false;
			return false;
		}
	}
	else
	{
		if ( DELTE_CAMERA_ROLL_WIN78(itemNames, getDeviceSerial()))
		{
			m_bDeleteCamera = false;
			return false;
		}
	}


	return true;
/*	AFCFileRef ref = 0;
	char firstfilepath[MAX_PATH];

	if ( itemNames.size()<= 0)
		return false;

	if ( !g_pDllsWrapper->Load_IXKCRDll() )
		return false;
	
	void * xkcr = g_pDllsWrapper->CreateIXKCR();
	sprintf((char*)firstfilepath,"/DCIM/100APPLE/%s", get_utf8_from_unic(itemNames[0]));

	if ( g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, firstfilepath, 1, &ref) )
	{
		return false;
	}

	CFIndex fIndex = 0;
	GetDeviceFileSize(ref, &fIndex);
	g_pDllsWrapper->AFCFileRefClose(m_AfcConnection, ref);
	WCHAR * name = itemNames[0];

	DWORD lo = *(DWORD*)&fIndex;
	DWORD hi = *(DWORD*)(DWORD(&fIndex)+4);
	DWORD retval;
	XKCR_FindDeviceByFilename_Func XKCR_FindDeviceByFilename = *(XKCR_FindDeviceByFilename_Func*)(*(DWORD*)xkcr);
	_asm{
		mov ebx, hi
		push ebx
		mov ebx, lo
		push ebx
		mov ebx, name
		push ebx
		mov ecx, xkcr
		call XKCR_FindDeviceByFilename
		mov retval, eax
	}
 	if (!retval)
 		return false;

	bool ret = true;
	XKCR_DeleteFile_Func XKCR_DeleteFile = *(XKCR_DeleteFile_Func*)(*((DWORD*)xkcr)+4);
	for ( int i = 0; i < itemNames.size(); i++ )
	{
// 		if ( !XKCR_DeleteFile(itemNames[i]) )
// 			return false;
		name = itemNames[i];
		_asm{
			mov ebx, name
			push ebx
			mov ecx, xkcr
			call XKCR_DeleteFile
			mov retval, eax
		}
		if (!retval){
			ret = false;
			break;
		}
	}
	

	XKCR_Close_Func XKCR_Close = *(XKCR_Close_Func*)(*((DWORD*)xkcr)+8);
	_asm{
			mov ecx, xkcr
			call XKCR_Close
			mov retval, eax
	}
	return ret;
	*/
}

bool CMobileDeviceWrapper::ExportCameraRollItems(std::vector<char *> itemNames, char *savePath)
{
	for (int i = 0; i < (int)itemNames.size(); i ++)
	{
		char *srcfile = NULL;
		char dstfile[MAX_PATH];

		if ( !(srcfile = cameras->GetFullPath(itemNames[i])) )
			continue;
				
		sprintf(dstfile, "%s/%s", savePath, itemNames[i]);
		if ( !ReadToDestPathFromDevice(srcfile, dstfile) )
			return false;
	}

	return true;
}

void CMobileDeviceWrapper::PrintStatusString(char *sz)
{
	if ( sz == NULL )
	{

	}
	static char newMsg[MAX_STR] = "";
	static char oldMsg[MAX_STR] = "";

	if ( !*m_pSzStatus )
	{
		*m_pSzStatus = newMsg;
	}

	if ( *m_pSzStatus == newMsg )
	{
		strcpy_s(oldMsg, sizeof(oldMsg), sz);
		*m_pSzStatus = oldMsg;
	}
	else
	{
		strcpy_s(newMsg, sizeof(newMsg), sz);
		*m_pSzStatus = newMsg;
	}
	//EnterCriticalSection(m_pCsStatus);
	//wcscpy(m_pSzStatus, sz);
	//LeaveCriticalSection(m_pCsStatus);
}

bool CMobileDeviceWrapper::hasEnoughSize(int64_t size)
{
	uint64_t curFreeSpace = getFSFreeBytes();
	if (curFreeSpace < MIN_DATA_FREE_SPACE || size > curFreeSpace - MIN_DATA_FREE_SPACE)
	{
		return false;
	}

	return true;
}

int CMobileDeviceWrapper::SockThreadFunc(HSOCKET hSock, bool bigEndian)
{
	int nRet = ERR_OK;
	plist_t pRecvList = NULL;

	ClearRecvPlist();

	for(;;)
	{
		m_stateRecv = RecvMsgMobile(hSock, &pRecvList, bigEndian);
		if ( m_stateRecv == ERR_OK )
		{
			EnterCriticalSection(&m_csSock);
			m_arrayPlistRecv->push_back(pRecvList);
			LeaveCriticalSection(&m_csSock);
		}
		else
		{
			m_hThread = NULL;
			break;
		}
	}
	
	return 0;
}

int	CMobileDeviceWrapper::KillSockThread()
{
	if ( m_hThread )
	{
		DWORD dwExitCode = 0;
		GetExitCodeThread(m_hThread, &dwExitCode);
		TerminateThread(m_hThread, dwExitCode);

		if ( m_csSock.RecursionCount > 0 )
		{
			LeaveCriticalSection(&m_csSock);
		}
		m_hThread = NULL;
	}

	ClearRecvPlist();

	return 0;
}

int CMobileDeviceWrapper::GetFirstRecvMsg(plist_t *plist)
{
	int nTimes = 0;
	EnterCriticalSection(&m_csSock);
	while (m_arrayPlistRecv->size() == 0 )
	{
		LeaveCriticalSection(&m_csSock);
		if ( nTimes > 20000 )
		{
			return ERR_INVALID_SOCKET;
		}
		Sleep(5);
		nTimes++;
		EnterCriticalSection(&m_csSock);
	}	

	*plist = m_arrayPlistRecv->at(0);
	m_arrayPlistRecv->erase(m_arrayPlistRecv->begin());

	LeaveCriticalSection(&m_csSock);

	if ( *plist && IsIdleExit(*plist) )
	{
		return ERR_INVALID_IDLEEXIT;
	}

	return m_stateRecv;
}

void CMobileDeviceWrapper::ClearRecvPlist()
{
	int i;
	int nSize = m_arrayPlistRecv->size();
	for(i = 0; i < nSize; i++)
	{
		plist_safe_free(m_arrayPlistRecv->at(i));
	}
	m_arrayPlistRecv->clear();
}


void CMobileDeviceWrapper::GetLoadStatus(WORKINGINFO *status)
{
	*status = m_StatusWorking;
}

int CMobileDeviceWrapper::ReadCountsFromDevice(TOTALCOUNTSINFO *countsInfo)
{	
	loadUserData();
	GetCountSms(&countsInfo->nSms);
	GetCountContact(&countsInfo->nContacts);
	
	GetCountNotes(&countsInfo->nNotes);
	//ReadSqlDB();
	LoadMediaData();
	//ReadToDestPathFromDevice
	countsInfo->nMusics=musics->getCount();
	countsInfo->nVideos=videos->getCount();
	//GetCountMedia(&countsInfo->nMusics, &countsInfo->nVideos);
	
	/*
	char filePath[MAX_FNAME];
	int nRnd = rand() * 3 + GetTickCount() * 7;
	//_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	OutPutStringToFile("ReadPhotoDBtoTemDir 1");
	//sprintf_s(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	sprintf(m_ExtractRandomFolderPath, "%s\\%d", m_ExtractFolderPath, nRnd);//rjws
	CreateDirectoryA(m_ExtractRandomFolderPath, NULL);
	OutPutStringToFile("ReadPhotoDBtoTemDir 2");
	sprintf_s(filePath, sizeof(filePath), "%s\\call_history.db", m_ExtractRandomFolderPath);
	ReadToDestPathFromDevice("/private/var/root/Wireless/Library/CallHistory/call_history.db", filePath);
	
	
	FILE *fp = utf8_fopen("d:\\call_history.db", "wb");
	COND_RETURN ( !fp, false );
	ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};
	AFCFileRef ref = 0;
	//COND_RETURN_ERRCODE(!fp, ERR_INVALID_PARAM);
	
	AFCConnectionRef refConn=NULL;
	if ( !refConn )
		refConn = m_AfcConnection;
	AFCDirectoryRef dir1 = NULL;
	g_pDllsWrapper->AFCDirectoryOpen(refConn, "/var/mobile/Library", &dir1);
	if ( dir1 )
	{
		TRACE(traceAppMsg, 0, "RJW asd fsdf\n");
	}
	if ( g_pDllsWrapper->AFCFileRefOpen( refConn, "SMS/sms.db", 3, &ref) )
	{
		goto aa;
	}

	CFIndex fIndex = 0;
	if ( retCode.afcError = GetDeviceFileSize(ref, &fIndex, refConn) )
	{
		retCode.mainError = ERR_DEVIO;
		g_pDllsWrapper->AFCFileRefClose(refConn, ref);
		goto aa;
	}

	UInt32 nCount = DetermineSizeOnePacket(fIndex);
	char *aContent = NULL;
	aContent = (char*)malloc((size_t)(nCount + 1));

	CFIndex nReadSize = 0;

	while(nReadSize < fIndex)
	{
		if ( retCode.afcError = g_pDllsWrapper->AFCFileRefRead(refConn, ref, aContent, &nCount) )
			break;

		if ( fwrite(aContent, 1, nCount, fp) < nCount )
		{
			retCode.mainError = ERR_LOW_DISKSPACE;
			g_pDllsWrapper->AFCFileRefClose(refConn, ref);
			SAFE_FREE(aContent);
			goto aa;
		}
		nReadSize += (CFIndex)nCount;	

		if ( !nCount )	break;
	}

	SAFE_FREE(aContent);

	if ( nReadSize != fIndex )
	{
		goto aa;
	}

	retCode.afcError = g_pDllsWrapper->AFCFileRefClose(refConn, ref);
aa:
	SAFE_FCLOSE(fp);
	/*
	AFCConnectionRef ref1 = NULL;
	//HSOCKET hSock1 = StartServices("com.apple.afc2", NULL);
	g_pDllsWrapper->AFCConnectionOpen((void*)hSock, 0, &ref1);
	AFCFileRef ref2 = NULL;

	AFCDirectoryRef dir1 = NULL;
	g_pDllsWrapper->AFCDirectoryOpen(ref1, "/", &dir1);
	if ( dir1 )
	{
		TRACE(traceAppMsg, 0, "RJW asd fsdf\n");
	}
	AFCFileRef fref1 = NULL;
	nRet = g_pDllsWrapper->AFCFileRefOpen(m_AfcConnection, "/var/wireless/Library/CallHistory/call_history.db", 1, &fref1);
	if ( ref1 )
	{
		TRACE(traceAppMsg, 0, "RJW asd fsdf\n");
	}
	*/
	//var/mobile/Library/AddressBook/AddressBook.sqlitedb
	//ReadPhotoDBtoTemDir();
	LoadPhotoData();
	countsInfo->nPhotos=photos->getCount();
	//LoadMediaData()
//	GetCountCamera(&countsInfo->nVideos, &countsInfo->nPhotos);
//	GetCountPhoto(&countsInfo->nPhotos);
	LoadAppData();
	//LoadAppList();
	countsInfo->nApps=apps->getCount();
	//GetCountApps(&countsInfo->nApps);
	return ERR_OK;
}

int CMobileDeviceWrapper::GetCountSms(int *nSms)
{
	int i = 0, retcode, is_sent = 0;
	*nSms = 0;

	sqlite3* myDb = NULL;
	sqlite3_stmt* stmt = 0;

	char mediadbName[MAX_FNAME], contactdbName[MAX_FNAME];

	std::string strContactName, strContactPhonenum, strPhonenum, strDate, strContent, strTmp;
	char *rowid = NULL, *text = NULL, *subject = NULL, *country = NULL, *phonenum = NULL, *chatid = NULL, *record_id = NULL, tempPhonenum[MAX_STR], sql[1024];

	int filesize = 0;
	double date;
	double date_read;
	double date_delivered;

	// ************* sms.db ************** //
	_snprintf(mediadbName, sizeof(mediadbName), "%s\\sms.db", (m_ExtractRandomFolderPath));
	retcode = g_pDllsWrapper->sqlite3_open(mediadbName, &myDb);
	if (retcode != SQLITE_OK)
	{
		return ERR_SQL_OPEN;
	}

	// ************************************************************ //
	//sorry - had to just disconnect the phone. important phone call. will probably take around 10 minutes.


	retcode = g_pDllsWrapper->sqlite3_prepare(myDb, "SELECT COUNT(*) FROM message", -1, &stmt, 0);
	if (g_pDllsWrapper->sqlite3_step(stmt) != SQLITE_ROW)
		return ERR_SQL_PREPARE;

	*nSms = g_pDllsWrapper->sqlite3_column_int(stmt, 0);

	
	//SAFE_FREE(rowid);
	//SAFE_FREE(text);
	//SAFE_FREE(subject);
	//SAFE_FREE(country);
	//SAFE_FREE(phonenum);
	//SAFE_FREE(chatid);
	//SAFE_FREE(record_id);

	SAFE_sqlite_finalize(stmt);

	g_pDllsWrapper->sqlite3_close(myDb);
	//m_pModel->sort(2, Qt::AscendingOrder);
}


int	CMobileDeviceWrapper::GetCountApps(int *nApps)
{
	int nRet = ERR_OK;
	plist_t pRecv = NULL;
	plist_t pSend = NULL;

	
	AppData *appsFC = new AppData(this);

	if ( !StartServiceInstallation() )	return ERR_START_SERVICE;

// 	if ( !m_hThread )
// 		m_hThread = CreateThread(NULL, 0, InstallationThreadProc, (LPVOID)this, 0, NULL);	

	AppData::MakePlist_AppBrowse(true, &pSend);
	NO_NULL_GOTO_M(SendPlistMsgInstall(pSend), LOC_COMMON_END_M);

	while ( 1 )
	{
		
		NO_NULL_GOTO_M(RecvPlistMsgInstall(&pRecv), LOC_COMMON_END_M);

		appsFC->AddAppFromPlist(pRecv, false);
		*nApps = appsFC->m_nTotalApps;
		break;
		
		if ( nApps == 0 )
			break;
		else if ( nApps < 0 )
			nRet = ERR_INVALID_PACKET;
	}

LOC_COMMON_END_M:
	//KillSockThread();
	FinishServiceInstallation();

	//plist_safe_free(pSend);
	plist_safe_free(pRecv);
	SAFE_DELETE(appsFC);
	//MakePlist_RequestSyncData(


	return nRet;
}

int CMobileDeviceWrapper::ReadFromDevice(WCHAR *sqlDBPath, WCHAR *dataPath)
{
	memset(&m_StatusWorking, 0, sizeof(WORKINGINFO));

	FILE *fExist = NULL;
	if ( !(fExist = _wfopen(sqlDBPath, L"rb")) )
		fExist = _wfopen(sqlDBPath, L"wb");

	if ( fExist )	fclose(fExist);

	sqlite3 *myDb = NULL;	

	if (g_pDllsWrapper->sqlite3_open16(sqlDBPath, &myDb) != SQLITE_OK)
	{
		//return ERR_INVALID;
	}
	else
	{

		if ( m_flagsRead.bContacts || m_flagsRead.bSms )
		{
			loadUserData();
		}

		if ( m_flagsRead.bContacts )
		{
			m_StatusWorking.workID = WCONTACTS;
			m_StatusWorking.percent = 0;
			ReadFromDevice_Contacts(myDb);
			m_StatusWorking.percent = 100;
		}
		if ( m_flagsRead.bSms )
		{
			m_StatusWorking.workID = WSMS;
			m_StatusWorking.percent = 0;
			m_StatusWorking.percent = 10;
			ReadFromDevice_SMS(myDb);
			m_StatusWorking.percent = 100;
		}

		if ( m_flagsRead.bNotes )
		{
			m_StatusWorking.workID = WNOTES;
			m_StatusWorking.percent = 0;
			ReadFromDevice_Notes(myDb);
			m_StatusWorking.percent = 100;
		}
		
		if ( m_flagsRead.bMusics | m_flagsRead.bMovie )
			LoadMediaData(true);
		if ( m_flagsRead.bMovie | m_flagsRead.bPhoto )
		{
			LoadCameraData();
		}

		if ( m_flagsRead.bMusics )
		{
			m_StatusWorking.workID = WMUSICS;
			m_StatusWorking.percent = 0;
			m_StatusWorking.percent = 10;
			ReadFromDevice_Musics(myDb, dataPath);
			m_StatusWorking.percent = 100;
		}

		if ( m_flagsRead.bMovie )
		{
			m_StatusWorking.workID = WMOVIES;
			m_StatusWorking.percent = 0;
// 			LoadMediaData(true);
// 			LoadCameraData();
			m_StatusWorking.percent = 10;
			ReadFromDevice_Movie(myDb, dataPath);
			m_StatusWorking.percent = 100;
		}		

		if ( m_flagsRead.bPhoto )
		{
			m_StatusWorking.workID = WPHOTOS;
			m_StatusWorking.percent = 0;
			LoadPhotoData();
		
			m_StatusWorking.percent = 10;
			ReadFromDevice_Image(myDb, dataPath);
			m_StatusWorking.percent = 100;
		}

		if ( m_flagsRead.bApp )
		{
			m_StatusWorking.workID = WAPPS;
			m_StatusWorking.percent = 0;
			LoadAppData();
			m_StatusWorking.percent = 10;
			ReadFromDevice_App(myDb, dataPath);
			m_StatusWorking.percent = 100;
		}
	}
	g_pDllsWrapper->sqlite3_close(myDb);
	m_StatusWorking.workID = WENDS;
	return ERR_OK;
}

int CMobileDeviceWrapper::LoadToDevice(WCHAR *sqlDBPath)
{
	memset(&m_StatusWorking, 0, sizeof(WORKINGINFO));

	sqlite3 *myDb = NULL;
	if (g_pDllsWrapper->sqlite3_open16(sqlDBPath, &myDb) != SQLITE_OK)
	{
		return ERR_SQL_OPEN;
	}
	else
	{
   		m_StatusWorking.workID = WCONTACTS;
   		m_StatusWorking.percent = 0;
   		LoadToDevice_Contacts(myDb);
   		Sleep(500);
   
   		m_StatusWorking.workID = WNOTES;
   		m_StatusWorking.percent = 0;
   		LoadToDevice_Notes(myDb);
   		m_StatusWorking.percent = 100;
   		Sleep(500);
  
  		m_StatusWorking.workID = WMUSICS;
  		m_StatusWorking.percent = 0;
  		LoadMediaData(true);
  		Sleep(500);
  		m_StatusWorking.percent = 10;
  		LoadToDevice_Musics(myDb);
  		m_StatusWorking.percent = 100;
  		Sleep(500);
 
 		m_StatusWorking.workID = WMOVIES;
 		m_StatusWorking.percent = 0;
//  		LoadMediaData(true);
//  		Sleep(500);
 		
 		LoadToDevice_Videos(myDb);
 		m_StatusWorking.percent = 100;
 		Sleep(500);
 
 		m_StatusWorking.workID = WPHOTOS;
 		m_StatusWorking.percent = 0;
 		//LoadPhotoData();
 		
 		Sleep(1000);
 		LoadToDevice_Photos(myDb);
 		m_StatusWorking.percent = 100;

//		Sleep(100);

		m_StatusWorking.workID = WAPPS;
		m_StatusWorking.percent = 0;
		//LoadPhotoData();
		//m_StatusWorking.percent = 10;
		LoadToDevice_Apps(myDb);
		m_StatusWorking.percent = 100;
	}
	g_pDllsWrapper->sqlite3_close(myDb);
	m_StatusWorking.workID = WENDS;
	return ERR_OK;
}

bool CMobileDeviceWrapper::CheckTableNote(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from note"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE [note] (\
			[_id] INT NOT NULL, \
			[Created] DATETIME, \
			[Modified] DATETIME, \
			[Summary] TEXT, \
			[Title] TEXT, \
			[Body] TEXT, \
			CONSTRAINT [sqlite_autoindex_note_1] PRIMARY KEY ([_id]));"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadFromDevice_Notes(sqlite3 *sqlDB)
{
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;

	if ( !CheckTableNote(sqlDB) )
		return ERR_SQL_OPEN;

	int n_id = 0;
	//get MAX _id------------
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from note"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	//---------

	// Load Notes
	COND_FAIL_GOTO_(nRet = LoadNotesData(), LOC_COMMON_END);

	m_StatusWorking.percent = 10;

	char sqlCommand[MAX_STR];

	// construct sqldatabase
	for ( int i = 0; i < notes->getCount(); i++)
	{
		n_id++;
		NotesDataEntity *noteEntity = notes->m_entities[i];

		char createdTime[MAX_TIMELEN];
		char modifiedTime[MAX_TIMELEN];

		SystemTimeToTextTime(noteEntity->GetDateCreated(), createdTime);
		SystemTimeToTextTime(noteEntity->GetDateModified(), modifiedTime);

		char bufStr1[MAX_STR];
		char bufStr2[MAX_STR];

		sprintf(sqlCommand, "INSERT INTO note(_id, Summary, Title, Body, Created, Modified) \
							VALUES(%d, \'%s\', \'%s\', \'%s\', \'%s\', \'%s\')"
							, n_id
							, ReplaceAstropChar(noteEntity->GetSubject(), bufStr1) //noteEntity->GetSubject()
							, bufStr1	// noteEntity->GetSubject()
							, ReplaceAstropChar(noteEntity->GetContent(), bufStr2) //noteEntity->GetContent()
							, createdTime
							, modifiedTime);

		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)i / notes->getCount()));
	}

LOC_COMMON_END:

	return nRet;
}

bool CMobileDeviceWrapper::CheckTableContacts(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from contact"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE contact (_id INT PRIMARY KEY NOT NULL , Name TEXT, Address TEXT, FacebookId TEXT, Company TEXT, IM TEXT, Nickname TEXT, Website TEXT, Relationship TEXT, DoB TEXT, Birthday TEXT, JobTitle TEXT, Created TEXT, Modified TEXT);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;

	}
		
	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::LoadContactsDataFromUserData(bool bForce)
{
	int nRet = ERR_OK;
	

	char *pBufColumn = NULL;

	char contactdbName[MAX_FNAME];

	if ( bForce )
	{
		loadUserData();
	}

	//strcpy(m_ExtractRandomFolderPath, "g:");
	_snprintf(contactdbName, sizeof(contactdbName), "%s\\AddressBook.sqlitedb", (m_ExtractRandomFolderPath));

	SAFE_DELETE(contacts);
	contacts = new ContactsData;
	contacts->LoadData(contactdbName);

	return nRet;
}

int CMobileDeviceWrapper::ReadFromDevice_Contacts(sqlite3 *sqlDB)
{
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	std::string sqlCommand;
	char strInt[MAX_TIMELEN];

	//loadUserData();

	if ( !CheckTableContacts(sqlDB) )
		return ERR_SQL_OPEN;

	m_rjwTest = 0;

	//COND_FAIL_GOTO_(nRet = LoadContactsData(), LOC_COMMON_END);
	LoadContactsDataFromUserData(false);
	m_rjwTest = -1;

	m_StatusWorking.percent = 10; 

	int n_id = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from contact"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);

	for ( int i = 0; i < contacts->getCount(); i++)
	{
		ContactsContactEntity *contactEntity = contacts->m_pContact->m_contactEntities[i];

		// get _id
		n_id++;
		contactEntity->m_nSqlID = n_id;

		char strBirthday[MAX_TIMELEN];
		char strCreatedTime[MAX_TIMELEN];
		char strModifiedTime[MAX_TIMELEN];
		char strBuf[MAX_STR];

		SystemTimeToTextTime(contactEntity->GetBirthday(), strBirthday);

		SystemTimeToTextTime(contactEntity->GetCreatedTime(), strCreatedTime);
		SystemTimeToTextTime(contactEntity->GetModifiedTime(), strModifiedTime);
		
		sqlCommand = "INSERT INTO contact(_id, Created, Modified";

		if ( VALID_TIME(contactEntity->GetBirthday()) )	sqlCommand += ", Birthday";
		if ( contactEntity->GetFirstName() )	sqlCommand += ", Name";
		if ( contactEntity->GetNickName() )	sqlCommand += ", NickName";
		if ( contactEntity->GetCompanyName() )	sqlCommand += ", Company";
		if ( contactEntity->GetJobTitle() )	sqlCommand += ", JobTitle";
		
		sqlCommand += ") VALUES(";
		sqlCommand += itoa(n_id, strInt, 10);



		sqlCommand += ", \'"; sqlCommand += strCreatedTime;	sqlCommand += "\'";
		sqlCommand += ", \'"; sqlCommand += strModifiedTime;	sqlCommand += "\'";

		if ( VALID_TIME(contactEntity->GetBirthday()) )		{ sqlCommand += ", \'"; sqlCommand += strBirthday;	sqlCommand += "\'"; }
		if ( contactEntity->GetFirstName() )	
		{ 
			sqlCommand += ", \'"; 
			sqlCommand += ReplaceAstropChar(contactEntity->GetFirstName(), strBuf);	
			sqlCommand += "\'"; }
		if ( contactEntity->GetNickName() )	{ sqlCommand += ", \'"; sqlCommand += ReplaceAstropChar(contactEntity->GetNickName(), strBuf);	sqlCommand += "\'"; }
		if ( contactEntity->GetCompanyName() )	{ sqlCommand += ", \'"; sqlCommand += ReplaceAstropChar(contactEntity->GetCompanyName(), strBuf);	sqlCommand += "\'"; }
		if ( contactEntity->GetJobTitle() )	{ sqlCommand += ", \'"; sqlCommand += ReplaceAstropChar(contactEntity->GetJobTitle(), strBuf);	sqlCommand += "\'"; }

		sqlCommand += ")";

		//sprintf(sqlCommand, "INSERT INTO contact(_id, Name, NickName, Company, JobTitle, Birthday, Created, Modified) \
		//				VALUES(%d, \'%s\', \'%s\', \'%s\', \'%s\', \'%s\', \'%s\', \'%s\')"
		//				, n_id
		//				, contactEntity->GetFirstName()
		//				, contactEntity->GetNickName()
		//				, contactEntity->GetCompanyName()
		//				, contactEntity->GetJobTitle()
		//				, strBirthday
		//				, strCreatedTime
		//				, strModifiedTime);

		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand.c_str()
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);

		m_StatusWorking.percent = 10 + (int)(30.f * ((float)i / contacts->getCount()));

	}

	ReadEmailEntityToDB(sqlDB, contacts);
	ReadPhoneNumEntityToDB(sqlDB, contacts);

LOC_COMMON_END:

	return nRet;
}

bool CMobileDeviceWrapper::CheckTableEmailAddress(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from emailaddress"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE emailaddress (_id INT PRIMARY KEY NOT NULL , Address TEXT, Type TEXT, contact_id INTEGER);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadEmailEntityToDB(sqlite3 *sqlDB, ContactsData *contactData)
{
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	//char sqlCommand[MAX_STR];

	if ( !CheckTableEmailAddress(sqlDB) )
		return ERR_SQL_OPEN;

	int n_id = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from emailaddress"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);




	for ( int i = 0; i < contacts->getCount(); i++)
	{
		std::string sqlCommand;
		char addValues[MAX_FNAME];


		ContactsContactEntity *contactEntity = contactData->m_pContact->m_contactEntities[i];

		std::vector<ContactsEmailAddrEntity *> emailEntity = contacts->GetContactsEmailEntity(contactEntity->GetKey());

		if ( emailEntity.size() > 0 )
		{
			for ( int j = 0; j < emailEntity.size(); j++ )
			{
				sqlCommand = "INSERT INTO emailaddress(_id, Address, Type, contact_id) VALUES";
				n_id++;
// 				if ( j > 0 )
// 					sqlCommand += ",";

				char bufStr1[MAX_STR];
				char bufStr2[MAX_STR];

				ContactsEmailAddrEntity *email = emailEntity[j];
				sprintf(addValues, " (%d, %s%s%s, %s%s%s, %d)", n_id
					, email->GetValue() ? UPCOMMA : EMPTYSTR, email->GetValue() ? ReplaceAstropChar(email->GetValue(), bufStr1) : NULLSTR, email->GetValue() ? UPCOMMA : EMPTYSTR
					, email->GetType() ? UPCOMMA : EMPTYSTR, email->GetType() ? ReplaceAstropChar(email->GetType(), bufStr2) : NULLSTR, email->GetType() ? UPCOMMA : EMPTYSTR
					, contactEntity->m_nSqlID);
				sqlCommand += addValues;

				if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
					sqlCommand.c_str()
					, -1, &stmt, 0) != SQLITE_OK)
				{
					continue;
				}

				if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
				{
					continue;
				}
				g_pDllsWrapper->sqlite3_finalize(stmt);
			}
			m_StatusWorking.percent = 40 + (int)(30.f * ((float)i / contacts->getCount()));
		}
	}

	return nRet;
}

bool CMobileDeviceWrapper::CheckTablePhoneno(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from phoneno"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE phoneno (_id INT PRIMARY KEY NOT NULL , Number TEXT, Type TEXT, contact_id INTEGER);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadPhoneNumEntityToDB(sqlite3 *sqlDB, ContactsData *contactData)
{
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	//char sqlCommand[MAX_STR];

	if ( !CheckTablePhoneno(sqlDB) )
		return ERR_SQL_OPEN;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from phoneno"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN;	}

	int n_id = 0;

	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{	n_id = 0;	}
	else
	{	n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}

	g_pDllsWrapper->sqlite3_finalize(stmt);



	for ( int i = 0; i < contacts->getCount(); i++)
	{
		std::string sqlCommand;
		char addValues[MAX_FNAME];

		ContactsContactEntity *contactEntity = contactData->m_pContact->m_contactEntities[i];

		std::vector<ContactsPhoneNumberEntity *> phoneEntity = contacts->GetContactsPhoneEntity(contactEntity->GetKey());

		if ( phoneEntity.size() > 0 )
		{
			for ( int j = 0; j < phoneEntity.size(); j++ )
			{
				sqlCommand = "INSERT INTO phoneno(_id, Number, Type, contact_id) VALUES ";
				n_id++;
				//if ( j > 0  )
				//	sqlCommand += ",";

				ContactsPhoneNumberEntity *phone = phoneEntity[j];
				//if ( strstr(phone->GetValue(), "07557") )
				//	phone = phone;
				char bufStr1[MAX_STR];
				char bufStr2[MAX_STR];

				sprintf(addValues, " (%d, %s%s%s, %s%s%s, %d)", n_id
					, phone->GetValue() ? UPCOMMA : EMPTYSTR, phone->GetValue() ? ReplaceAstropChar(phone->GetValue(), bufStr1) : NULLSTR, phone->GetValue() ? UPCOMMA : EMPTYSTR
					, phone->GetType() ? UPCOMMA : EMPTYSTR, phone->GetType() ? ReplaceAstropChar(phone->GetType(), bufStr2) : NULLSTR, phone->GetType() ? UPCOMMA : EMPTYSTR
					, contactEntity->m_nSqlID);
				//sprintf(addValues, " (%d, \'%s\', \'%s\', %d)"
				//	, n_id
				//	, phone->GetValue() ? phone->GetValue() : NULLSTR
				//	, phone->GetType() ? phone->GetType() : NULLSTR
				//	, contactEntity->m_nSqlID);

				sqlCommand += addValues;

				if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
					sqlCommand.c_str()
					, -1, &stmt, 0) != SQLITE_OK)
				{
					continue;
				}

				if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
				{
					continue;
				}
				g_pDllsWrapper->sqlite3_finalize(stmt);
			}
			m_StatusWorking.percent = 70 + (int)(30.f * ((float)i / contacts->getCount()));
		}
	}



	return nRet;
}

int CMobileDeviceWrapper::LoadToDevice_Contacts(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;

	int _id = NULL;
	char *Name = NULL;
	char *Address = NULL;
	char *FacebookId = NULL;
	char *Company = NULL;
	char *IM = NULL;
	char *Nickname = NULL;
	char *Website = NULL;
	char *Relationship = NULL;
	char *DoB = NULL;
	char *Birthday = NULL;
	char *JobTitle = NULL;
	char *Created = NULL;
	char *Modified = NULL;

	g_pDllsWrapper->sqlite3_prepare(sqlDB, "select count(*) from contact", -1, &stmt, 0);
	g_pDllsWrapper->sqlite3_step(stmt);
	int nReadCount = g_pDllsWrapper->sqlite3_column_int(stmt, 0);

#define MAX_NUM_TRANS	
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		_id,\
		Name,\
		Address,\
		FacebookId,\
		Company,\
		IM,\
		Nickname,\
		Website,\
		Relationship,\
		DoB,\
		Birthday,\
		JobTitle,\
		Created,\
		Modified\
		from contact"
		, -1, &stmt, 0) != SQLITE_OK)
	{
	}
	else
	{		
		ContactsData			*newContact = NULL;
		ContactsContact			*contact = NULL;
		int nWriteCount = 0;
		//if ( !newContact )	newContact = new ContactsData;
		//contact = newContact->m_pContact = new ContactsContact();

		m_StatusWorking.percent = 10;

		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			if ( !newContact )	newContact = new ContactsData;
			if ( !newContact->m_pContact )	contact = newContact->m_pContact = new ContactsContact();

			col = 0;
			_id = g_pDllsWrapper->sqlite3_column_int(stmt, col++);
			Name = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Address = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			FacebookId = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Company = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			IM = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Nickname = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Website = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Relationship = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			DoB = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Birthday = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			JobTitle = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Created = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Modified = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);

			char *keyContacts = NULL;//, *key1 = NULL, *key2 = NULL, *key3 = NULL;

			ContactsContactEntity	*contactEntity = NULL;
			//ContactsEmail			*mail = NULL;
			//ContactsPhoneNumber	*phonenum = NULL;
			//ContactsStreetAddress	*street = NULL;
			//ContactsURL			*url = NULL;
			SYSTEMTIME				birthday;
			//ContactsContactEntity *contactEntity = NULL;
			bool	bNew = true;

			

			keyContacts = strdup(getNewUUID());//_strdup("XXX");


			contactEntity = new ContactsContactEntity();
			newContact->m_pContact->AddContactEntity(contactEntity);

			
			if ( Birthday ) {
				TextTimeToSystemTime(Birthday, &birthday);
				contactEntity->SetBirthday(birthday);
			}

			contactEntity->SetKey(keyContacts);
			contactEntity->SetFirstName(Name);
			//contactEntity->SetLastName(contactSetDlg->ui.lastname->text().toUtf8().data());	
			//contactEntity->SetMiddleName(contactSetDlg->ui.middlename->text().toUtf8().data());	
			contactEntity->SetNickName(Nickname);
			contactEntity->SetCompanyName(Company);
			contactEntity->SetJobTitle(JobTitle);
			

			AddEmailEntityToContact(sqlDB, _id, keyContacts, newContact);
			AddPhoneNumEntityToContact(sqlDB, _id, keyContacts, newContact);

			nWriteCount++;

			if ( nWriteCount % 100 == 0 )
			{
				AddContactInfo(newContact);
				SAFE_DELETE(newContact);
				//nWriteCount = 0;
			}

			m_StatusWorking.percent = 10 + (int)(90.f / nReadCount * nWriteCount);
		}

		if ( newContact )
		{
			AddContactInfo(newContact);
			SAFE_DELETE(newContact);
			nReadCount = 0;
		}

		m_StatusWorking.percent = 100;

		g_pDllsWrapper->sqlite3_close(sqlDB);
	}

	return ERR_OK;
}

int CMobileDeviceWrapper::AddEmailEntityToContact(sqlite3 *sqlDB, int contactID, char *keyContact, ContactsData *contactData)
{
	char sqlData[MAX_STR];
	sqlite3_stmt *stmt = NULL;
	char *Address = NULL;
	char *Type = NULL;
	int col;

	sprintf(sqlData, "SELECT \
		Address,\
		Type \
		from emailaddress \
		where contact_id = %d"
		, contactID);

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, sqlData, -1, &stmt, 0) != SQLITE_OK)
	{
		return ERR_SQL_PREPARE;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			col = 0;
			Address = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Type = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);

			if ( !contactData->m_pEmail )	
				contactData->m_pEmail = new ContactsEmail;

			ContactsEmailAddrEntity *mailEntity = new ContactsEmailAddrEntity();
			mailEntity->SetKey(getNewUUID());
			mailEntity->SetType(Type);
			mailEntity->SetValue(Address);
			mailEntity->AddContact(keyContact, contactData->m_pContact);
			contactData->m_pEmail->AddEntity(mailEntity);
		}
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::AddPhoneNumEntityToContact(sqlite3 *sqlDB, int contactID, char *keyContact, ContactsData *contactData)
{
	char sqlData[MAX_STR];
	sqlite3_stmt *stmt = NULL;
	char *Number = NULL;
	char *Type = NULL;
	int col;

	sprintf(sqlData, "SELECT \
					 Number,\
					 Type\
					 from phoneno\
					 where contact_id = %d"
					 , contactID);

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, sqlData, -1, &stmt, 0) != SQLITE_OK)
	{
		return ERR_SQL_PREPARE;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			col = 0;
			Number = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Type = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);

			if ( !contactData->m_pPhoneNumber )	
				contactData->m_pPhoneNumber = new ContactsPhoneNumber;

			ContactsPhoneNumberEntity *phonenoEntity = new ContactsPhoneNumberEntity();
			//phonenoEntity->SetType(Type);
			phonenoEntity->SetKey(getNewUUID());
			phonenoEntity->SetType(Type);
			phonenoEntity->SetValue(Number);
			phonenoEntity->AddContact(keyContact, contactData->m_pContact);
			contactData->m_pPhoneNumber->AddEntity(phonenoEntity);
		}
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::LoadToDevice_Notes(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;

	char *Title = NULL;
	char *Summary = NULL;
	char *Body = NULL;
	char *crtime = NULL;
	char* createdTime;
	char* modifiedTime;
	tm aaa;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		Title,\
		Summary,\
		Body,\
		Created,\
		Modified \
		from note"
		, -1, &stmt, 0) != SQLITE_OK)
	{
	}
	else
	{
		NotesData *notesData = new NotesData(this);
		NotesDataEntity *notesEntity = NULL;
		
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			col = 0;
			Title = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Summary = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			Body = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			createdTime = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			modifiedTime = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);

			notesEntity = new NotesDataEntity(notesData);
			notesEntity->SetKey(getNewUUID());

			char bufStr[MAX_STR];
			strcpy(bufStr, Title);
			strcat(bufStr, "\n");
			strcat(bufStr, Summary);
			notesEntity->SetSubject(bufStr);
			notesEntity->SetContent(Body);

			SYSTEMTIME systime;

			TextTimeToSystemTime(createdTime, &systime);
			notesEntity->SetDateCreated(systime);
			TextTimeToSystemTime(modifiedTime, &systime);
			notesEntity->SetDateModified(systime);

			notesEntity->SetContentType("text/html");

			notesData->m_entities.push_back(notesEntity);
		}

		m_StatusWorking.percent = 10;

		SaveNotesItemMain(notesData, NULL);
		SAFE_DELETE(notesData);
	}

	return ERR_OK;
}

bool CMobileDeviceWrapper::CheckTableMusicTrack(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from musictrack"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE musictrack (_id INT PRIMARY KEY NOT NULL , TrackLocation TEXT, TrackSize INTEGER, TrackType TEXT);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadFromDevice_Musics(sqlite3 *sqlDB, WCHAR *dataPath)
{
	char strUtf8[MAX_STR];
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	char sqlCommand[MAX_STR];

	WCHAR musicDir[MAX_STR];
	char musicFilePaths[MAX_STR];

	if ( !CheckTableMusicTrack(sqlDB) )
		return ERR_SQL_OPEN;

	int n_id = 0;
	//get MAX _id------------
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from musictrack"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	//---------

	swprintf(musicDir, L"%s\\Musics", dataPath);
	CreateDirectoryW(musicDir, NULL);

	if ( GetFileAttributesW(musicDir) != FILE_ATTRIBUTE_DIRECTORY )
		return ERR_FILEACCESS;
	
	get_utf8_from_unic(musicDir, strUtf8);

	for ( int i = 0; i < musics->getCount(); i++ )
	{
		n_id++;
		MusicDataEntity *musicEntity = musics->m_entities[i];

		sprintf(musicFilePaths
			, "%s\\%s.%s"
			, strUtf8
			, musicEntity->GetFileName()
			, GetFileExtPos(musicEntity->GetFilePath())
			);

		if ( !ReadToDestPathFromDevice(musicEntity->GetFilePath(), musicFilePaths) )
			continue;

		char bufStr1[MAX_STR];
		
		sprintf(sqlCommand, "INSERT INTO musictrack(_id, TrackLocation, TrackSize, TrackType) \
							VALUES(%d, \'%s\', %d, \'%s\')"
							, n_id
							, ReplaceAstropChar(musicFilePaths, bufStr1)
							, musicEntity->GetFileSize()
							, GetFileExtPos(musicEntity->GetFilePath()));
		
		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)i / musics->getCount()));
	}

	return ERR_OK;
}

bool CMobileDeviceWrapper::CheckTableMovie(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from movie"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE movie (_id INT PRIMARY KEY NOT NULL , MovieName TEXT, MovieLocation TEXT, MovieSize INTEGER, MovieType TEXT);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadFromDevice_Movie(sqlite3 *sqlDB, WCHAR *dataPath)
{
	char strUtf8[MAX_STR];
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	char sqlCommand[MAX_STR];

	WCHAR movieDir[MAX_STR];
	char movieFilePaths[MAX_STR];

	if ( !CheckTableMovie(sqlDB) )
		return ERR_SQL_OPEN;

	int i;
	int n_id = 0;
	int nAddedMovies = 0;
	int nTotalCounts =  /*videos->getCount() + */cameras->getCount();

	//get MAX _id------------
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from movie"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	//---------

	swprintf(movieDir, L"%s\\movie", dataPath);
	CreateDirectoryW(movieDir, NULL);

	if ( GetFileAttributesW(movieDir) != FILE_ATTRIBUTE_DIRECTORY )
		return ERR_FILEACCESS;

	get_utf8_from_unic(movieDir, strUtf8);

	//for ( i = 0; i < videos->getCount(); i++ )
	//{
	//	VideoDataEntity *movieEntity = videos->m_entities[i];

	//	sprintf(movieFilePaths
	//		, "%s\\%s.%s"
	//		, strUtf8
	//		, movieEntity->GetFileName()
	//		, GetFileExtPos(movieEntity->GetFilePath())
	//		);

	//	if ( !ReadToDestPathFromDevice(movieEntity->GetFilePath(), movieFilePaths) )
	//		continue;

	//	n_id++;
	//	nAddedMovies++;

	//	sprintf(sqlCommand, "INSERT INTO movie(_id, MovieName, MovieLocation, MovieSize, MovieType) \
	//						VALUES(%d, \'%s\', \'%s\', %d, \'%s\')"
	//						, n_id
	//						, movieEntity->GetFileName()
	//						, movieFilePaths
	//						, movieEntity->GetFileSize()
	//						, GetFileExtPos(movieEntity->GetFilePath()));

	//	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
	//		sqlCommand
	//		, -1, &stmt, 0) != SQLITE_OK)
	//	{
	//		continue;
	//	}

	//	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
	//	{
	//		continue;
	//	}
	//	g_pDllsWrapper->sqlite3_finalize(stmt);
	//	m_StatusWorking.percent = 10 + (int)(90.f * ((float)nAddedMovies / nTotalCounts));
	//}

	for ( i = 0; i < cameras->getCount(); i++ )
	{
		nAddedMovies++;
		CameraEntity *cameraEntity = cameras->m_arrEntities[i];

		if ( strcmp(cameraEntity->getExtStr(), EXT_MOVIE) )
			continue;
		n_id++;

		sprintf(movieFilePaths
			, "%s\\%s"
			, strUtf8
			, cameraEntity->getFileName()
			);

		if ( !ReadToDestPathFromDevice(cameraEntity->getFullPath(), movieFilePaths) )
			continue;

		sprintf(sqlCommand, "INSERT INTO movie(_id, MovieName, MovieLocation, MovieSize, MovieType) \
							VALUES(%d, \'%s\', \'%s\', %d, \'%s\')"
							, n_id
							, cameraEntity->getFileName()
							, movieFilePaths
							, cameraEntity->getSize()
							, GetFileExtPos(cameraEntity->getFullPath()));


		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)nAddedMovies / nTotalCounts));
	}


	return ERR_OK;
}

int CMobileDeviceWrapper::LoadToDevice_Musics(sqlite3 *sqlDB)
{
	vector<char *> addPaths;
	int i;
	int col;
	char *TrackLocation = NULL;
	int nRet = ERR_OK;

	sqlite3_stmt *stmt = NULL;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		TrackLocation \
		from musictrack"
		, -1, &stmt, 0) != SQLITE_OK)
	{
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			col = 0;
			TrackLocation = strdup((char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			if ( get_filesize(TrackLocation) > 0 )
				addPaths.push_back(TrackLocation);
		}
		m_StatusWorking.percent = 10;
		if ( addPaths.size() > 0 )
			AGAIN_RUN_INVALID_SOCKET(AddMusic(addPaths));
	}

	for ( i = 0; i < addPaths.size(); i++ )
	{
		SAFE_FREE(addPaths[i]);
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::LoadToDevice_Videos(sqlite3 *sqlDB)
{
	vector<char *> addPaths;
	int i;
	int col;
	char *MovieLocation = NULL;
	int nRet = ERR_OK;

	OutPutStringToFile("Video 1");
	sqlite3_stmt *stmt = NULL;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		MovieLocation \
		from movie"
		, -1, &stmt, 0) != SQLITE_OK)
	{
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			col = 0;
			MovieLocation = strdup((char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			if ( get_filesize(MovieLocation) > 0 )
				addPaths.push_back(MovieLocation);
		}
		m_StatusWorking.percent = 10;
		if ( addPaths.size() > 0 )
			AGAIN_RUN_INVALID_SOCKET(AddCameraRollItems(addPaths));
//			AGAIN_RUN_INVALID_SOCKET(AddMusic(addPaths));
	}
	OutPutStringToFile("Video 2");

	for ( i = 0; i < addPaths.size(); i++ )
	{
		SAFE_FREE(addPaths[i]);
	}
	return ERR_OK;
}

int CMobileDeviceWrapper::LoadToDevice_Apps(sqlite3 *sqlDB)
{
	//vector<char *> addPaths;
	int col;
	char *AppLocation = NULL;
	int nRet = ERR_OK;
	int nAddedApps = 0;

	sqlite3_stmt *stmt = NULL;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT COUNT(*) FROM app"
		, -1, &stmt, 0) != SQLITE_OK)
	{
	}
	else
	{
		if (g_pDllsWrapper->sqlite3_step(stmt) != SQLITE_ROW)
			return ERR_SQL_PREPARE;
		int nApps = g_pDllsWrapper->sqlite3_column_int(stmt, 0);
		g_pDllsWrapper->sqlite3_finalize(stmt);

		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			"SELECT AppLocation FROM app"
			, -1, &stmt, 0) == SQLITE_OK)
		{
			while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
			{
				col = 0;
				AppLocation = (char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
				if ( get_filesize(AppLocation) > 0 )
					InstallApp(AppLocation);

				nAddedApps++;
				m_StatusWorking.percent = (int)(100.f * ((float)nAddedApps / nApps));

				//addPaths.push_back(AppLocation);
			}
			g_pDllsWrapper->sqlite3_finalize(stmt);
		}

		//m_StatusWorking.percent = 10;

// 		if ( addPaths.size() > 0 )
// 			AGAIN_RUN_INVALID_SOCKET(AddMusic(addPaths));
	}

// 	for ( i = 0; i < addPaths.size(); i++ )
// 	{
// 		SAFE_FREE(addPaths[i]);
// 	}
	return ERR_OK;
}

bool CMobileDeviceWrapper::CheckTableImage(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from image"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE image (_id INT PRIMARY KEY NOT NULL , ImageName TEXT, ImageLocation TEXT, ImageSize INTEGER, ImageType TEXT);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadFromDevice_Image(sqlite3 *sqlDB, WCHAR *dataPath)
{
	char strUtf8[MAX_STR];
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	char sqlCommand[MAX_STR];

	WCHAR imageDir[MAX_STR];
	char imageFilePaths[MAX_STR];
	int i;

	if ( !CheckTableImage(sqlDB) )
		return ERR_SQL_OPEN;

	int n_id = 0;
	int nAddedImages = 0;
	//get MAX _id------------
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from image"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	//---------

	swprintf(imageDir, L"%s\\image", dataPath);
	CreateDirectoryW(imageDir, NULL);

	if ( GetFileAttributesW(imageDir) != FILE_ATTRIBUTE_DIRECTORY )
		return ERR_FILEACCESS;

	get_utf8_from_unic(imageDir, strUtf8);

	int nTotalCounts = photos->getCount() + cameras->getCount();

	for ( i = 0; i < photos->getCount(); i++ )
	{
		nAddedImages++;

		PhotoEntity imageEntity = photos->m_arrPhotos[i];

		sprintf(imageFilePaths
			, "%s\\%s"
			, strUtf8
			, imageEntity.getFileName()			
			);

		if ( ERR_OK != ExportPhoto(imageEntity.getUUID().getbptr(), imageFilePaths) )
			continue;

		n_id++;

		sprintf(sqlCommand, "INSERT INTO image(_id, ImageName, ImageLocation, ImageSize, ImageType) \
							VALUES(%d, \'%s\', \'%s\', %d, \'%s\')"
							, n_id
							, imageEntity.getFileName()
							, imageFilePaths
							, get_filesize(imageFilePaths)
							, GetFileExtPos(imageEntity.getFileName()));

		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)nAddedImages / nTotalCounts));
	}

	for ( i = 0; i < cameras->getCount(); i++ )
	{
		nAddedImages++;
		CameraEntity *cameraEntity = cameras->m_arrEntities[i];

		if ( strcmp(cameraEntity->getExtStr(), EXT_MOVIE) == 0 )
			continue;
		n_id++;

		sprintf(imageFilePaths
			, "%s\\%s"
			, strUtf8
			, cameraEntity->getFileName()
			);

		

		if ( !ReadToDestPathFromDevice(cameraEntity->getFullPath(), imageFilePaths) )
			continue;

		sprintf(sqlCommand, "INSERT INTO image(_id, ImageName, ImageLocation, ImageSize, ImageType) \
							VALUES(%d, \'%s\', \'%s\', %d, \'%s\')"
							, n_id
							, cameraEntity->getFileName()
							, imageFilePaths
							, cameraEntity->getSize()
							, GetFileExtPos(cameraEntity->getFileName()));

		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)nAddedImages / nTotalCounts));
	}

	return ERR_OK;
}

int CMobileDeviceWrapper::LoadToDevice_Photos(sqlite3 *sqlDB)
{
	vector<char *> addPaths;
	int i;
	int col;
	char *ImageLocation = NULL;
	int nRet = ERR_OK;
	vector<PhotoEntity*> tempArray;

	sqlite3_stmt *stmt = NULL;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		ImageLocation \
		from image"
		, -1, &stmt, 0) != SQLITE_OK)
	{
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			col = 0;
			ImageLocation = strdup((char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			if ( get_filesize(ImageLocation) > 0 )
				addPaths.push_back(ImageLocation);
		}
		m_StatusWorking.percent = 10;
		if ( addPaths.size() > 0 )
		{
			m_rjwTest = 0;
			AddCameraRollItems(addPaths);
			//AGAIN_RUN_INVALID_SOCKET(AddPhoto(DEFAULT_ALBUM_ID, addPaths, tempArray));
			m_rjwTest = -1;
		}
	}

	for ( i = 0; i < addPaths.size(); i++ )
	{
		SAFE_FREE(addPaths[i]);
	}
	return ERR_OK;
}



#define SAFE_sqlite_finalize(x)	if(x){g_pDllsWrapper->sqlite3_finalize(x);  x = NULL;}

int CMobileDeviceWrapper::MainAddSMStoDB(sqlite3 *sqlDB, int n_id)
{
	int i = 0, retcode, is_sent = 0;

	sqlite3* myDb = NULL, *myContactDb = NULL;
	sqlite3_stmt* stmt = 0;
	sqlite3_stmt* stmt_chat_join = NULL;
	sqlite3_stmt* stmt_chat = NULL;
	sqlite3_stmt* stmt_recordid = NULL;
	sqlite3_stmt* stmt_person = NULL;

	char mediadbName[MAX_FNAME], contactdbName[MAX_FNAME];

	std::string strContactName, strContactPhonenum, strPhonenum, strDate, strContent, strTmp;
	char *rowid = NULL, *text = NULL, *subject = NULL, *country = NULL, *phonenum = NULL, *chatid = NULL, *record_id = NULL, tempPhonenum[MAX_STR], sql[1024];

	int filesize = 0;
	double date;
	double date_read;
	double date_delivered;

	// ************* sms.db ************** //
	_snprintf(mediadbName, sizeof(mediadbName), "%s\\sms.db", (m_ExtractRandomFolderPath));
	retcode = g_pDllsWrapper->sqlite3_open(mediadbName, &myDb);
	if (retcode != SQLITE_OK)
	{
		return ERR_SQL_OPEN;
	}
	// *********************************** //

	// ************* AddressBook(Contact).sqlitedb **************** //
	_snprintf(contactdbName, sizeof(contactdbName), "%s\\AddressBook.sqlitedb", (m_ExtractRandomFolderPath));
	retcode = g_pDllsWrapper->sqlite3_open(contactdbName, &myContactDb);
	if (retcode != SQLITE_OK)
	{
		g_pDllsWrapper->sqlite3_close(myDb);
		return ERR_SQL_OPEN;
	}
	// ************************************************************ //
	//sorry - had to just disconnect the phone. important phone call. will probably take around 10 minutes.


	retcode = g_pDllsWrapper->sqlite3_prepare(myDb, "SELECT COUNT(*) FROM message", -1, &stmt, 0);
	if (g_pDllsWrapper->sqlite3_step(stmt) != SQLITE_ROW)
		return ERR_SQL_PREPARE;

	int nSms = g_pDllsWrapper->sqlite3_column_int(stmt, 0);
	g_pDllsWrapper->sqlite3_finalize(stmt);

	retcode = g_pDllsWrapper->sqlite3_prepare(myDb,
		"SELECT  ROWID, date, date_read, date_delivered, text, subject, country, is_sent FROM message Order BY ROWID DESC",
		-1, &stmt, 0);
	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{

		rowid = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt, 0));

		date = g_pDllsWrapper->sqlite3_column_int(stmt, 1);
		date_read = g_pDllsWrapper->sqlite3_column_int(stmt, 2);
		date_delivered = g_pDllsWrapper->sqlite3_column_int(stmt, 3);
		strContent = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt, 4));
		//SAFE_FREE(ptrFree);
		is_sent = g_pDllsWrapper->sqlite3_column_int(stmt, 7);		

		n_id++;
		sql[0] = '\0';
		_snprintf(sql, sizeof(sql), "SELECT chat_id FROM chat_message_join WHERE message_id=%s", rowid);
		//SAFE_FREE(rowid);

		retcode = g_pDllsWrapper->sqlite3_prepare(myDb, sql, -1, &stmt_chat_join, 0);
		if (retcode == SQLITE_OK && g_pDllsWrapper->sqlite3_step(stmt_chat_join) == SQLITE_ROW)
		{
			//SAFE_FREE(chatid);
			chatid = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_chat_join, 0));
			if (*chatid != '\0')
			{
				sql[0] = '\0';
				_snprintf(sql, sizeof(sql), "SELECT chat_identifier, service_name FROM chat WHERE ROWID=%s", chatid);
				retcode = g_pDllsWrapper->sqlite3_prepare(myDb, sql, -1, &stmt_chat, 0);
				if (retcode == SQLITE_OK && g_pDllsWrapper->sqlite3_step(stmt_chat) == SQLITE_ROW)
				{
					strPhonenum = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_chat, 0));
					//SAFE_FREE(ptrFree);
					//SAFE_FREE(phonenum);
					phonenum = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_chat, 0));

					if (strPhonenum.length() == 14) // +8618602471293	->	186-0247-1293
					{
						memset(tempPhonenum, 0x0, MAX_STR);
						phonenum += 3;
						strncpy(tempPhonenum, phonenum, 3);
						strcat(tempPhonenum, "-");
						phonenum += 3;
						strncat(tempPhonenum, phonenum, 4);
						strcat(tempPhonenum, "-");
						phonenum += 4;
						strncat(tempPhonenum, phonenum, 4);
						phonenum = tempPhonenum;
					}

					sql[0] = '\0';
					_snprintf(sql, sizeof(sql), "Select record_id from ABMultiValue where value='%s'", phonenum);
					retcode = g_pDllsWrapper->sqlite3_prepare(myContactDb, sql, -1, &stmt_recordid, 0);
					if (retcode == SQLITE_OK && g_pDllsWrapper->sqlite3_step(stmt_recordid) == SQLITE_ROW)
					{
						//SAFE_FREE(record_id);
						record_id = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_recordid, 0));

						sql[0] = '\0';
						_snprintf(sql, sizeof(sql), "Select First, Last from ABPerson where ROWID=%s", record_id);
						retcode = g_pDllsWrapper->sqlite3_prepare(myContactDb, sql, -1, &stmt_person, 0);
						if (retcode == SQLITE_OK && g_pDllsWrapper->sqlite3_step(stmt_person) == SQLITE_ROW)
						{
							strContactName = eliminateNull((char*)g_pDllsWrapper->sqlite3_column_text(stmt_person, 0));
							//SAFE_FREE(ptrFree);
							strContactName += eliminateNull( (char*)g_pDllsWrapper->sqlite3_column_text(stmt_person, 1));
							//SAFE_FREE(ptrFree);
							strContactName += "(" + strPhonenum + ")";
							strPhonenum = strContactName;
						}
						SAFE_sqlite_finalize(stmt_person);
					}
					SAFE_sqlite_finalize(stmt_recordid);
				}
				SAFE_sqlite_finalize(stmt_chat);
			}
		}
		SAFE_sqlite_finalize(stmt_chat_join);

		AddOneItemSMS(sqlDB, n_id, (char*)strPhonenum.c_str(), NULL, (char*)strContent.c_str(), date, date_delivered, date_read, is_sent);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)i / (float)nSms));

		//		addItem(i, strPhonenum, date,  strContent, is_sent);

		// 		strContactName = "";
		// 		strPhonenum = "";
		// 		date = 0;
		// 		strContent = "";
		i++;
	}

	//SAFE_FREE(rowid);
	//SAFE_FREE(text);
	//SAFE_FREE(subject);
	//SAFE_FREE(country);
	//SAFE_FREE(phonenum);
	//SAFE_FREE(chatid);
	//SAFE_FREE(record_id);

	SAFE_sqlite_finalize(stmt_person);
	SAFE_sqlite_finalize(stmt_recordid);
	SAFE_sqlite_finalize(stmt_chat);
	SAFE_sqlite_finalize(stmt_chat_join);
	SAFE_sqlite_finalize(stmt);

	g_pDllsWrapper->sqlite3_close(myContactDb);
	g_pDllsWrapper->sqlite3_close(myDb);
	//m_pModel->sort(2, Qt::AscendingOrder);
}



bool CMobileDeviceWrapper::CheckTableSMS(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from sms"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE sms (_id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, FromMSISDN TEXT, ToMSISDN TEXT, SMSType INTEGER, SMSCopy TEXT, DateSent TEXT, DateReceived TEXT, DateRead TEXT);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}


int CMobileDeviceWrapper::ReadFromDevice_SMS(sqlite3 *sqlDB)
{
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;

	if ( !CheckTableSMS(sqlDB) )
		return ERR_SQL_OPEN;

	int n_id = 0;
	//get MAX _id------------
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from sms"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	//---------

	MainAddSMStoDB(sqlDB, n_id);

	return ERR_OK;
}

int CMobileDeviceWrapper::AddOneItemSMS(sqlite3 *sqlDB, int _id, char *FromMSISDN, char *ToMSISDN, char *SMSCopy, double DateSent, double DateReceived, double DateRead, int isSent)
{
	char sqlCommand[MAX_STR];
	sqlite3_stmt *stmt = NULL;

	if ( DateReceived == 0 )	
		DateReceived = DateSent;

	DateSent += 31 * 3.15569e7 + 3600 * 12 + 100;
	DateReceived += 31 * 3.15569e7 + 3600 * 12 + 100;

	if ( DateRead )
		DateRead += 31 * 3.15569e7 + 3600 * 12 + 100;
	
	char strDateSent[MAX_TIMELEN];
	char strDateReceived[MAX_TIMELEN];
	char strDateRead[MAX_TIMELEN + 3];

	SystemTimeToTextTime(TimetToSystemTime(DateSent), strDateSent);
	SystemTimeToTextTime(TimetToSystemTime(DateReceived), strDateReceived);

	if ( DateRead )
	{
		char strTimeBuf[MAX_TIMELEN ];
		SystemTimeToTextTime(TimetToSystemTime(DateRead), strTimeBuf);
		sprintf(strDateRead, "\'%s\'", strTimeBuf);
	}
	else
		strcpy(strDateRead, NULLSTR);
	
	char bufStr1[MAX_STR];
	char bufStr2[MAX_STR];
	char bufStr3[MAX_STR];

	sprintf(sqlCommand, "INSERT INTO sms(_id, FromMSISDN, ToMSISDN, SMSType, SMSCopy, DateSent, DateReceived, DateRead) \
						VALUES(%d, \'%s\', \'%s\', %d, \'%s\', \'%s\', \'%s\', %s)"
						, _id
						, ReplaceAstropChar(isSent ? m_PhoneNumber : FromMSISDN, bufStr1)
						, ReplaceAstropChar(isSent ? FromMSISDN : m_PhoneNumber, bufStr2)
						, isSent ? 2 : 1	//1 = inbound, 2 = outbound
						, ReplaceAstropChar(SMSCopy, bufStr3)
						, strDateSent
						, strDateReceived
						, strDateRead);

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		sqlCommand
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return ERR_SQL_PREPARE;
	}

	if ( g_pDllsWrapper->sqlite3_step(stmt) != SQLITE_DONE )
	{
		return ERR_SQL_DONE;
	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	return ERR_OK;
}

bool CMobileDeviceWrapper::CheckTableApp(sqlite3 *sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB
		, "SELECT * from musictrack"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_exec(sqlDB
			, "CREATE TABLE app (_id INT PRIMARY KEY NOT NULL , AppName TEXT, AppLocation TEXT, AppDomainName TEXT, AppSize INTEGER);"
			, NULL, NULL, &zErrMsg) != SQLITE_OK) 
			return false;
	}

	g_pDllsWrapper->sqlite3_finalize(stmt);
	return true;
}

int CMobileDeviceWrapper::ReadFromDevice_App(sqlite3 *sqlDB, WCHAR *dataPath)
{
	char strUtf8[MAX_STR];
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	char sqlCommand[MAX_STR];

	WCHAR appDir[MAX_STR];
	char appFilePaths[MAX_STR];

	if ( !CheckTableApp(sqlDB) )
		return ERR_SQL_OPEN;

	int n_id = 0;
	//get MAX _id------------
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT		MAX(_id) from app"
		, -1, &stmt, 0) != SQLITE_OK)
	{	return ERR_SQL_OPEN; }
	if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_ROW )
	{		n_id = 0;	}
	else
	{		n_id = (int)g_pDllsWrapper->sqlite3_column_int(stmt, 0);	}
	g_pDllsWrapper->sqlite3_finalize(stmt);
	//---------

	swprintf(appDir, L"%s\\Apps", dataPath);
	CreateDirectoryW(appDir, NULL);

	if ( GetFileAttributesW(appDir) != FILE_ATTRIBUTE_DIRECTORY )
		return ERR_FILEACCESS;

	for ( int i = 0; i < apps->getCount(); i++ )
	{
		n_id++;
		AppDataEntity *appEntity = apps->m_entities[i];

		char u8AppDir[MAX_STR];
		get_utf8_from_unic(appDir, u8AppDir);

		sprintf(appFilePaths
			, "%s\\%s.ipa"
			, u8AppDir
			, appEntity->GetName()
			);

		if ( ExportApp(appEntity->GetCFBundleIdentifier(), u8AppDir) )
			continue;

		sprintf(u8AppDir, "%s\\%s.ipa", u8AppDir, appEntity->GetName());
		
		char bufStr1[MAX_STR];
		sprintf(sqlCommand, "INSERT INTO app(_id, AppName, AppLocation, AppDomainName, AppSize) \
							VALUES(%d, \'%s\', \'%s\', \'%s\', %d)"
							, n_id
							, ReplaceAstropChar(appEntity->GetName(), bufStr1)
							, u8AppDir
							, appEntity->GetCFBundleIdentifier()
							, appEntity->GetAppSize());

		if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			continue;
		}

		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			continue;
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
		m_StatusWorking.percent = 10 + (int)(90.f * ((float)i / apps->getCount()));
	}

	return ERR_OK;
}

int	CMobileDeviceWrapper::GetCountContact(int *nCount)
{
	int nRet = ERR_OK;

#if 0
	if ( !StartServiceMobileSync() )	return ERR_START_SERVICE;

	NO_NULL_GOTO_M(StartSync4Info(IT_CONTACT), LOC_COMMON_END_M);	

	m_hThread = CreateThread(NULL, 0, MobileSyncThreadProc, (LPVOID)this, 0, NULL);	

	NO_NULL_GOTO_M( GetQuickRecieveContact(nCount), LOC_COMMON_END_M);

	// 	//pContactData->LoadData(false);
	// 	pContactData->LoadContactData(false);
	// 	*nCount = pContactData->getCount();

	//socket close
LOC_COMMON_END_M:
	FinishServiceMobileSync();
#endif
	//LoadContactsDataFromUserData(false);
	//modified RCJ 2015/1/18
	LoadContactsData();
	*nCount = contacts->getCount();
	return nRet;
}

int CMobileDeviceWrapper::GetQuickRecieveContact(int *nContacts)
{
	int nRet = ERR_OK;
	char *entityValue = NULL;

	plist_t startloadcontacts = plist_new_array();
	plist_array_append_item(startloadcontacts, plist_new_string(IDM_SDM_LOADCONTACT));
	plist_array_append_item(startloadcontacts, plist_new_string(IMD_CLASS_NAME_CONTACT));

	m_rjwTest = 0;
	NO_NULL_GOTO_M(SendPlistMsgMS(startloadcontacts), LOC_COMMON_END_M);
	plist_safe_free(startloadcontacts);
	//Sleep(3000);


	plist_t contacts = NULL;
	while(1)
	{
		contacts = NULL;

		NO_NULL_GOTO_M(GetFirstRecvMsg(&contacts), LOC_COMMON_END_M);	

		if ( contacts == NULL )
			return ERR_INVALID_PACKET;

		if ( plist_array_get_size(contacts) <= 0 )
		{
			plist_safe_free(contacts);

			nRet = ERR_INVALID_PACKET;
			break;
		}
		plist_t sdm = plist_array_get_item(contacts, 0);
		if ( plist_get_node_type(sdm) != PLIST_STRING)
		{
			plist_safe_free(contacts);
			nRet = ERR_INVALID_PACKET;
			break;
		}

		char * strkind = NULL;
		plist_get_string_val(sdm, &strkind);
		if ( safe_strcmp(strkind, IDM_SDM_PROCCHANGE))
		{
			plist_safe_free(contacts);
			nRet = ERR_INVALID_PACKET;
			break;
		}
		if ( strkind )
			free(strkind);


		// Load Contacts
		{
			plist_t dictcontacts = plist_array_get_item(contacts, 2);
			if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
			{
				plist_safe_free(contacts);
				nRet = ERR_INVALID_PACKET;
				break;
			}

			//if (pContactsData)
			{
				plist_dict_iter it = NULL;
				char* key = NULL;
				plist_t subnode = NULL;
				bool bRet = true;

				if ( plist_get_node_type(dictcontacts) == PLIST_DICT )
				{
					plist_dict_new_iter(dictcontacts, &it);
					plist_dict_next_item(dictcontacts, it, &key, &subnode);

					plist_t nameEntity = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
					if ( nameEntity )
					{
						plist_get_string_val(nameEntity, &entityValue);

						if (!safe_strcmp(entityValue, CONTACT_ENTITY_NAME))
						{
							*nContacts = plist_dict_get_size(dictcontacts);
							break;
						}
					}
				}

				//bRet = pContactsData->AddEntity(dictcontacts, contacts);
			}

#if 0		//JUJ
			char *xml = NULL;
			uint32_t len = 0;
			plist_to_xml(dictcontacts, &xml, &len);
			len = 0;
#endif

		}

		plist_t continueitem = plist_array_get_item(contacts, 3);
		if ( plist_get_node_type(continueitem) != PLIST_BOOLEAN )
		{
			nRet = ERR_INVALID_PACKET;
			goto LOC_COMMON_END_M;
		}

		BYTE bContinue=0;
		plist_get_bool_val(continueitem, &bContinue);

		if ( bContinue )
		{
			plist_t continuecontacts = plist_new_array();
			plist_array_append_item(continuecontacts, plist_new_string(IDM_SDM_ACK));
			plist_array_append_item(continuecontacts, plist_new_string(IMD_CLASS_NAME_CONTACT));
			NO_NULL_GOTO_M(SendPlistMsgMS(continuecontacts), LOC_COMMON_END_M);
			plist_safe_free(continuecontacts);
			//Sleep(1000);
		}
		else
		{
			plist_t finishcontact = plist_new_array();
			plist_array_append_item(finishcontact, plist_new_string(IDM_SDM_FINISH));
			plist_array_append_item(finishcontact, plist_new_string(IMD_CLASS_NAME_CONTACT));
			NO_NULL_GOTO_M(SendPlistMsgMS(finishcontact), LOC_COMMON_END_M);
			plist_safe_free(finishcontact);

			if (contacts)
				plist_safe_free(contacts);

			break;
		}

		if (contacts)
		{
			plist_safe_free(contacts);
		}
	}

LOC_COMMON_END_M:	
	m_rjwTest = -1;
	plist_safe_free(contacts);
	SAFE_FREE(entityValue);
	return nRet;
}

int CMobileDeviceWrapper::GetCountNotes(int *nCount)
{
	NotesData *pNotes = new NotesData(this);
	int nRet = ERR_OK;
	//if ( !iCloudIsUsed(STR_NOTES) )
	{
		ResetTetheredSync("Notes");
		AGAIN_RUN_INVALID_SOCKET(LoadNotesData(pNotes));

		*nCount = pNotes->getCount();
		return nRet;
	}
	delete pNotes;
}

int CMobileDeviceWrapper::GetCountMedia(int *nMusics, int *nVideos)
{
	char path[MAX_FNAME] = {0};
	int nRet = ERR_OK;

	*nMusics = *nVideos = 0;
	//=================================	 DDT Changed  =======================================//
	/*
	int nRnd = rand() * 3 + GetTickCount() * 7;
	_snprintf(m_ExtractRandomFolderPath, MAX_FNAME, "%s\\%d", m_ExtractFolderPath, nRnd);
	mkdir(m_ExtractRandomFolderPath);
	*/
	_snprintf(path, sizeof(path), "%s\\MediaLibrary.sqlitedb-shm", m_ExtractRandomFolderPath);
	copyFromDevice("iTunes_Control/iTunes/MediaLibrary.sqlitedb-shm", path, 0);

	_snprintf(path, sizeof(path), "%s\\MediaLibrary.sqlitedb-wal", m_ExtractRandomFolderPath);
	copyFromDevice("iTunes_Control/iTunes/MediaLibrary.sqlitedb-wal", path, 0);

	_snprintf(path, sizeof(path), "%s\\MediaLibrary.sqlitedb", m_ExtractRandomFolderPath);
	copyFromDevice("iTunes_Control/iTunes/MediaLibrary.sqlitedb", path, 0);

	MediaDBMgr *pMediaDBMgr = new MediaDBMgr(path, false);

	tbl_item *item;
	for (int i = 0; i < (int)pMediaDBMgr->tbl_item_list.size(); i ++)
	{
		//find item extra
		item = pMediaDBMgr->tbl_item_list[i];
		tbl_item_extra *item_extra = NULL;
		for (int j = 0; j < (int)pMediaDBMgr->tbl_item_extra_list.size(); j ++)
		{
			if (pMediaDBMgr->tbl_item_extra_list[j]->item_pid == item->item_pid)
			{
				item_extra = pMediaDBMgr->tbl_item_extra_list[j];
				break;
			}
		}
		if (!item_extra || item_extra->file_size == 0 || safe_strlen(item_extra->location) == 0)
			continue;

		if ( item_extra->media_kind == ITDB_MEDIATYPE_AUDIO )
		{
			(*nMusics)++;
		}
		else if ( item_extra->media_kind == ITDB_MEDIATYPE_MOVIE )
		{
			(*nVideos)++;
		}
	}

	SAFE_DELETE(pMediaDBMgr);
	return nRet;
}

int CMobileDeviceWrapper::GetCountCamera(int *nVideos, int *nPhotos)
{
	char dbName[MAX_FNAME], path[MAX_FNAME], itemtime[MAX_TIMELEN] = {0};
	char *temp, *directory, *fileName, ext[16] = {0}, sizeitem[128] = {0};
	int i, length, retcode;
	__int64 modifiedTime;
	unsigned __int64 fileSize;
	sqlite3* photoDb;
	sqlite3_stmt* stmt;
	char *photodb = "\\Photos.sqlite";

	// 	SAFE_DELETE(cameras);
	// 	cameras = new CameraData();

	*nVideos=0;
	*nPhotos=0;

	_snprintf(dbName, sizeof(dbName), "%s%s", eliminateNull(m_ExtractRandomFolderPath), photodb);

	retcode = g_pDllsWrapper->sqlite3_open(dbName, &photoDb);
	if (retcode != SQLITE_OK)
	{
		stmt = 0;
		photoDb = 0;
		g_pDllsWrapper->sqlite3_close(photoDb);
		//QMessageBox::information(this,"Warning","Cannot open the database.");

		return ERR_SQL_OPEN;
	}

	if ( SQLITE_OK == ( retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,"SELECT A.ZDIRECTORY,A.ZFILENAME FROM ZGENERICASSET AS A,Z_PRIMARYKEY AS B WHERE A.Z_ENT=B.Z_ENT AND B.Z_NAME='Asset' ",-1,&stmt,0) ))
	{
		OutPutStringToFile("LoadCamera 5");
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			//CameraEntity *cameraFile = new CameraEntity();
			directory = (char*) g_pDllsWrapper->sqlite3_column_text(stmt, 0);

			if (!directory || strncmp(directory, "DCIM", 4) != 0)
				continue;
			fileName = (char*) g_pDllsWrapper->sqlite3_column_text(stmt, 1);

			//cameraFile->setFileName(fileName);
			//m_allFileNames.push_back( wcsdup((wchar_t*)get_Unic_from_utf8((const char*)fileName)) );

			if (fileName)
				_snprintf(path, sizeof(path), "%s/%s", directory, fileName);
			getFileExtension(fileName, ext, sizeof(ext));

			if(stricmp(ext,"jpg") == 0 || stricmp(ext, "jpeg")==0 || stricmp(ext,"png")==0)
				(*nPhotos)++;
			else if(stricmp(ext,"mov") == 0) //temp JUJ
			{
				(*nVideos)++;
			}
		}

		SAFE_sqlite_finalize(stmt);
	}

	g_pDllsWrapper->sqlite3_close(photoDb);
}

int CMobileDeviceWrapper::GetCountPhoto(int *nPhotos)
{
	ReadPhotoDBtoTemDir();

	PhotoData *photoData = new PhotoData();

	char dbName[MAX_FNAME];
	int retcode;
	sqlite3* photoDb = NULL;
	sqlite3_stmt* stmt = NULL;
	BYTE *pByteBuf = NULL;
	char *pBuf = NULL;

	*nPhotos = 0;

	IOSVERSION_PHOTO iosVersion = VER_IOS_NONE; // 0 : 5, 1 : 6, 2 : 7
	//bool	bSqlMode8Assets = true;
	char log[MAX_PATH] = {0};
	char szQuery[MAX_STR];

	sprintf_s(log, MAX_PATH, "%s", m_ExtractFolderPath);
	if (m_ExtractRandomFolderPath == NULL)
		sprintf_s(dbName, sizeof(dbName), "%s", "\\Photos.sqlite");
	else
	{
		sprintf_s(dbName, sizeof(dbName), "%s%s", m_ExtractRandomFolderPath, "\\Photos.sqlite");
	}

	retcode = g_pDllsWrapper->sqlite3_open(dbName, &photoDb);
	if (retcode != SQLITE_OK)
	{
		g_pDllsWrapper->sqlite3_close(photoDb);
		stmt = 0;
		photoDb = 0;
		return ERR_FILE_MANAGE;
	}

	vector<int> arrPriKey_array;
	if ( SQLITE_OK == (
		retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		//	"SELECT Z_PK FROM ZGENERICALBUM WHERE ZKIND = 1550 ORDER BY ZUUID",
		"SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND FROM ZGENERICALBUM \
		WHERE ZKIND = 1000 or ZKIND = 1550 ORDER BY ZUUID;",	// 1550 : albums, 1000 : camera roll, 2 : other album
		-1,
		&stmt,
		0) ) )
	{
		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			arrPriKey_array.push_back(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
		}
		SAFE_sqlite_finalize(stmt);

	}


	if ( 0 == g_pDllsWrapper->sqlite3_prepare(photoDb, "SELECT * FROM Z_6ASSETS", -1, &stmt, 0) )	// ios 5
		iosVersion = VER_IOS5;
	else if( 0 == g_pDllsWrapper->sqlite3_prepare(photoDb, "SELECT * FROM Z_8ASSETS", -1, &stmt, 0) )	// ios 6
		iosVersion = VER_IOS6;
	else if( 0 == g_pDllsWrapper->sqlite3_prepare(photoDb, "SELECT * FROM Z_11ASSETS", -1, &stmt, 0) )	// ios 7
		iosVersion = VER_IOS7;
	SAFE_sqlite_finalize(stmt);

	if ( iosVersion == VER_IOS_NONE )
	{
		g_pDllsWrapper->sqlite3_close(photoDb);
		return ERR_INVALID_PARAM;
	}
	//	bSqlMode8Assets = false;

	if (!arrPriKey_array.empty())
	{
		//if ( bSqlMode8Assets )
		if ( iosVersion == VER_IOS5 )
			safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
								 FROM Z_6ASSETS as a, ZGENERICASSET as b \
								 WHERE a.Z_11ASSETS = b.Z_PK AND ( ");
		else if ( iosVersion == VER_IOS6 )
			safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
								 FROM Z_8ASSETS as a, ZGENERICASSET as b \
								 WHERE a.Z_14ASSETS = b.Z_PK AND ( ");
		else if ( iosVersion == VER_IOS7 )
			safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
								 FROM Z_11ASSETS as a, ZGENERICASSET as b \
								 WHERE a.Z_17ASSETS = b.Z_PK AND ( ");

		char szCond[MAX_STR] = "";

		for (uint32_t i = 0; i < arrPriKey_array.size(); i++)
		{
			if (i == 0)
			{
				sprintf_s(szCond
					, sizeof(szCond)
					, iosVersion == VER_IOS5 ? " a.Z_6ALBUMS = %d " 
					: (iosVersion == VER_IOS6 ? " a.Z_8ALBUMS = %d " 
					: (iosVersion == VER_IOS7 ? " a.Z_11ALBUMS = %d " : NULL))
					, arrPriKey_array[i]);
			}
			else
			{
				sprintf_s(szCond
					, sizeof(szCond)
					, iosVersion == VER_IOS5 ? " OR a.Z_6ALBUMS = %d "  
					:(iosVersion == VER_IOS6 ? " OR a.Z_8ALBUMS = %d "	
					:(iosVersion == VER_IOS7 ? " OR a.Z_11ALBUMS = %d " : NULL))
					, arrPriKey_array[i]);
			}

			strcat(szQuery, szCond);
		}

		strcat(szQuery, ")");


		/************************************************************************/
		/*					Reading Photo Data									*/
		/************************************************************************/
		if ( SQLITE_OK == (retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
			szQuery,
			-1,
			&stmt,
			0)) )
		{

			char *pBuf = NULL;
			while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
			{
				//PhotoEntity photoItem;

				pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 7);
				if (pBuf == NULL)
					continue;

				if (safe_strlen(pBuf) < 4 || strncmp(pBuf, "DCIM", 4) == 0)
				{
					continue;
				}

				(*nPhotos)++;
				//photoData->m_arrPhotos.push_back(photoItem);
			}
			SAFE_sqlite_finalize(stmt);
		}
	}
	/************************************************************************/
	/*					Reading remain Photo Data									*/
	/************************************************************************/

	//char szQuery2[MAX_STR] 
	//	= ;

	if ( iosVersion == VER_IOS5 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
							 FROM ZGENERICASSET \
							 WHERE Z_PK NOT IN (SELECT Z_11ASSETS FROM Z_6ASSETS) ORDER BY ZUUID");
	else if ( iosVersion == VER_IOS6 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
							 FROM ZGENERICASSET \
							 WHERE Z_PK NOT IN (SELECT Z_14ASSETS FROM Z_8ASSETS) ORDER BY ZUUID");
	else if ( iosVersion == VER_IOS7 )
		safe_strcpy(szQuery, "SELECT Z_PK, ZKIND, ZWIDTH, ZHEIGHT, ZORIENTATION, ZTHUMBNAILINDEX, ZADDITIONALATTRIBUTES, ZDIRECTORY, ZFILENAME, ZUUID, ZMODIFICATIONDATE \
							 FROM ZGENERICASSET \
							 WHERE Z_PK NOT IN (SELECT Z_17ASSETS FROM Z_11ASSETS) ORDER BY ZUUID");

	if ( SQLITE_OK == (retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
		szQuery,
		-1,
		&stmt,
		0)) )
	{

		BYTE *pByteBuf = NULL;
		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{
			//PhotoEntity photoItem;

			pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 7);
			if (pBuf == NULL)
				continue;

			if (safe_strlen(pBuf) < 4 || strncmp(pBuf, "DCIM", 4) == 0)
			{
				continue;
			}

			pByteBuf = (BYTE *)g_pDllsWrapper->sqlite3_column_text(stmt, 9);

			bool bExist = false;
			for(int i = 0; i < photoData->m_arrAlbums.size(); i++)
			{
				if ( photoData->m_arrAlbums[i].getUuid() == CUuid(pByteBuf) )
				{
					bExist = true;
				}
			}
			if ( bExist )
				continue;

			//photoItem.setDirectory(pBuf);

			//photoItem.setPK(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
			//photoItem.setKind(g_pDllsWrapper->sqlite3_column_int(stmt, 1));
			//photoItem.setWidth(g_pDllsWrapper->sqlite3_column_int(stmt, 2));
			//photoItem.setHeight(g_pDllsWrapper->sqlite3_column_int(stmt, 3));
			//photoItem.setOrientation(g_pDllsWrapper->sqlite3_column_int(stmt, 4));
			//photoItem.setThumbIndex(g_pDllsWrapper->sqlite3_column_int(stmt, 5));
			//photoItem.setAdditionalAttr(g_pDllsWrapper->sqlite3_column_int(stmt, 6));

			//pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 8);
			//if (pBuf != NULL)
			//{
			//	photoItem.setFileName(pBuf);
			//}

			////pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 9);
			////if (pBuf != NULL)
			////{
			////	photoItem.setTitle(pBuf);
			////}

			//if (pBuf != NULL)
			//{
			//	photoItem.setUUID(CUuid(pByteBuf));
			//}

			//photoItem.setModifDate(g_pDllsWrapper->sqlite3_column_int(stmt, 10) + PLIST_TIME_OFFSET);
			(*nPhotos)++;

			//photoData->m_arrPhotos.push_back(photoItem);
		}
		SAFE_sqlite_finalize(stmt);
	}



//	// Get Album Info
//#if 0
//	retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
//		"SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND FROM ZGENERICALBUM WHERE ZKIND = 1550 OR ZKIND = 2 OR ZKIND = 1000 ORDER BY ZUUID",
//		-1,
//		&stmt,
//		0);
//#else
//	if ( SQLITE_OK == (retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
//		"SELECT Z_PK, ZCACHEDCOUNT, ZCACHEDPHOTOSCOUNT, ZCACHEDVIDEOSCOUNT, ZTITLE, ZUUID, ZKIND \
//		FROM ZGENERICALBUM WHERE ZKIND = 1550 ORDER BY ZUUID",
//		-1,
//		&stmt,
//		0)) )
//#endif
//	{
//		while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
//		{
//			AlbumEntity albumInfo;
//
//			albumInfo.setPK(g_pDllsWrapper->sqlite3_column_int(stmt, 0));
//			albumInfo.setCachedCount(g_pDllsWrapper->sqlite3_column_int(stmt, 1));
//			albumInfo.setVideoCount(g_pDllsWrapper->sqlite3_column_int(stmt, 3));
//
//			pBuf = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 4);
//			if (pBuf == NULL || pBuf[0] == '\0')
//				continue;
//			albumInfo.setTitle(pBuf);
//
//			pByteBuf = (BYTE*)g_pDllsWrapper->sqlite3_column_blob(stmt, 5);
//			if (pByteBuf != NULL)
//			{
//				albumInfo.setUuid(CUuid(pByteBuf));
//			}
//
//			albumInfo.setKind(g_pDllsWrapper->sqlite3_column_int(stmt, 6));
//
//			photoData->m_arrAlbums.push_back(albumInfo);
//		}
//		SAFE_sqlite_finalize(stmt);
//	}

	//for (UINT i = 0; i < photoData->m_arrAlbums.size(); i++)
	//{
	//	AlbumEntity& albumInfo = photoData->m_arrAlbums[i];
	//	char szQuery[MAX_FNAME] = {0};
	//	_snprintf(szQuery, sizeof(szQuery), 
	//		iosVersion == VER_IOS5 ?
	//		"SELECT Z_PK \
	//		FROM Z_6ASSETS as a, ZGENERICASSET as b \
	//		WHERE a.Z_11ASSETS = b.Z_PK AND a.Z_6ALBUMS = %d ORDER BY ZUUID" 
	//		:( iosVersion == VER_IOS6 ?
	//		"SELECT Z_PK \
	//		FROM Z_8ASSETS as a, ZGENERICASSET as b \
	//		WHERE a.Z_14ASSETS = b.Z_PK AND a.Z_8ALBUMS = %d ORDER BY ZUUID" 
	//		:( iosVersion == VER_IOS7 ?
	//		"SELECT Z_PK \
	//		FROM Z_11ASSETS as a, ZGENERICASSET as b \
	//		WHERE a.Z_17ASSETS = b.Z_PK AND a.Z_11ALBUMS = %d ORDER BY ZUUID" 
	//		: NULL) )
	//		, albumInfo.getPK());

	//	retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
	//		szQuery,
	//		-1,
	//		&stmt,
	//		0);

	//	if ( stmt == NULL )
	//	{
	//		_snprintf(szQuery, sizeof(szQuery), 
	//			iosVersion == VER_IOS5 ?
	//			"SELECT Z_PK \
	//			FROM Z_6ASSETS as a, ZGENERICASSET as b \
	//			WHERE a.Z_11ASSETS = b.Z_PK AND a.Z_6ALBUMS = %ld ORDER BY ZUUID" 
	//			:( iosVersion == VER_IOS6 ?
	//			"SELECT Z_PK \
	//			FROM Z_8ASSETS as a, ZGENERICASSET as b \
	//			WHERE a.Z_14ASSETS = b.Z_PK AND a.Z_8ALBUMS = %ld ORDER BY ZUUID" 
	//			:( iosVersion == VER_IOS7 ?
	//			"SELECT Z_PK \
	//			FROM Z_11ASSETS as a, ZGENERICASSET as b \
	//			WHERE a.Z_17ASSETS = b.Z_PK AND a.Z_11ALBUMS = %ld ORDER BY ZUUID" 
	//			: NULL) )
	//			, albumInfo.getPK());

	//		retcode = g_pDllsWrapper->sqlite3_prepare(photoDb,
	//			szQuery,
	//			-1,
	//			&stmt,
	//			0);
	//	}

	//	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	//	{
	//		int z_pk = g_pDllsWrapper->sqlite3_column_int(stmt, 0);
	//		for (UINT i = 0; i < photoData->m_arrPhotos.size(); i++)
	//		{
	//			if (z_pk == photoData->m_arrPhotos[i].getPK())
	//			{
	//				albumInfo.AddPhoto(photoData->m_arrPhotos[i].getUUID());
	//				break;
	//			}
	//		}
	//	}

	//	SAFE_sqlite_finalize(stmt);
	//}

	//AlbumEntity allPhotos;

	//allPhotos.setTitle("All photoData");

	//allPhotos.setUuid(CUuid(DEFAULT_ALBUM_ID));

	//for (UINT i = 0; i < photoData->m_arrPhotos.size(); i++)
	//{
	//	const PhotoEntity& photoInfo = photoData->m_arrPhotos[i];
	//	if (photoInfo.getUUID().get() == NULL)
	//		continue;
	//	allPhotos.AddPhoto(photoInfo.getUUID());
	//}

// 	allPhotos.setCachedCount(allPhotos.getPhotosCount());
// 	photoData->m_arrAlbums.insert(photoData->m_arrAlbums.begin(), allPhotos);

	g_pDllsWrapper->sqlite3_close(photoDb);
	return ERR_OK;
}
