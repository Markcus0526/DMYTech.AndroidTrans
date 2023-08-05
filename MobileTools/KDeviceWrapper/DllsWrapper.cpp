#include "stdafx.h"

#ifdef NOMINMAX
#include <windows.h>
#else
#define NOMINMAX
#include <windows.h>
#undef NOMINMAX
#endif

#include "DllsWrapper.h"
#include<stdio.h>

CDllsWrapper		*g_pDllsWrapper = NULL;


unsigned int CDllsWrapper::m_offsetItoolsCode = 0;
GetFileInfo_ITools CDllsWrapper::m_FuncGetFileInfoKey = NULL;

void GetStaticITunesAddress(LPCWSTR strVersion, ADDRESSES_ITUNES *p_addr_itunes);
void GetStaticAirTrafficAddress(LPCWSTR lpFilePath, ADDRESSES_AIRTRAFFIC *p_addr_airtraffic);
bool GetITunesAddressByFileKey(LPCWSTR lpFilePath, ADDRESSES_ITUNES *p_addr_itunes);
bool GetAirTrafficAddressByFileKey(LPCWSTR lpFilePath, ADDRESSES_AIRTRAFFIC *p_addr_airtraffic);

CDllsWrapper::CDllsWrapper()
{
	if ( !m_offsetItoolsCode )
		ReConstruct_IToolsBinary(&m_offsetItoolsCode);

	if ( !m_FuncGetFileInfoKey )
		m_FuncGetFileInfoKey = (GetFileInfo_ITools)(m_offsetItoolsCode + 0x454DB0);

	m_FuncGetCigKey = NULL;
	m_FuncSetGrappaValue = NULL;
	m_FuncGetGrappaKey = NULL;
	isSuccessLoad = LoadFunctions();

	m_HinstXKCR = 0;

	m_FuncCreateIXKCR = NULL;
	itunesVersion = NULL;
}

CDllsWrapper::~CDllsWrapper()
{
	FreeFunctions();
}

