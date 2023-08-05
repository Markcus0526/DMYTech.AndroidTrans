#include "stdafx.h"
#include "DllsWrapper.h"
#include "CommonData.h"
#include "DllsWrapper.h"
#include "MobileDeviceWrapper.h"

class my_callback_info
{
public:
	void** device;
	UINT connect_info;
};

#define RETURN_WITH_MALLOC(x) do{ \
	char * ret = x;\
	if ( !ret ) return NULL;\
	char * pszReturn = NULL;\
	size_t stSize = strlen(ret) + sizeof(char);\
	pszReturn = (char*)::CoTaskMemAlloc(stSize);\
	strcpy_s(pszReturn, stSize,ret);\
	free(ret);\
	return pszReturn;}while(0)



std::vector<CMobileDeviceWrapper*>	g_pDeviceLists;
 
void deviceNotificationCallback(am_device_notification_callback_info* info, int code)
{
 	my_callback_info* my_info = (my_callback_info*) info;
 	UINT64 size;
 	__CFString* dev_str;
 	CMobileDeviceWrapper *pDeviceWrapper;
 	int inserted_flag;
 
 	g_pDllsWrapper->AMDeviceRetain(*(DWORD *)info);
 	if (my_info == NULL)
 		return;
 
 	int device_type = g_pDllsWrapper->AMDeviceGetInterfaceType(my_info->device);
 	// 1 : IPad, 2:IPOD, 
 	if(device_type == 1)
 	{
 		dev_str = g_pDllsWrapper->AMDeviceCopyDeviceIdentifier(my_info->device);
 		if(my_info->connect_info == 1)
 		{
 			// Connected device;
 			pDeviceWrapper = new CMobileDeviceWrapper();
 
 			pDeviceWrapper->initIOSHelper();
 			pDeviceWrapper->m_Device = my_info->device;
 			inserted_flag = 0;
 
 			if(pDeviceWrapper->connectToDevice(true))
 			{
 				//detailDataBuild();
 				//pDeviceWrapper->InstallProxyService();
 
 				for(int i = 0; i < g_pDeviceLists.size(); i++)
 				{
 					if( strcmp(g_pDeviceLists[i]->getDeviceSerial(), pDeviceWrapper->getDeviceSerial()) == 0 )
 					{
 						inserted_flag = 1;
 						break;
 					}
 				}
 
 				if(inserted_flag == 0)
 				{
 					g_pDeviceLists.push_back(pDeviceWrapper);
 				}
 				else
 				{
 					delete pDeviceWrapper;
 				}
 			}
 		}
 		else if(my_info->connect_info == 2) // disconnect
 		{
 			//g_removeDevice = true;
 			for (int i = 0; i < g_pDeviceLists.size(); i ++)
 			{
 				if (g_pDeviceLists[i]->m_Device == my_info->device)
 				{
					SAFE_DELETE(g_pDeviceLists[i]);
 					g_pDeviceLists.erase(g_pDeviceLists.begin() + i);
 					break;
 				}
 			}
 		}
 	}
}


CMobileDeviceWrapper *GetDeviceWrapper(WCHAR *deviceSerial)
{
	char strUtf8[MAX_STR];
	for ( int i = 0; i < g_pDeviceLists.size(); i++ )
	{
		if (safe_strcmp(get_utf8_from_unic(deviceSerial, strUtf8) ? strUtf8 : NULL, g_pDeviceLists[i]->getDeviceSerial()) == 0)
			return g_pDeviceLists[i];
	}
	return NULL;
}