int CDllsWrapper::LoadFunctions()
{
	HMODULE myHinstLib1 = NULL ,myHinstLib2 = NULL, myHinstLib3 = NULL;
	int k;
	char* commonPath;
	char *str;
	char pathVal[MAX_STR], pathBuf[MAX_FNAME];	
	char *mobilePath = NULL, *itunesPath = NULL;
	MEMSET_ALL_ZERO(pathVal);
	MEMSET_ALL_ZERO(pathBuf);
	size_t length;
	_dupenv_s(&commonPath,&length,"COMMONPROGRAMFILES(x86)");
	if(!commonPath)
		_dupenv_s(&commonPath,&length,"COMMONPROGRAMFILES");
	_dupenv_s(&str,&length,"Path");
	strcpy_s(pathVal,MAX_STR,"Path=");
	k=safe_strlen(str);
	if(k>0)
	{
		strcat_s(pathVal,MAX_STR,str);
		if(str[k-1]!=';')
			strcat_s(pathVal,MAX_STR,";");
	}
		
	//_asm { int 3 }

	if ( GetMobileDeviceSupportPathA(pathBuf, MAX_FNAME) )
	{
		strcat_s(pathVal,MAX_STR,pathBuf);
		strcat_s(pathVal,MAX_STR,";");
		//mobilePath = new char[safe_strlen(pathBuf) + 20];
		//safe_strcpy(mobilePath, pathBuf);
	}

	if ( GetAppleApplicationSupportPathA(pathBuf, MAX_FNAME) )
	{
		strcat_s(pathVal,MAX_STR,pathBuf);
		strcat_s(pathVal,MAX_STR,";");

		char sqlPath[MAX_STR];
		sprintf_s(sqlPath, MAX_STR, "%ssqlite3.dll", pathBuf);
		myHinstLib3 = LoadLibraryA(sqlPath);
	}
	if ( GetiTunesPathA(pathBuf, MAX_FNAME) )
	{
		strcat_s(pathVal,MAX_STR,pathBuf);
		//itunesPath = new char[safe_strlen(pathBuf) + 20];
		//safe_strcpy(itunesPath, pathBuf);
	}
		
	FILE *fp = fopen("C:\\1.txt", "wb");
	if ( fp )
	{
		fwrite(pathVal, strlen(pathVal), 1, fp);
		fclose(fp);
	}
	else
		length = GetLastError();

	_putenv(pathVal);
	free(commonPath);
	free(str);

	//LoadLibrary("ASL.dll");
	//LoadLibrary("pthreadVC2.dll");
	//LoadLibrary("objc.dll");
	//LoadLibrary("zlib1.dll");
	//LoadLibrary("libdispatch.dll");
	//LoadLibrary("icudt46.dll");
	//LoadLibrary("libicuuc.dll");
	//LoadLibrary("libicuin.dll");
	//LoadLibrary("libxml2.dll");

	myHinstLib1 = LoadLibraryA("iTunesMobileDevice.dll");

	//MessageBoxA(NULL, "Load iTunesMobileDevice.dll", "Fail!", MB_OK);

	//	myHinstLib1 = LoadLibrary("C:\\Program Files (x86)\\Common Files\\Apple\\Mobile Device Support\\iTunesMobileDevice.dll");
	if(myHinstLib1)
	{
		AMDeviceConnect = (AMDeviceConnectFunc) GetProcAddress(myHinstLib1, "AMDeviceConnect");
		AMDeviceRetain = (AMDeviceRetainFunc) GetProcAddress(myHinstLib1, "AMDeviceRetain");	
		AMDeviceSetValue = (AMDeviceSetValueFunc) GetProcAddress(myHinstLib1, "AMDeviceSetValue");	

		AMDeviceDisconnect = (AMDeviceConnectFunc) GetProcAddress(myHinstLib1, "AMDeviceDisconnect");
		AMDeviceNotificationSubscribe=(AMDeviceNotificationSubscribeFunc)GetProcAddress(myHinstLib1, "AMDeviceNotificationSubscribe"); 
		AMDeviceGetInterfaceType=(AMDeviceGetInterfaceTypeFunc)GetProcAddress(myHinstLib1, "AMDeviceGetInterfaceType");
		AMDeviceCopyDeviceIdentifier = (AMDeviceCopyDeviceIdentifierFunc)GetProcAddress(myHinstLib1, "AMDeviceCopyDeviceIdentifier");
		AMDeviceCopyValue = (AMDeviceCopyValueFunc)GetProcAddress(myHinstLib1, "AMDeviceCopyValue"); 
		AMDeviceStartSession =  (AMDeviceStartSessionFunc)GetProcAddress(myHinstLib1, "AMDeviceStartSession"); 
		AMDeviceStopSession =  (AMDeviceStartSessionFunc)GetProcAddress(myHinstLib1, "AMDeviceStopSession"); 
		AMDeviceIsPaired =(AMDeviceStartSessionFunc)GetProcAddress(myHinstLib1, "AMDeviceIsPaired"); 
		AMDevicePair =(AMDeviceStartSessionFunc)GetProcAddress(myHinstLib1, "AMDevicePair"); 
		AMDeviceValidatePairing =(AMDeviceStartSessionFunc)GetProcAddress(myHinstLib1, "AMDeviceValidatePairing");
		AMDeviceSecureStartService=(AMDeviceSecureStartServiceFunc)GetProcAddress(myHinstLib1,"AMDeviceSecureStartService");
		AMDSecureObserveNotification=(AMDSecureObserveNotificationFunc)GetProcAddress(myHinstLib1,"AMDSecureObserveNotification");
		AMDSecureListenForNotifications=(AMDSecureListenForNotificationsFunc)GetProcAddress(myHinstLib1,"AMDSecureListenForNotifications");
		AMDSecureShutdownNotificationProxy=(AMDSecureShutdownNotificationProxyFunc)GetProcAddress(myHinstLib1,"AMDSecureShutdownNotificationProxy");
		AMDeviceStartService=(AMDeviceStartServiceFunc)GetProcAddress(myHinstLib1, "AMDeviceStartService");
		AMDeviceRelease=(AMDeviceReleaseFunc)GetProcAddress(myHinstLib1,"AMDeviceRelease");
		AMDeviceStartHouseArrestService=(AMDeviceStartHouseArrestServiceFunc)GetProcAddress(myHinstLib1,"AMDeviceStartHouseArrestService");
		AMDServiceConnectionGetSocket = (AMDServiceConnectionGetSocketFunc)GetProcAddress(myHinstLib1,"AMDServiceConnectionGetSocket");
		AFCConnectionOpen = (AFCConnectionOpenFunc)GetProcAddress(myHinstLib1, "AFCConnectionOpen");
		AFCConnectionClose=(AFCConnectionCloseFunc)GetProcAddress(myHinstLib1,"AFCConnectionClose");
		AFCDirectoryCreate=(AFCDirectoryCreateFunc)GetProcAddress(myHinstLib1,"AFCDirectoryCreate");
		AFCDirectoryOpen=(AFCDirectoryOpenFunc)GetProcAddress(myHinstLib1,"AFCDirectoryOpen");
		AFCDirectoryRead=(AFCDirectoryReadFunc)GetProcAddress(myHinstLib1,"AFCDirectoryRead");
		AFCDirectoryClose=(AFCDirectoryCloseFunc)GetProcAddress(myHinstLib1,"AFCDirectoryClose");
		AFCFileInfoOpen=(AFCFileInfoOpenFunc)GetProcAddress(myHinstLib1,"AFCFileInfoOpen");
		AFCKeyValueRead=(AFCKeyValueReadFunc)GetProcAddress(myHinstLib1,"AFCKeyValueRead");
		AFCKeyValueClose=(AFCKeyValueCloseFunc)GetProcAddress(myHinstLib1,"AFCKeyValueClose");
		AFCDeviceInfoOpen=(AFCDeviceInfoOpenFunc)GetProcAddress(myHinstLib1,"AFCDeviceInfoOpen");
		AFCRenamePath=(AFCRenamePathFunc)GetProcAddress(myHinstLib1,"AFCRenamePath");
		AFCRemovePath=(AFCRemovePathFunc)GetProcAddress(myHinstLib1,"AFCRemovePath");
		AFCFileRefOpen=(AFCFileRefOpenFunc)GetProcAddress(myHinstLib1,"AFCFileRefOpen");
		AFCFileRefLock=(AFCFileRefLockFunc)GetProcAddress(myHinstLib1,"AFCFileRefLock");
		AFCFileRefUnlock=(AFCFileRefUnlockFunc)GetProcAddress(myHinstLib1,"AFCFileRefUnlock");
		AFCFileRefClose=(AFCFileRefCloseFunc)GetProcAddress(myHinstLib1,"AFCFileRefClose");
		AFCFileRefRead=(AFCFileRefReadFunc)GetProcAddress(myHinstLib1,"AFCFileRefRead");
		AFCFileRefWrite=(AFCFileRefWriteFunc)GetProcAddress(myHinstLib1,"AFCFileRefWrite");
		//rjw
		AFCFileRefSeek=(AFCFileRefSeekFunc)GetProcAddress(myHinstLib1,"AFCFileRefSeek");
		AFCFileRefTell=(AFCFileRefTellFunc)GetProcAddress(myHinstLib1,"AFCFileRefTell");
		//--

		AMDServiceConnectionGetSecureIOContext = (AMDServiceConnectionGetSecureIOContextFunc)GetProcAddress(myHinstLib1, "AMDServiceConnectionGetSecureIOContext");

	}else
	{		
		FreeLibrary(myHinstLib2);
		m_HinstLib2 = NULL;		
		FreeLibrary(myHinstLib3);
		m_HinstLib2 = NULL;		
		TRACE(traceAppMsg, 0, "RJW Failed to load iTunesMobileDevice.dll\n");
		return ITUNE_MOBILE_DEVICE_DLL_NOT_EXIST;
	}

	myHinstLib3 = LoadLibraryA("SQLite3.dll"); 
	if(myHinstLib3)
	{
		sqlite3_open=(sqlite3_open_func)GetProcAddress(myHinstLib3,"sqlite3_open");
		sqlite3_open16=(sqlite3_open16_func)GetProcAddress(myHinstLib3,"sqlite3_open16");
		sqlite3_close=(sqlite3_close_func)GetProcAddress(myHinstLib3,"sqlite3_close");
		sqlite3_prepare=(sqlite3_prepare_func)GetProcAddress(myHinstLib3,"sqlite3_prepare");
		sqlite3_step=(sqlite3_step_func)GetProcAddress(myHinstLib3,"sqlite3_step");
		sqlite3_column_int=(sqlite3_column_int_func)GetProcAddress(myHinstLib3,"sqlite3_column_int");
		sqlite3_column_int64=(sqlite3_column_int64_func)GetProcAddress(myHinstLib3,"sqlite3_column_int64");
		sqlite3_column_double=(sqlite3_column_double_func)GetProcAddress(myHinstLib3,"sqlite3_column_double");
		sqlite3_column_text=(sqlite3_column_text_func)GetProcAddress(myHinstLib3,"sqlite3_column_text");
		sqlite3_finalize=(sqlite3_finalize_func)GetProcAddress(myHinstLib3,"sqlite3_finalize");
		sqlite3_column_blob=(sqlite3_column_blob_func)GetProcAddress(myHinstLib3,"sqlite3_column_blob");
		sqlite3_column_bytes = (sqlite3_column_bytes_func)GetProcAddress(myHinstLib3, "sqlite3_column_bytes");
		sqlite3_exec = (sqlite3_exec_func)GetProcAddress(myHinstLib3, "sqlite3_exec");
	}
	else
	{
		TRACE(traceAppMsg, 0, "RJW Failed to load sqlite3.dll.\n");
		return SQLITE3_DLL_NOT_EXIST;
	}

	myHinstLib2 = LoadLibraryA("CoreFoundation.dll"); 
	if(myHinstLib2)
	{
		CFStringCreateWithCString = (CFStringCreateWithCStringFunc)GetProcAddress(myHinstLib2, "CFStringCreateWithCString"); 
		CFStringGetLength = (CFStringGetLengthFunc)GetProcAddress(myHinstLib2, "CFStringGetLength");
		CFStringGetMaximumSizeForEncoding = (CFStringGetMaximumSizeForEncodingFunc)GetProcAddress(myHinstLib2, "CFStringGetMaximumSizeForEncoding");
		CFRelease = (CFReleaseFunc)GetProcAddress(myHinstLib2, "CFRelease");
		CFStringGetCString = (CFStringGetCStringFunc)GetProcAddress(myHinstLib2, "CFStringGetCString");
		__CFStringMakeConstantString=(__CFStringMakeConstantStringFunc)GetProcAddress(myHinstLib2,"__CFStringMakeConstantString");
		CFStringCompare=(CFStringCompareFunc)GetProcAddress(myHinstLib2,"CFStringCompare");
		CFNumberGetValue=(CFNumberGetValueFunc)GetProcAddress(myHinstLib2,"CFNumberGetValue");
		CFBooleanGetValue=(CFBooleanGetValueFunc)GetProcAddress(myHinstLib2,"CFBooleanGetValue");
		CFShow=(CFShowFunc)GetProcAddress(myHinstLib2,"CFShow");
		CFDictionaryGetValue=(CFDictionaryGetValueFunc)GetProcAddress(myHinstLib2,"CFDictionaryGetValue");
		CFDictionarySetValue=(CFDictionarySetValueFunc)GetProcAddress(myHinstLib2,"CFDictionarySetValue");
		CFDictionaryGetKeysAndValues=(CFDictionarySetValueFunc)GetProcAddress(myHinstLib2,"CFDictionaryGetKeysAndValues");
		CFDictionaryCreateMutableCopy=(CFDictionaryCreateMutableCopyFunc)GetProcAddress(myHinstLib2,"CFDictionaryCreateMutableCopy");
		CFGetTypeID=(CFGetTypeIDFunc)GetProcAddress(myHinstLib2,"CFGetTypeID");
		CFStringGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFStringGetTypeID");
		CFAllocatorGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFAllocatorGetTypeID");
		CFArrayGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFArrayGetTypeID");
		CFAttributedStringGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFAttributedStringGetTypeID");
		CFBagGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFBagGetTypeID");
		CFBinaryHeapGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFBinaryHeapGetTypeID");
		CFBitVectorGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFBitVectorGetTypeID");
		CFBooleanGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFBooleanGetTypeID");
		CFBundleGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFBundleGetTypeID");
		CFCalendarGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFCalendarGetTypeID");
		CFCharacterSetGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFCharacterSetGetTypeID");
		CFDataGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFDataGetTypeID");
		CFDateFormatterGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFDateFormatterGetTypeID");
		CFDateGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFDateGetTypeID");
		CFDictionaryGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFDictionaryGetTypeID");
		CFDictionaryGetCount = (CFGetTypeIDFunc)GetProcAddress(myHinstLib2,"CFDictionaryGetCount");		
		CFErrorGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFErrorGetTypeID");	
		CFLocaleGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFLocaleGetTypeID");
		CFMessagePortGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFMessagePortGetTypeID");
		CFNotificationCenterGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFNotificationCenterGetTypeID");
		CFNullGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFNullGetTypeID");
		CFNumberFormatterGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFNumberFormatterGetTypeID");
		CFNumberGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFNumberGetTypeID");
		CFPlugInGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFPlugInGetTypeID");
		CFPlugInInstanceGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFPlugInInstanceGetTypeID");
		CFRunArrayGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFRunArrayGetTypeID");
		CFRunLoopGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFRunLoopGetTypeID");
		CFRunLoopObserverGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFRunLoopObserverGetTypeID");
		CFRunLoopSourceGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFRunLoopSourceGetTypeID");
		CFRunLoopTimerGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFRunLoopTimerGetTypeID");
		CFSetGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFSetGetTypeID");
		CFSocketGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFSocketGetTypeID");
		CFStorageGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFStorageGetTypeID");
		CFTimeZoneGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFTimeZoneGetTypeID");
		CFTreeGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFTreeGetTypeID");
		CFTypeGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFTypeGetTypeID");
		CFURLEnumeratorGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFURLEnumeratorGetTypeID");
		CFURLGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFURLGetTypeID");
		CFUUIDGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFUUIDGetTypeID");
		CFWindowsNamedPipeGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFWindowsNamedPipeGetTypeID");
		CFWriteStreamGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFWriteStreamGetTypeID");
		CFXMLNodeGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFXMLNodeGetTypeID");
		CFXMLParserGetTypeID = (CFTypeIDFunc)GetProcAddress(myHinstLib2,"CFXMLParserGetTypeID");

		CFDataGetBytePtr = (CFGetDataBytePtrFunc)GetProcAddress(myHinstLib2, "CFDataGetBytePtr");
		CFDataGetLength = (CFGetDataLenFunc)GetProcAddress(myHinstLib2, "CFDataGetLength");

		CFArrayGetCount = (CFArrayGetCountFunc)GetProcAddress(myHinstLib2, "CFArrayGetCount");
		CFNumberGetByteSize = (CFArrayGetCountFunc)GetProcAddress(myHinstLib2, "CFNumberGetByteSize");
		CFNumberGetType = (CFArrayGetCountFunc)GetProcAddress(myHinstLib2, "CFNumberGetType");
		CFDateGetAbsoluteTime = (CFDateGetAbsoluteTimeFunc)GetProcAddress(myHinstLib2, "CFDateGetAbsoluteTime");
		
		CFArrayGetValueAtIndex = (CFArrayGetValueAtIndexFunc)GetProcAddress(myHinstLib2, "CFArrayGetValueAtIndex");
		kCFBooleanFalse = *(UINT*)GetProcAddress(myHinstLib2, "kCFBooleanFalse");
		kCFBooleanTrue = *(UINT*)GetProcAddress(myHinstLib2, "kCFBooleanTrue");
		
	}else
	{
		FreeLibrary(myHinstLib3);
		m_HinstLib3 = NULL;
		TRACE(traceAppMsg, 0, "RJW Failed to load CoreFoundation.dll.\n");
		return CORE_FOUNDATION_DLL_NOT_EXIST;
	}

	//myHinstLib1 = LoadLibrary("C:\\Program Files (x86)\\Common Files\\Apple\\Mobile Device Support\\iTunesMobileDevice.dll");
	//myHinstLib1 = LoadLibraryA("libxml2.dll");



	m_HinstLib1=(int)myHinstLib1;
	m_HinstLib2=(int)myHinstLib2;
	m_HinstLib3=(int)myHinstLib3;
	m_HinstXKCR=0;

	return DLL_LOAD_OK;
}