extern "C"
{
	_declspec(dllexport) int GetNumDevices()
	{
		return g_pDeviceLists.size();
	}

	_declspec(dllexport) BOOL StartAndRegisterService()
	{
		am_device_notification* device_notification = NULL;

		CDllsWrapper::getDllsWrapper();
		if (g_pDllsWrapper->AMDeviceNotificationSubscribe(deviceNotificationCallback, 0, 0, 0, &device_notification) != NULL)
			return FALSE;

		return TRUE;
	}

	_declspec(dllexport) void FreeDeviceWrapper()
	{
		for ( int i = 0; i < g_pDeviceLists.size(); i++ )
		{
			SAFE_DELETE(g_pDeviceLists[i]);
		}
		g_pDeviceLists.clear();
	}



	_declspec(dllexport) WCHAR* GetDeviceSerial(int nIndex)
	{
		static WCHAR wstr[MAX_TIMELEN];
		if ( nIndex >= g_pDeviceLists.size() )
			return NULL;
		
		return get_Unic_from_utf8(g_pDeviceLists[nIndex]->getDeviceSerial(), wstr) ? wstr : NULL;
	}

	_declspec(dllexport) WCHAR* GetDeviceName(int nIndex)
	{
		static WCHAR wstr[MAX_TIMELEN];
		if ( nIndex >= g_pDeviceLists.size() )
			return NULL;

		return get_Unic_from_utf8(g_pDeviceLists[nIndex]->getDeviceName(), wstr) ? wstr : NULL;
	}

	_declspec(dllexport) WCHAR* GetiOSVersion(WCHAR *deviceSerial)
	{
		static WCHAR wstr[MAX_TIMELEN];
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);

		if ( pDeviceWrapper )
			return get_Unic_from_utf8(pDeviceWrapper->getProductVersion(), wstr) ? wstr : NULL;

		return NULL;
	}

	_declspec(dllexport) WCHAR* GetDeviceModel(WCHAR *deviceSerial)
	{
		static WCHAR wstr[MAX_FNAME];
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);

		if ( pDeviceWrapper )
			return get_Unic_from_utf8(pDeviceWrapper->getDeviceModelNumber(), wstr) ? wstr : NULL;

		return NULL;
	}