int CDllsWrapper::Load_IXKCRDll()
{

	if ( m_FuncCreateIXKCR != NULL )
		return DLL_LOAD_OK;

	m_HinstXKCR = (int)LoadLibraryA("XKCR.dll");

	if (!m_HinstXKCR)
		return DLL_LOAD_FAIL;

	m_FuncCreateIXKCR = (CreateIXKCR_Func) GetProcAddress((HMODULE)m_HinstXKCR, "CreateIXKCR");
	
	if ( NULL != m_FuncCreateIXKCR )
		return DLL_LOAD_OK;

	FreeLibrary((HMODULE)m_HinstXKCR);
	m_HinstXKCR = 0;
	return DLL_LOAD_FAIL;
}

#include "itdb.h"

int	CDllsWrapper::Load_iTunesDll()
{
	HMODULE hAirTraffic, hiTunes;
	int k;
	char* commonPath;
	char *str;
	char pathVal[MAX_STR], pathBuf[MAX_FNAME];	
	char *mobilePath = NULL, *itunesPath = NULL;

	if ( m_FuncGetCigKey != NULL )
		return DLL_LOAD_OK;

	MEMSET_ALL_ZERO(pathVal);
	MEMSET_ALL_ZERO(pathBuf);
	size_t length;
	_dupenv_s(&commonPath,&length,"COMMONPROGRAMFILES(x86)");
	if(!commonPath)
		_dupenv_s(&commonPath,&length,"COMMONPROGRAMFILES");
	_dupenv_s(&str,&length,"Path");
	strcpy_s(pathVal,MAX_STR,"Path=");
	k=safe_strlen(str);
	if(k>0)
	{
		strcat_s(pathVal,MAX_STR,str);
		if(str[k-1]!=';')
			strcat_s(pathVal,MAX_STR,";");
	}

	if ( GetMobileDeviceSupportPathA(pathBuf, MAX_FNAME) )
	{
		strcat_s(pathVal,MAX_STR,pathBuf);
		strcat_s(pathVal,MAX_STR,";");
		mobilePath = new char[safe_strlen(pathBuf) + 20];
		safe_strcpy(mobilePath, pathBuf);
	}
	if ( GetAppleApplicationSupportPathA(pathBuf, MAX_FNAME) )
	{
		strcat_s(pathVal,MAX_STR,pathBuf);
		strcat_s(pathVal,MAX_STR,";");
	}
	if ( GetiTunesPathA(pathBuf, MAX_FNAME) )
	{
		strcat_s(pathVal,MAX_STR,pathBuf);
		itunesPath = new char[safe_strlen(pathBuf) + 20];
		safe_strcpy(itunesPath, pathBuf);
	}
	
	int nRet = _putenv(pathVal);
	free(commonPath);
	free(str);
	ADDRESSES_ITUNES addrs_itunes;
	memset(&addrs_itunes, 0, sizeof(ADDRESSES_ITUNES));
	ADDRESSES_AIRTRAFFIC addrs_airtraffic;
	memset(&addrs_airtraffic, 0, sizeof(ADDRESSES_AIRTRAFFIC));

//#if 1
//	DWORD dwSize = 0;
//	void *pCont = NULL;
//	int nCont = GetFP("C:\\Users\\rjw\\AppData\\Roaming\\Microsoft\\Crypto\\RSA\\S-1-5-21-3610715037-105251964-1063462014-1000\\d47d18945c88f4a46ed3dcfb7d22441e_4c5fadd4-66cf-412e-9e1b-8d30ce23ff74", &pCont);
//
//	if ( zlib_inflate(NULL, (gchar*)pCont, nCont, (gsize*)&dwSize) == 0 )
//	{
//		char *outbuf = (char*)(malloc(dwSize));
//		if ( zlib_inflate(outbuf, (gchar*)pCont, nCont, (gsize*)&dwSize) == 0 )
//		{	
//			SetFP("D:\\addre.txt", outbuf, dwSize);
//		}
//	}
//#endif
	if ( itunesPath && mobilePath )
	{
		lstrcatA(itunesPath, "iTunes.dll");
		WCHAR *itunesPathW = GetWC(itunesPath);
		SAFE_DELETE(itunesPath);
		//GetV
		
		if ( !GetFileVersion(itunesPathW, &itunesVersion) )
			return 0;
				
		GetStaticITunesAddress(itunesVersion, &addrs_itunes);
		//SAFE_FREE(strVersion);


		lstrcatA(mobilePath, "AirTrafficHost.dll");
		WCHAR *mobilePathW = GetWC(mobilePath);
		SAFE_DELETE(mobilePath);
		GetStaticAirTrafficAddress(mobilePathW, &addrs_airtraffic);

		if ( !addrs_itunes.v129 || !addrs_airtraffic.v142 )
		{
			if ( !GetITunesAddressByFileKey(itunesPathW, &addrs_itunes)
			|| !GetAirTrafficAddressByFileKey(mobilePathW, &addrs_airtraffic) )
			{
				TRACE(traceAppMsg, 0, "RJW iTunes %s is not supported.\n", itunesVersion);
				ExitProcess(0);
			}
		}
		SAFE_DELETE(itunesPathW);		
		SAFE_DELETE(mobilePathW);

		m_FuncGetCigKey = NULL;
		m_FuncGetGrappaKey = NULL;
		m_FuncSetGrappaValue = NULL;

		if ( hAirTraffic = LoadLibraryA("AirTrafficHost.dll") )
		{
			if ( hiTunes = LoadLibraryA("iTunes.dll") )
			{				
				if ( addrs_itunes.v131 )
					m_FuncGetCigKey = (Get_Cig_Key_Func)((DWORD)hiTunes + addrs_itunes.v129);

				if ( addrs_airtraffic.v142 )
					m_FuncGetGrappaKey = (Get_Grappa_Key_Func)((DWORD)hAirTraffic + addrs_airtraffic.v142);
				if ( addrs_airtraffic.v143 )
					m_FuncSetGrappaValue = (Set_Grappa_Value)((DWORD)hAirTraffic + addrs_airtraffic.v143);
			}
		}
	}
	else
	{
		TRACE(traceAppMsg, 0, "RJW Please re-install iTunes. Fatal exit.\n");
		ExitProcess(0);
	}

	return DLL_LOAD_OK;
}
void CDllsWrapper::FreeFunctions()
{
	if(m_HinstLib1)
		FreeLibrary((HINSTANCE)m_HinstLib1);
	if(m_HinstLib2)
		FreeLibrary((HINSTANCE)m_HinstLib2);
	if(m_HinstLib3)
		FreeLibrary((HINSTANCE)m_HinstLib3);
	if ( m_HinstXKCR)
		FreeLibrary((HINSTANCE)m_HinstXKCR);

	SAFE_FREE(itunesVersion);
}

// void CDllsWrapper::CallSystemCBDll()
// {
// 	char modPath[MAX_FNAME];
// 	bool bLoadSystemDll = false;
// 
// 	if ( Is64bitOS() )
// 		GetSystemWow64DirectoryA(modPath, MAX_FNAME);
// 	else 
// 		GetSystemDirectoryA(modPath, MAX_FNAME); 
// 	
// 	strcat(modPath, "\\");
// 	strcat(modPath, "cryptbase.dll");
// 
// 	if ( GetFP(modPath, NULL) <= 0 )
// 		return;
// 
// 	HMODULE hModCryptBase = GetModuleHandleA("cryptbase.dll");
// 	if ( hModCryptBase )
// 	{
// 		GetModuleFileNameA(hModCryptBase, modPath, MAX_FNAME);
// 		
// 		if ( strstr(MakeLower(modPath), "windows") )
// 			bLoadSystemDll = true;
// 		else
// 			FreeLibrary(hModCryptBase);
// 	}
// 
// 	if ( !bLoadSystemDll )
// 	{
// // 		GetModuleFileNameA(NULL, modPath, MAX_FNAME);
// // 		char *fName = GetFileNamePos(modPath);
// // 		strcpy(fName, "cryptbase.dll");
// 
// 		if ( !LoadLibraryA(modPath) )
// 			LoadLibraryA("cryptbase.dll");
// 	}
// }
// 
// void CDllsWrapper::CallSamDirDll()
// {
// 	char modPath[MAX_FNAME];
// 	bool bLoadSystemDll = false;
// 
// 	HMODULE hModCryptBase = GetModuleHandleA("cryptbase.dll");
// 	if ( hModCryptBase )
// 	{
// 		GetModuleFileNameA(hModCryptBase, modPath, MAX_FNAME);
// 		
// 		if ( strstr(MakeLower(modPath), "windows") )
// 		{
// 			FreeLibrary(hModCryptBase);
// 			bLoadSystemDll = true;
// 		}
// 	}
// 
// 	if ( bLoadSystemDll )
// 	{
// 		// 		GetModuleFileNameA(NULL, modPath, MAX_FNAME);
// 		// 		char *fName = GetFileNamePos(modPath);
// 		// 		strcpy(fName, "cryptbase.dll");
// 		GetModuleFileNameA(NULL, modPath, MAX_FNAME);
// 		*(char*)GetFileNamePos(modPath) = NULL;
// 		//strcat(modPath, "\\");
// 		strcat(modPath, "cryptbase.dll");
// 		LoadLibraryA(modPath);
// 	}
// }