// 	_declspec(dllexport) WCHAR* GetFSTotalSize(WCHAR *deviceSerial)
// 	{		
// 		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
// 
// 		char bufRet[MAX_STRING_BUF];
// 
// 		if ( pDeviceWrapper )
// 		{
// 			pDeviceWrapper->convertBytesToHumanReadable(pDeviceWrapper->getFSTotalBytes(), (char*)bufRet, sizeof(bufRet));
// 			return get_Unic_from_utf8(bufRet);
// 		}
// 
// 		return NULL;
// 	}
// 
// 	_declspec(dllexport) WCHAR* GetFSUsedSize(WCHAR *deviceSerial)
// 	{
// 		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
// 
// 		char bufRet[MAX_STRING_BUF];
// 
// 		if ( pDeviceWrapper )
// 		{
// 			
// 			pDeviceWrapper->convertBytesToHumanReadable(
// 				pDeviceWrapper->getFSTotalBytes() - pDeviceWrapper->getFSFreeBytes()
// 				, (char*)bufRet
// 				, sizeof(bufRet));
// 			return get_Unic_from_utf8(bufRet);
// 		}
// 
// 		return NULL;
// 	}

	_declspec(dllexport) unsigned long GetFSTotalSize(WCHAR *deviceSerial)
	{		
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);

		if ( pDeviceWrapper )
		{
			return (unsigned long)pDeviceWrapper->getFSTotalBytes();
		}

		return 0;
	}

	_declspec(dllexport) unsigned __int64 GetFSUsedSize(WCHAR *deviceSerial)
	{
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);

		if ( pDeviceWrapper )
		{
			unsigned __int64 totalBytes = pDeviceWrapper->getFSTotalBytes();
			unsigned __int64 freeBytes = pDeviceWrapper->getFSFreeBytes();
			unsigned __int64 usedBytes = (totalBytes - freeBytes);
			return usedBytes;
		}

		return 0;
	}

	_declspec(dllexport) WCHAR* GetDeviceCpu(WCHAR *deviceSerial)
	{
		WCHAR wstr[MAX_STR];
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			return get_Unic_from_utf8(pDeviceWrapper->getDeviceCpuArchitecture(), wstr) ? wstr : NULL;
		}

		
		return NULL;
	}

	_declspec(dllexport) BOOL GetDeviceExistSIM(WCHAR *deviceSerial)
	{
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			if ( pDeviceWrapper->m_ICCID )
				return TRUE ;
			else
				return FALSE;
		}

		return FALSE;
	}

	_declspec(dllexport) BOOL GetDeviceIsJailBreak(WCHAR *deviceSerial)
	{
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			if ( pDeviceWrapper->isDeviceJailbroken() )
				return TRUE ;
			else
				return FALSE;
		}

		return FALSE;
	}

	_declspec(dllexport) int GetDeviceBatteryLevel(WCHAR *deviceSerial)
	{
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			return pDeviceWrapper->getBatteryCurrentCapacity();
		}

		return false;
	}


	_declspec(dllexport) int LoadAppInfo(WCHAR *deviceSerial)
	{
		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			if ( ERR_OK == pDeviceWrapper->LoadAppData() )
			{
				return pDeviceWrapper->apps->getCount();
			}
		}
		return false;
	}

	struct AppInfo
	{
		WCHAR *name;
		char *version;
	};


	_declspec(dllexport) AppInfo GetAppInfo(WCHAR *deviceSerial, int nIndex)
	{
		WCHAR wstr[MAX_STR];
		static AppInfo appInfo;
		appInfo.name = NULL;
		appInfo.version = NULL;

		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			if ( nIndex < pDeviceWrapper->apps->getCount() )
			{
				appInfo.name = (WCHAR*)get_Unic_from_utf8(pDeviceWrapper->apps->m_entities[nIndex]->GetName(), wstr) ? wstr : NULL;
				appInfo.version = pDeviceWrapper->apps->m_entities[nIndex]->GetVersion();
			}
		}
		return appInfo;
	}

	_declspec(dllexport) int LoadToDevice(WCHAR *deviceSerial, WCHAR *sqlDBPath)
	{
		sqlite3 *myDb = NULL;

		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			SAFE_FREE(pDeviceWrapper->m_loadSqlPath);
			pDeviceWrapper->m_loadSqlPath = _wcsdup(sqlDBPath);
			pDeviceWrapper->m_StatusWorking.workID = WNONE;
			pDeviceWrapper->m_StatusWorking.percent = 0;

			CreateThread(0, 0, LoadToDeviceThread, (LPVOID)pDeviceWrapper, 0, 0);
		}
		

		return TRUE;
	}
	
	_declspec(dllexport) WORKINGINFO GetLoadStatus(WCHAR *deviceSerial)
	{
		static WORKINGINFO loadInfo;
		memset(&loadInfo, 0, sizeof(WORKINGINFO));

		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			pDeviceWrapper->GetLoadStatus(&loadInfo);
		}
		
		return loadInfo;
	}

	_declspec(dllexport) int ReadFromDevice(WCHAR *deviceSerial, WCHAR *sqlDBPath, WCHAR *dataPath
		, int bContacts
		, int bNotes
		, int bMusics
		, int bMovie
		, int bPhoto
		, int bSms
		, int bApp		)
	{
		sqlite3 *myDb = NULL;

		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		if ( pDeviceWrapper )
		{
			SAFE_FREE(pDeviceWrapper->m_loadSqlPath);
			pDeviceWrapper->m_loadSqlPath = _wcsdup(sqlDBPath);
			SAFE_FREE(pDeviceWrapper->m_dataPath);
			pDeviceWrapper->m_dataPath = _wcsdup(dataPath);

			pDeviceWrapper->m_StatusWorking.workID = WNONE;
			pDeviceWrapper->m_StatusWorking.percent = 0;

			pDeviceWrapper->m_flagsRead.bContacts	= bContacts;
			pDeviceWrapper->m_flagsRead.bNotes		= bNotes;
			pDeviceWrapper->m_flagsRead.bMusics		= bMusics;
			pDeviceWrapper->m_flagsRead.bMovie		= bMovie;
			pDeviceWrapper->m_flagsRead.bPhoto		= bPhoto;
			pDeviceWrapper->m_flagsRead.bSms		= bSms;
			pDeviceWrapper->m_flagsRead.bApp		= bApp;

			CreateThread(0, 0, ReadFromDeviceThread, (LPVOID)pDeviceWrapper, 0, 0);
			return TRUE;
		}

		return FALSE;
	}

	_declspec(dllexport) TOTALCOUNTSINFO GetCountsFromDevice(WCHAR *deviceSerial)
	{
		static TOTALCOUNTSINFO countsInfo;
		memset(&countsInfo, 0, sizeof(TOTALCOUNTSINFO));

		CMobileDeviceWrapper *pDeviceWrapper = GetDeviceWrapper(deviceSerial);
		pDeviceWrapper->ReadCountsFromDevice(&countsInfo);
		return countsInfo;
	}

}