bool CDllsWrapper::GetGrappaKey(BYTE* IN hostInfo, DWORD* IN a2, BYTE** OUT grappa, DWORD* OUT len)
{
	COND_RETURN(!m_FuncGetGrappaKey, false);
	OutPutStringToFile("GetGrappaKey 1");
	//CallSystemCBDll();
	m_FuncGetGrappaKey(hostInfo, a2, grappa, len);
	//CallSamDirDll();
	OutPutStringToFile("GetGrappaKey 2");
	return true;
}

bool CDllsWrapper::SetGrappaValue(DWORD IN grappaCKey, BYTE* IN grappaData, DWORD nLen)
{
	COND_RETURN(!m_FuncSetGrappaValue, false);
	//CallSystemCBDll();
	int nret = m_FuncSetGrappaValue(grappaCKey, grappaData, nLen);
	//CallSamDirDll();
	return true;
}

bool CDllsWrapper::GetCigKey(DWORD IN grappaCKey, BYTE* IN pSynclist, DWORD nLen, BYTE** OUT pCigContent, DWORD* OUT len)
{
	COND_RETURN(!m_FuncGetCigKey, false);
	//CallSystemCBDll();
	m_FuncGetCigKey(grappaCKey, pSynclist, nLen, pCigContent, len);
	//CallSamDirDll();
	return true;
}

HANDLE CDllsWrapper::CreateIXKCR()
{
	COND_RETURN(!m_FuncCreateIXKCR, 0);
	
	return m_FuncCreateIXKCR();
}

ADDRESSES_ITUNES itunes_10_5_0_142 = 
	{ 0xA819C0, 0xA42370, 0x9CF4D0, 0x9FFCD0, 0x9F9A40, 0x9FCB60, 0xA04CB0, 0xA09AB0, 0xA0C820, 0xA83F50,  0xA0E9E0 };
ADDRESSES_ITUNES itunes_10_5_1_42 = 
	{ 11135424, 10405072, 10875760, 10603728, 10578496, 10591072, 10624176, 10644144, 10655776, 11145040,  10664416 };
ADDRESSES_ITUNES itunes_10_5_2_11 = 
	{ 11147712, 10417360, 10888048, 10616016, 10590784, 10603360, 10636464, 10656432, 10668064, 11157328,  10676704 };
ADDRESSES_ITUNES itunes_10_5_3_3 = 
	{ 11151808, 10421456, 10892144, 10620112, 10594880, 10607456, 10640560, 10660528, 10672160, 11161424,  10680800 };
ADDRESSES_ITUNES itunes_10_6_0_40 = 
	{ 11178624, 10474704, 10928896, 10666112, 10642064, 10653504, 10686160, 10705648, 10716816, 11188416,  10724688 };
ADDRESSES_ITUNES itunes_10_6_1_7 = 
	{ 11178624, 10474704, 10928896, 10666112, 10642064, 10653504, 10686160, 10705648, 10716816, 11188416,  10724688 };
ADDRESSES_ITUNES itunes_10_6_3_25 = 
	{ 11247136, 10503376, 10976432, 10703744, 10678496, 10690928, 10723984, 10743552, 10756000, 11257312,  10764240 };	
ADDRESSES_ITUNES itunes_10_7_0_21 = 
	{ 11267056, 10507472, 10995968, 10714416, 10689232, 10702080, 10734864, 10754320, 10766608, 11276512,  10774672	};	
ADDRESSES_ITUNES itunes_11_0_0_163 = 
	{ 13942656, 14060768, 14234208, 14076960, 14068240, 13940416, 14013904, 14019264, 14024960, 13950688,  14022688 };
ADDRESSES_ITUNES itunes_11_0_1_12 = 
	{ 13987712, 14105824, 14279264, 14122016, 14113296, 13985472, 14058960, 14064320, 14070016, 13995744,  14067744 };		
ADDRESSES_ITUNES itunes_11_0_2_25__11_0_2_26 = 
	{ 14174096, 14196416, 14301600, 14288320, 14286000, 14196224, 14234512, 14238736, 14243648, 14178944,  14241536 };
ADDRESSES_ITUNES itunes_11_0_3_42 = 
	{ 0xDCB0D0, 0xDEF1D0, 0xDF5C00, 0xDE0070, 0xDF3CA0, 14646368, 14567216, 14571568, 14576880, 14468208,  14573520 };		

void GetStaticITunesAddress(LPCWSTR strVersion, ADDRESSES_ITUNES *p_addr_itunes)
{
// 	DWORD  v133 , v134, v131, v135, v136, v137, v138, v139, v140, v141, v142;
// 	v133 = v134 = v131 = v135 = v136 = v137 = v138 = v139 = v140 = v141 = v142 = 0;


	if ( !wcscmp(strVersion, L"10.5.0.142") )
		*p_addr_itunes = itunes_10_5_0_142;
	else if ( !wcscmp(strVersion, L"10.5.1.42") )
		*p_addr_itunes = itunes_10_5_1_42;
	else if ( !wcscmp(strVersion, L"10.5.2.11") )
		*p_addr_itunes = itunes_10_5_2_11;
	else if ( !wcscmp(strVersion, L"10.5.3.3") )
		*p_addr_itunes = itunes_10_5_3_3;
	else if ( !wcscmp(strVersion, L"10.6.0.40") )
		*p_addr_itunes = itunes_10_6_0_40;
	else if ( !wcscmp(strVersion, L"10.6.1.7") )
		*p_addr_itunes = itunes_10_6_1_7;
	else if ( !wcscmp(strVersion, L"10.6.3.25") )
		*p_addr_itunes = itunes_10_6_3_25;
	else if ( !wcscmp(strVersion, L"10.7.0.21") )
		*p_addr_itunes = itunes_10_7_0_21;
	else if ( !wcscmp(strVersion, L"11.0.0.163") )
		*p_addr_itunes = itunes_11_0_0_163;
	else if ( !wcscmp(strVersion, L"11.0.1.12") )
		*p_addr_itunes = itunes_11_0_1_12;
	else if ( !wcscmp(strVersion, L"11.0.2.25") || !wcscmp(strVersion, L"11.0.2.26") )
		*p_addr_itunes = itunes_11_0_2_25__11_0_2_26;
	else if ( !wcscmp(strVersion, L"11.0.3.42") )
		*p_addr_itunes = itunes_11_0_3_42;
	//else
	//	v134 = v131 = v135 = v136 = v137 = v138 = v139 = v140 = v141 = v142 = 0;
}

ADDRESSES_AIRTRAFFIC airtraffic_17_203_0_35__17_203_0_40 = {16832, 25264};
ADDRESSES_AIRTRAFFIC airtraffic_17_204_9_12 = {16800, 25232};
ADDRESSES_AIRTRAFFIC airtraffic_17_249_0_82 = {17104, 25536};
ADDRESSES_AIRTRAFFIC airtraffic_17_282_0_1__17_283_0_3__17_287_0_14 = {17248, 25680};

void GetStaticAirTrafficAddress(LPCWSTR lpFilePath, ADDRESSES_AIRTRAFFIC *p_addr_airtraffic)
{
	WCHAR *strVersion = NULL;
	GetFileVersion(lpFilePath, &strVersion);

	if ( !wcscmp(strVersion, L"17.203.0.35") 
		|| !wcscmp(strVersion, L"17.203.0.40") )
		*p_addr_airtraffic = airtraffic_17_203_0_35__17_203_0_40;
	else if ( !wcscmp(strVersion, L"17.204.9.12") )
		*p_addr_airtraffic = airtraffic_17_204_9_12;
	else if ( !wcscmp(strVersion, L"17.249.0.82") ) 
		*p_addr_airtraffic = airtraffic_17_249_0_82;
	else if ( !wcscmp(strVersion, L"17.282.0.1") 
		|| !wcscmp(strVersion, L"17.283.0.3") 
		|| !wcscmp(strVersion, L"17.287.0.14") )
		*p_addr_airtraffic = airtraffic_17_282_0_1__17_283_0_3__17_287_0_14;

	SAFE_FREE(strVersion);
}


bool GetFileInfoKey(LPCWSTR lpFilePath, LPSTR lpFileKey)
{
	HANDLE hfDll = NULL;
	HANDLE hMap = NULL;
	DWORD dwFileSize = 0;
	LPVOID pBufFile = NULL;
	BYTE workBuf[0x100];
	bool bRet = false;

	hfDll = CreateFileW(lpFilePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if ( hfDll != INVALID_HANDLE_VALUE )
	{
		dwFileSize = GetFileSize(hfDll, NULL);
		hMap = CreateFileMappingW(hfDll, NULL, PAGE_READONLY, 0, dwFileSize, NULL);
		if ( hMap )
		{
			pBufFile = MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, dwFileSize);			
			if ( pBufFile )
			{
				DWORD fInfoKey = CDllsWrapper::m_FuncGetFileInfoKey(workBuf, (BYTE*)pBufFile, dwFileSize);
				if ( fInfoKey )
				{
					sprintf_s(lpFileKey,
						SIZE_FILEKEY,
						"%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",
						*(BYTE*)(fInfoKey + 0x0),
						*(BYTE*)(fInfoKey + 0x1),
						*(BYTE*)(fInfoKey + 0x2),
						*(BYTE*)(fInfoKey + 0x3),
						*(BYTE*)(fInfoKey + 0x4),
						*(BYTE*)(fInfoKey + 0x5),
						*(BYTE*)(fInfoKey + 0x6),
						*(BYTE*)(fInfoKey + 0x7),
						*(BYTE*)(fInfoKey + 0x8),
						*(BYTE*)(fInfoKey + 0x9),
						*(BYTE*)(fInfoKey + 0xA),
						*(BYTE*)(fInfoKey + 0xB),
						*(BYTE*)(fInfoKey + 0xC),
						*(BYTE*)(fInfoKey + 0xD),
						*(BYTE*)(fInfoKey + 0xE),
						*(BYTE*)(fInfoKey + 0xF)
						);

					return true;
				}
				UnmapViewOfFile(pBufFile);
			}
			CloseHandle(hMap);
		}
		CloseHandle(hfDll);
	}	
	return bRet;
}

ITUNES_FILE_INFO itunes_info[] =
{
	{"4AEA86D022827507F7D1E8E96BA50AB3",
	0xA819C0, 0xA42370, 0x9CF4D0, 0x9FFCD0, 0x9F9A40, 0x9FCB60, 0xA04CB0, 0xA09AB0, 0xA0C820, 0xA83F50, 0xA0E9E0},
	{"140295DE85447A75E58698CF0ADEB9DE",
	0xA9E9C0, 0xA5F370, 0x9EC4D0, 0xA1CCD0, 0xA16A40, 0xA19B60, 0xA21CB0, 0xA26AB0, 0xA29820, 0xAA0F50, 0xA2B9E0},
	{"653818D4D8EB8C61DE4FEE946F22CDCB",
	0xAA19C0, 0xA62370, 0x9EF4D0, 0xA1FCD0, 0xA19A40, 0xA1CB60, 0xA24CB0, 0xA29AB0, 0xA2C820, 0xAA3F50, 0xA2E9E0},
	{"9A4EF0946CD8C48B50C7EFE98A27F8E9",
	0xAA29C0, 0xA63370, 0x9F04D0, 0xA20CD0, 0xA1AA40, 0xA1DB60, 0xA25CB0, 0xA2AAB0, 0xA2D820, 0xAA4F50, 0xA2F9E0},
	{"4D4B0BEA0A292E5F13EE414C601FF53C",
	0xAA9280, 0xA6C300, 0x9FD4D0, 0xA2C080, 0xA26290, 0xA28F40, 0xA30ED0, 0xA35AF0, 0xA38690, 0xAAB8C0, 0xA3A550},
	{"1208E938457245B126BE36FE5E28293E",
	0xAA9280, 0xA6C300, 0x9FD4D0, 0xA2C080, 0xA26290, 0xA28F40, 0xA30ED0, 0xA35AF0, 0xA38690, 0xAAB8C0, 0xA3A550},
	{"1A0DF0B941EE44AD531C169DE58D721B",
	0xAB9E20, 0xA77CB0, 0xA044D0, 0xA35380, 0xA2F0E0, 0xA32170, 0xA3A290, 0xA3EF00, 0xA41FA0, 0xABC5E0, 0xA43FD0},
	{"FF2C77DBB6A234110D8E1E5FB1180BFD",
	0xABEBF0, 0xA7C900, 0xA054D0, 0xA37D30, 0xA31AD0, 0xA34D00, 0xA3CD10, 0xA41910, 0xA44910, 0xAC10E0, 0xA46890},
	{"360AB6388930C69B2D8ECE7D1D074358",
	0xD4BF80, 0xD93260, 0xD68CE0, 0xD6CC20, 0xD6AA10, 0xD4B6C0, 0xD5D5D0, 0xD5EAC0, 0xD60100, 0xD4DEE0, 0xD5F820},
	{"7873EC01BB6024892F6ADBFF5873FE76",
	0xD56F80, 0xD9E260, 0xD73CE0, 0xD77C20, 0xD75A10, 0xD566C0, 0xD685D0, 0xD69AC0, 0xD6B100, 0xD58EE0, 0xD6A820},
	{"E63716D2012E8FD731B4ED5B45B4C38F",
	0xD84790, 0xDA39A0, 0xD89EC0, 0xDA05C0, 0xD9FCB0, 0xD89E00, 0xD93390, 0xD94410, 0xD95740, 0xD85A80, 0xD94F00},
	{"9D3E1D6C4CFD2F9709721BF1A6904435",
	0xD84790, 0xDA39A0, 0xD89EC0, 0xDA05C0, 0xD9FCB0, 0xD89E00, 0xD93390, 0xD94410, 0xD95740, 0xD85A80, 0xD94F00},
	{"EFF0E240CDA3DEC7066C25B0DE3967DA",
	0xDCB0D0, 0xDF5C00, 0xDEF1D0, 0xDE0070, 0xDF3CA0, 0xDF7C60, 0xDE4730, 0xDE5830, 0xDE6CF0, 0xDCC470, 0xDE5FD0},
	{"38135D764121E485247243DC295C6D07",
	0xDCB0D0, 0xDF5C00, 0xDEF1D0, 0xDE0070, 0xDF3CA0, 0xDF7C60, 0xDE4730, 0xDE5830, 0xDE6CF0, 0xDCC470, 0xDE5FD0},
	{"C91BFBE1A5D28A66ACA86C555CE204D6",
	0xDCC0D0, 0xDF6C00, 0xDF01D0, 0xDE1070, 0xDF4CA0, 0xDF8C60, 0xDE5730, 0xDE6830, 0xDE7CF0, 0xDCD470, 0xDE6FD0},
	{"B907AE7A89F0E4F69106037CFFC03AF5",
	0xF26400, 0xF3DEA0, 0xF290A0, 0xF2B9C0, 0xF2A4D0, 0xF32200, 0xF35010, 0xF35BD0, 0xF368E0, 0xF26F20, 0xF36310},	//11.1.0.126
	{"B5AD17616114873A094E56DD6C750881",
	0xF27400, 0xF3EEA0, 0xF2A0A0, 0xF2C9C0, 0xF2B4D0, 0xF33200, 0xF36010, 0xF36BD0, 0xF378E0, 0xF27F20, 0xF37310},	//11.1.1.11
	{"C2BF0A4DA84EFBBF2F05626571E8BDE1",
	0xF3F400, 0xF56EA0, 0xF420A0, 0xF449C0, 0xF434D0, 0xF4B200, 0xF4E010, 0xF4EBD0, 0xF4F8E0, 0xF3FF20, 0xF4F310},	//11.1.2.31
	{"FDF495525DB4F1568830BB079DCE383B",
	0xF3F400, 0xF56EA0, 0xF420A0, 0xF449C0, 0xF434D0, 0xF4B200, 0xF4E010, 0xF4EBD0, 0xF4F8E0, 0xF3FF20, 0xF4F310},	//11.1.2.32
	{"A91D24FAA038C829C2ACD2E97CF2AD4D",
	0xF3F400, 0xF56EA0, 0xF420A0, 0xF449C0, 0xF434D0, 0xF4B200, 0xF4E010, 0xF4EBD0, 0xF4F8E0, 0xF3FF20, 0xF4F310},	//11.1.2.32
	{"E2E6D8F9E2D96D9D905B41D2394D4CE5",
	0xF49400, 0xF60EA0, 0xF4C0A0, 0xF4E9C0, 0xF4D4D0, 0xF55200, 0xF58010, 0xF58BD0, 0xF598E0, 0xF49F20, 0xF59310},	//11.1.2.32
	{"0B1C21B2062CD7A0B0A818266789A0CB",
	0xF49400, 0xF60EA0, 0xF4C0A0, 0xF4E9C0, 0xF4D4D0, 0xF55200, 0xF58010, 0xF58BD0, 0xF598E0, 0xF49F20, 0xF59310},	//11.1.2.32
	{"FE7437660343EFA629828AB9B7D89CDB",
	0xFC2730, 0xFD8EF0, 0xFC53D0, 0xFC7D00, 0xFC6800, 0xFCE540, 0xFD1360, 0xFD1F20, 0xFD2C30, 0xFC3250, 0xFD2660},	//11.2.2.0
	{"1708EEA6B60DD3F8EB26B91F6EDD63C8",
	0xFC2730, 0xFD8EF0, 0xFC53D0, 0xFC7D00, 0xFC6800, 0xFCE540, 0xFD1360, 0xFD1F20, 0xFD2C30, 0xFC3250, 0xFD2660},	//11.2.2.0
	{"C15B8935081B9402672532C622FE6737",
	0xFC3730, 0xFD9EF0, 0xFC63D0, 0xFC8D00, 0xFC7800, 0xFCF540, 0xFD2360, 0xFD2F20, 0xFD3C30, 0xFC4250, 0xFD3660},	//11.2.2.3
	{"623CC4F57DDE47D977A7EF1F81878C49",
	0xFD4730, 0xFEAEF0, 0xFD73D0, 0xFD9D00, 0xFD8800, 0xFE0540, 0xFE3360, 0xFE3F20, 0xFE4C30, 0xFD5250, 0xFE4660},	//11.3.0.54
	{"6A3EEC83138243529CDD2EB04BA73798",
	0xFD4730, 0xFEAEF0, 0xFD73D0, 0xFD9D00, 0xFD8800, 0xFE0540, 0xFE3360, 0xFE3F20, 0xFE4C30, 0xFD5250, 0xFE4660}	//11.4.0.18
};
	 
bool GetITunesAddressByFileKey(LPCWSTR lpFilePath, ADDRESSES_ITUNES *p_addr_itunes)
{
	char strFileKey[SIZE_FILEKEY];
	DWORD nCount = sizeof(itunes_info) / sizeof(ITUNES_FILE_INFO);
	if ( GetFileInfoKey(lpFilePath, strFileKey) )
	{
		for(DWORD i = 0; i < nCount; i++)
		{
			if ( safe_strcmp(strFileKey, itunes_info[i].strFileKey) == 0 )
			{
				*p_addr_itunes = itunes_info[i].addrs;
				return true;
			}

		}
	}
	return false;
}

AIRTRAFFIC_FILE_INFO airtraffic_infos[] =
{ // key, "ATHostConnectionSendSyncRequest", "ATHostConnectionReadMessage"
	{"78179E97455B6B5AF0D0C9D1CD48E267",	0x42D0,	0x63C0	},
	{"C4C633235455F65DC5C808764A68D39E",	0x41C0,	0x62B0	},
	{"DFD505BD444B3AB29B34A54D95A463CA",	0x41C0,	0x62B0	},
	{"D81B31E76930C6CC7BB94A027E7C9D63",	0x41A0,	0x6290	},
	{"9BAFBDDF6585230EB4C8D44D3B478588",	0x4360,	0x6450	},
	{"D9F23E0B384E7CB60E68A97044539D3A",	0x4360,	0x6450	},
	{"994918EC5D4B1A0DFB713A5006C5ECCD",	0x4360,	0x6450	},
	{"49FED3FDBBA28940E4F07F0138356C42",	0x4440, 0x6530  },	// 17.351.0.5
	{"13725D6923E337BF4E89D68B2F90964B",	0x4570, 0x6660  },
	{"AE0B07F9C5FC63DD33A946A67F58559A",	0x4570, 0x6660  },
	{"F7AE1059856FDF883F9CFB1A6EC9CE89",	0x4570, 0x6660  },	// 17.448.0.41
};

bool GetAirTrafficAddressByFileKey(LPCWSTR lpFilePath, ADDRESSES_AIRTRAFFIC *p_addr_airtraffic)
{
	char strFileKey[SIZE_FILEKEY];
	DWORD nCount = sizeof(airtraffic_infos) / sizeof(AIRTRAFFIC_FILE_INFO);
	if ( GetFileInfoKey(lpFilePath, strFileKey) )
	{
		for(DWORD i = 0; i < nCount; i++)
		{
			if ( safe_strcmp(strFileKey, airtraffic_infos[i].strFileKey) == 0 )
			{
				*p_addr_airtraffic = airtraffic_infos[i].addrs;
				return true;
			}

		}
	}
	return false;
}

CDllsWrapper* CDllsWrapper::getDllsWrapper()
{
	if ( !g_pDllsWrapper )
		g_pDllsWrapper = new CDllsWrapper();

	return g_pDllsWrapper;
}

