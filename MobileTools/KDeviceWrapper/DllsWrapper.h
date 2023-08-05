#ifndef _DLLWRAPPER_HEADER_
#define _DLLWRAPPER_HEADER_

#pragma once
#include "root.h"

#ifdef DEV_TEST
#include <vld.h>
#endif

typedef unsigned __int32 UInt32;
typedef unsigned char UInt8;
//typedef unsigned __int32 AFCError;
typedef unsigned __int32 USBMuxError;
typedef signed __int64 CFIndex;
typedef signed __int32 SInt32;
typedef char* StringPtr; 
	
enum AFCError {
		kAMDSuccess = 0x0,
		kAMDUndefinedError = 0xe8000001,
		kAMDBadHeaderError = 0xe8000002,
		kAMDNoResourcesError = 0xe8000003,
		kAMDReadError = 0xe8000004,
		kAMDWriteError = 0xe8000005,
		kAMDUnknownPacketError = 0xe8000006,
		kAMDInvalidArgumentError = 0xe8000007,
		kAMDNotFoundError = 0xe8000008,
		kAMDIsDirectoryError = 0xe8000009,
		kAMDPermissionError = 0xe800000a,
		kAMDNotConnectedError = 0xe800000b,
		kAMDTimeOutError = 0xe800000c,
		kAMDOverrunError = 0xe800000d,
		kAMDEOFError = 0xe800000e,
		kAMDUnsupportedError = 0xe800000f,
		kAMDFileExistsError = 0xe8000010,
		kAMDBusyError = 0xe8000011,
		kAMDCryptoError = 0xe8000012,
		kAMDInvalidResponseError = 0xe8000013,
		kAMDMissingKeyError = 0xe8000014,
		kAMDMissingValueError = 0xe8000015,
		kAMDGetProhibitedError = 0xe8000016,
		kAMDSetProhibitedError = 0xe8000017,
		kAMDRemoveProhibitedError = 0xe8000018,
		kAMDImmutableValueError = 0xe8000019,
		kAMDPasswordProtectedError = 0xe800001a,
		kAMDMissingHostIDError = 0xe800001b,
		kAMDInvalidHostIDError = 0xe800001c,
		kAMDSessionActiveError = 0xe800001d,
		kAMDSessionInactiveError = 0xe800001e,
		kAMDMissingSessionIDError = 0xe800001f,
		kAMDInvalidSessionIDError = 0xe8000020,
		kAMDMissingServiceError = 0xe8000021,
		kAMDInvalidServiceError = 0xe8000022,
		kAMDInvalidCheckinError = 0xe8000023,
		kAMDCheckinTimeoutError = 0xe8000024,
		kAMDMissingPairRecordError = 0xe8000025,
		kAMDInvalidActivationRecordError = 0xe8000026,
		kAMDMissingActivationRecordError = 0xe8000027,
		kAMDWrongDroidError = 0xe8000028,
		kAMDSUVerificationError = 0xe8000029,
		kAMDSUPatchError = 0xe800002A,
		kAMDSUFirmwareError = 0xe800002B,
		kAMDProvisioningProfileNotValid = 0xe800002C,
		kAMDSendMessageError = 0xe800002D,
		kAMDReceiveMessageError = 0xe800002E,
		kAMDMissingOptionsError = 0xe800002F,
		kAMDMissingImageTypeError = 0xE8000030,
		kAMDDigestFailedError = 0xE8000031,
		kAMDStartServiceError = 0xE8000032,
		kAMDInvalidDiskImageError = 0xE8000033,
		kAMDMissingDigestError = 0xE8000034,
		kAMDMuxError = 0xE8000035,
		kAMDApplicationAlreadyInstalledError = 0xE8000036,
		kAMDApplicationMoveFailedError = 0xE8000037,
		kAMDApplicationSINFCaptureFailedError = 0xE8000038,
		kAMDApplicationSandboxFailedError = 0xE8000039,
		kAMDApplicationVerificationFailedError = 0xE800003A,
		kAMDArchiveDestructionFailedError = 0xE800003B,
		kAMDBundleVerificationFailedError = 0xE800003C,
		kAMDCarrierBundleCopyFailedError = 0xE800003D,
		kAMDCarrierBundleDirectoryCreationFailedError = 0xE800003E,
		kAMDCarrierBundleMissingSupportedSIMsError = 0xE800003F,
		kAMDCommCenterNotificationFailedError = 0xE8000040,
		kAMDContainerCreationFailedError = 0xE8000041,
		kAMDContainerP0wnFailedError = 0xE8000042,
		kAMDContainerRemovalFailedError = 0xE8000043,
		kAMDEmbeddedProfileInstallFailedError = 0xE8000044,
		kAMDErrorError = 0xE8000045,
		kAMDExecutableTwiddleFailedError = 0xE8000046,
		kAMDExistenceCheckFailedError = 0xE8000047,
		kAMDInstallMapUpdateFailedError = 0xE8000048,
		kAMDManifestCaptureFailedError = 0xE8000049,
		kAMDMapGenerationFailedError = 0xE800004A,
		kAMDMissingBundleExecutableError = 0xE800004B,
		kAMDMissingBundleIdentifierError = 0xE800004C,
		kAMDMissingBundlePathError = 0xE800004D,
		kAMDMissingContainerError = 0xE800004E,
		kAMDNotificationFailedError = 0xE800004F,
		kAMDPackageExtractionFailedError = 0xE8000050,
		kAMDPackageInspectionFailedError = 0xE8000051,
		kAMDPackageMoveFailedError = 0xE8000052,
		kAMDPathConversionFailedError = 0xE8000053,
		kAMDRestoreContainerFailedError = 0xE8000054,
		kAMDSeatbeltProfileRemovalFailedError = 0xE8000055,
		kAMDStageCreationFailedError = 0xE8000056,
		kAMDSymlinkFailedError = 0xE8000057,
		kAMDiTunesArtworkCaptureFailedError = 0xE8000058,
		kAMDiTunesMetadataCaptureFailedError = 0xE8000059,
		kAMDAlreadyArchivedError = 0xE800005A,
		kAMDProhibitedBySupervision = 0xE8000083,
};

//#define kCFBooleanFalse	0x2DD8A80

#define		AFCREFOPEN_READ				1
#define		AFCREFOPEN_READ_WRITE		2
#define		AFCREFOPEN_WRITE_NEW		3
#define		AFCREFOPEN_WRITENEW_READ	4
#define		AFCREFOPEN_WRITE			5
#define		AFCREAD_WRITE				6

struct __AFCConnection {
	UInt32 _handle;          /* 0  */
	UInt32 _unknown0;        /* 4  */
	UInt8 _unknown1;         /* 8  */
	UInt8 _padding[3];       /* 9  */
	UInt32 _unknown2;        /* 12 */
	UInt32 _unknown3;        /* 16 */
	UInt32 _unknown4;        /* 20 */
	UInt32 _fsBlockSize;     /* 24 */
	UInt32 _socketBlockSize; /* 28 - always 0x3c */
	UInt32 _ioTimeout;       /* 32 - from AFCConnectionOpen, usu. 0 */
	void *_afcLock;          /* 36 */
	UInt32 _context;         /* 40 */
} ;
typedef struct __AFCConnection AFCConnection;
typedef AFCConnection *AFCConnectionRef;
typedef unsigned __int64 AFCFileRef;

struct __AFCDictionary {
	UInt8 _unknown[0]; /* 0 - size unknown */
} ;
typedef struct __AFCDictionary AFCDictionary;
typedef  AFCDictionary *AFCDictionaryRef;

struct __AFCDirectory {
	UInt8 _unknown[0]; /* 0 - size unknown */
} ;
typedef struct __AFCDirectory AFCDirectory;
typedef const AFCDirectory *AFCDirectoryRef;

//AMD Functions
typedef unsigned int (*AMDeviceConnectFunc)(void **);
typedef unsigned int (*AMDeviceRetainFunc)(DWORD);

struct STAMDeviceNotificationSubscribeData
{
	void** pDev;
	UINT nNotificationCode;
};
#define AM_NOTIFICATION_DEVICE_ADDED				1
#define AM_NOTIFICATION_DEVICE_REMOVED				2
typedef unsigned int (*AMDeviceNotificationSubscribeFunc)(void(*)(am_device_notification_callback_info*, int),unsigned int,unsigned int,unsigned int,am_device_notification**);

#define AM_DEVICE_TYPE_IPHONE_IPAD					1
#define AM_DEVICE_TYPE_IPOD							2
typedef unsigned int (*AMDeviceGetInterfaceTypeFunc)(void **);

typedef unsigned int (*AMDeviceStartSessionFunc)(void **);
typedef __CFString*  (*AMDeviceCopyDeviceIdentifierFunc)(void **);
typedef void* (*AMDeviceCopyValueFunc)(void**,  __CFString*,  __CFString*);
typedef unsigned int (*AMDeviceSecureStartServiceFunc)(void** device,__CFString*,__CFDictionary* options,void** handle);
typedef unsigned int (*AMDSecureObserveNotificationFunc)(void* handle,__CFString* notification);
typedef unsigned int (*AMDSecureListenForNotificationsFunc)(void* handle,void(*)(__CFString*,void*),void* data);
typedef unsigned int (*AMDSecureShutdownNotificationProxyFunc)(void* handle);
typedef unsigned int (*AMDeviceStartServiceFunc)(void** device,__CFString* service_name,void** handle);
typedef unsigned int (*AMDeviceStartHouseArrestServiceFunc)(void** device,__CFString* identifier,__CFDictionary* opts, void** handle, unsigned int* what);
typedef __CFString*  (*AMDeviceCopyDeviceIdentifierFunc)(void **);
typedef unsigned int (*AMDServiceConnectionGetSocketFunc)(void**socket_cookie_handle);
typedef void (*AMDeviceReleaseFunc)(void** device);
typedef unsigned int (*AMDeviceStartHouseArrestServiceFunc)(void** device,__CFString* identifier,__CFDictionary* opts, void** handle, unsigned int* what);
typedef AFCError (*AMDeviceSetValueFunc)(void**, __CFString*, __CFString*, void *);

//AFC Functions
//AFC Functions
typedef AFCError (*AFCConnectionOpenFunc)(void* , unsigned int, AFCConnectionRef*);
typedef AFCError (*AFCConnectionCloseFunc)(AFCConnectionRef conn);
typedef AFCError (*AFCDirectoryCreateFunc)(AFCConnectionRef conn,char* dir);
typedef	AFCError (*AFCDirectoryOpenFunc)(AFCConnectionRef conn, StringPtr path, AFCDirectoryRef * dir);
typedef AFCError (*AFCDirectoryReadFunc)(AFCConnectionRef conn, AFCDirectoryRef dir, StringPtr * dirent);
typedef AFCError (*AFCDirectoryCloseFunc)(AFCConnectionRef conn, AFCDirectoryRef dir);
typedef AFCError (*AFCFileInfoOpenFunc)(AFCConnectionRef conn, char* path, AFCDictionaryRef * info);
typedef AFCError (*AFCKeyValueReadFunc)(AFCDictionaryRef dictionary, StringPtr *key, StringPtr*val);
typedef AFCError (*AFCKeyValueCloseFunc)(AFCDictionaryRef dictionary);
typedef AFCError (*AFCDeviceInfoOpenFunc)(AFCConnectionRef conn, AFCDictionaryRef* info);
typedef AFCError (*AFCRenamePathFunc)(AFCConnectionRef conn, char* oldpath, char* newpath);
typedef AFCError (*AFCRemovePathFunc)(AFCConnectionRef conn, char* path);
typedef AFCError (*AFCFileRefOpenFunc)(AFCConnectionRef conn, char* path, unsigned __int64 mode, AFCFileRef * _ref);
typedef AFCError (*AFCFileRefLockFunc)(AFCConnectionRef conn, unsigned __int64 _ref);
typedef AFCError (*AFCFileRefUnlockFunc)(AFCConnectionRef conn, unsigned __int64 _ref);

typedef AFCError (*AFCFileRefCloseFunc)(AFCConnectionRef conn, AFCFileRef fRef);
typedef AFCError (*AFCFileRefWriteFunc)(AFCConnectionRef conn, AFCFileRef fRef, void* buf, UInt32 len);
typedef AFCError (*AFCFileRefReadFunc)(AFCConnectionRef conn, AFCFileRef fRef, void *buf, UInt32 *len);
typedef AFCError (*AFCFileRefSeekFunc)(AFCConnectionRef conn, AFCFileRef fRef, CFIndex offset, signed __int32 origin, signed __int32 unused);
typedef AFCError (*AFCFileRefTellFunc)(AFCConnectionRef conne,	AFCFileRef fRef,	CFIndex *offset);

typedef void* (*AMDServiceConnectionGetSecureIOContextFunc)(void** socket_cookie_handle); //@CIS@

//CF Functions
typedef __CFString* (*CFStringCreateWithCStringFunc)(__CFAllocator*,char *, unsigned int);
typedef int (*CFStringGetLengthFunc)(__CFDictionary* );
typedef int (*CFStringGetMaximumSizeForEncodingFunc)(int,unsigned int);
typedef void (*CFReleaseFunc)(void*);
typedef unsigned int (* CFStringGetCStringFunc)(__CFString*, char *,int ,unsigned int);
typedef __CFString*(*__CFStringMakeConstantStringFunc)(const char*);
typedef int (*CFStringCompareFunc)(__CFString*,__CFString*,unsigned int);
typedef bool (*CFNumberGetValueFunc)(__CFDictionary*,int,void*);
typedef bool (*CFBooleanGetValueFunc)(__CFDictionary*);
typedef void (*CFShowFunc)(void*);
typedef void* (*CFDictionaryGetValueFunc)(__CFDictionary*,void*);
typedef void (*CFDictionarySetValueFunc)(__CFDictionary*,void*,void*);
typedef __CFDictionary* (*CFDictionaryCreateMutableCopyFunc)(__CFAllocator*,int,__CFDictionary*);
typedef unsigned int (*CFTypeIDFunc)();
typedef unsigned int (*CFGetTypeIDFunc)(void*);
//typedef void CFDictionaryGetKeysAndValuesFunc (__CFString* theDict, void*, void*);


typedef int (*CFGetDataLenFunc)(__CFDictionary*);
typedef void* (*CFGetDataBytePtrFunc)(__CFDictionary*);

typedef int	(*CFArrayGetCountFunc)(__CFDictionary*);
typedef double	(*CFDateGetAbsoluteTimeFunc)(__CFString*);

typedef __CFDictionary* (*CFArrayGetValueAtIndexFunc)(__CFDictionary*, int); 

//Sqlite Functions
typedef int (*sqlite3_open_func)(const char *filename, sqlite3 **ppDb);
typedef int (*sqlite3_open16_func)(const wchar_t *filename, sqlite3 **ppDb);
typedef int (*sqlite3_close_func)(sqlite3 *);
typedef int (*sqlite3_prepare_func)(sqlite3 *db,const char *zSql,int nByte,sqlite3_stmt** ppStmt,const char** pzTail);
typedef int (*sqlite3_step_func)(sqlite3_stmt*);
typedef int (*sqlite3_column_int_func)(sqlite3_stmt*,int);
typedef int64_t (*sqlite3_column_int64_func)(sqlite3_stmt*,int);
typedef int (*sqlite3_finalize_func)(sqlite3_stmt*);
typedef double (*sqlite3_column_double_func)(sqlite3_stmt*,int);
typedef const unsigned char* (*sqlite3_column_text_func)(sqlite3_stmt*,int);
typedef int (*sqlite3_finalize_func)(sqlite3_stmt*);
typedef const void *(*sqlite3_column_blob_func)(sqlite3_stmt*, int iCol);
typedef int (*sqlite3_column_bytes_func)(sqlite3_stmt*, int iCol);
typedef int (*sqlite3_exec_func)(sqlite3*, const char *, int (*callback)(void*,int,char**,char**), void *, char **errmsg);

int ReConstruct_IToolsBinary(unsigned int *codeOffset);

typedef int (*Get_Grappa_Key_Func)(BYTE* IN hostInfo, DWORD* IN a2, BYTE** OUT grappa, DWORD* OUT len);
typedef int	(*Set_Grappa_Value)(DWORD IN grappaCKey, BYTE* IN grappaData, DWORD nLen);

typedef int	(*Get_Cig_Key_Func)(DWORD IN grappaCKey, BYTE* IN pSynclist, DWORD nLen, BYTE** OUT pCigContent, DWORD* OUT len);

typedef DWORD (__fastcall *GetFileInfo_ITools)(BYTE *workBuf, BYTE *pFile, DWORD nSize);

typedef HANDLE(__stdcall *CreateIXKCR_Func)(void);

#define DLL_LOAD_FAIL						0

#define DLL_LOAD_OK							1
#define ITUNE_MOBILE_DEVICE_DLL_NOT_EXIST	2
#define CORE_FOUNDATION_DLL_NOT_EXIST		3	
#define SQLITE3_DLL_NOT_EXIST				4
#define ITUNE_APPLE_APPLICATION_DLL_NOT_EXIST	5

class __declspec(dllexport) CDllsWrapper
{
public:
	unsigned int	m_HinstLib1;
	unsigned int	m_HinstLib2;
	unsigned int	m_HinstLib3;

	unsigned int	m_HinstXKCR;

	AMDeviceConnectFunc AMDeviceConnect, AMDeviceDisconnect; 
	AMDeviceRetainFunc	AMDeviceRetain;
	AMDeviceSetValueFunc	AMDeviceSetValue;

	AMDeviceNotificationSubscribeFunc AMDeviceNotificationSubscribe;
	AMDeviceGetInterfaceTypeFunc AMDeviceGetInterfaceType;
	AMDeviceCopyDeviceIdentifierFunc AMDeviceCopyDeviceIdentifier;
	AMDeviceCopyValueFunc			AMDeviceCopyValue;
	AMDeviceStartSessionFunc	AMDeviceStartSession, AMDeviceStopSession;
	AMDeviceStartSessionFunc	AMDeviceIsPaired, AMDevicePair, AMDeviceValidatePairing;
	AMDeviceSecureStartServiceFunc AMDeviceSecureStartService;

	AMDSecureObserveNotificationFunc AMDSecureObserveNotification;
	AMDSecureListenForNotificationsFunc	AMDSecureListenForNotifications;
	AMDSecureShutdownNotificationProxyFunc	AMDSecureShutdownNotificationProxy;
	AMDeviceStartServiceFunc	AMDeviceStartService;
	AMDeviceReleaseFunc	AMDeviceRelease;
	AMDeviceStartHouseArrestServiceFunc	AMDeviceStartHouseArrestService;
	AMDServiceConnectionGetSocketFunc AMDServiceConnectionGetSocket;
	AFCConnectionOpenFunc	AFCConnectionOpen;
	AFCConnectionCloseFunc	AFCConnectionClose;
	AFCDirectoryCreateFunc	AFCDirectoryCreate;
	AFCDirectoryOpenFunc	AFCDirectoryOpen;
	AFCDirectoryReadFunc	AFCDirectoryRead;
	AFCDirectoryCloseFunc	AFCDirectoryClose;
	AFCFileInfoOpenFunc		AFCFileInfoOpen;
	AFCKeyValueReadFunc		AFCKeyValueRead;
	AFCKeyValueCloseFunc	AFCKeyValueClose;
	AFCDeviceInfoOpenFunc	AFCDeviceInfoOpen;
	AFCRenamePathFunc		AFCRenamePath;
	AFCRemovePathFunc		AFCRemovePath;
	AFCFileRefOpenFunc		AFCFileRefOpen;
	AFCFileRefLockFunc		AFCFileRefLock;
	AFCFileRefUnlockFunc	AFCFileRefUnlock;
	AFCFileRefCloseFunc		AFCFileRefClose;
	AFCFileRefReadFunc		AFCFileRefRead;
	AFCFileRefWriteFunc		AFCFileRefWrite;

	AFCFileRefSeekFunc		AFCFileRefSeek;
	AFCFileRefTellFunc		AFCFileRefTell;

	AMDServiceConnectionGetSecureIOContextFunc AMDServiceConnectionGetSecureIOContext;
	
	CFStringCreateWithCStringFunc	CFStringCreateWithCString;
	CFStringGetLengthFunc	CFStringGetLength;
	CFStringGetMaximumSizeForEncodingFunc CFStringGetMaximumSizeForEncoding;
	CFReleaseFunc	CFRelease;
	CFStringGetCStringFunc CFStringGetCString;
	__CFStringMakeConstantStringFunc	__CFStringMakeConstantString;
	CFStringCompareFunc	CFStringCompare;
	CFNumberGetValueFunc	CFNumberGetValue;
	CFBooleanGetValueFunc	CFBooleanGetValue;
	CFShowFunc	CFShow;
	CFDictionarySetValueFunc	CFDictionarySetValue;
	CFDictionaryGetValueFunc	CFDictionaryGetValue;
	CFDictionaryCreateMutableCopyFunc	CFDictionaryCreateMutableCopy;
	CFGetTypeIDFunc	CFGetTypeID;

	CFDictionarySetValueFunc CFDictionaryGetKeysAndValues;

	UINT			kCFBooleanFalse;
	UINT			kCFBooleanTrue;
	CFGetTypeIDFunc	CFDictionaryGetCount;

	CFTypeIDFunc	CFDictionaryGetTypeID			;
	CFTypeIDFunc	CFArrayGetTypeID				;
	CFTypeIDFunc	CFStringGetTypeID				;
	CFTypeIDFunc	CFAllocatorGetTypeID			;
	CFTypeIDFunc	CFAttributedStringGetTypeID		;
	CFTypeIDFunc	CFBagGetTypeID					;
	CFTypeIDFunc	CFBinaryHeapGetTypeID			;
	CFTypeIDFunc	CFBitVectorGetTypeID			;
	CFTypeIDFunc	CFBooleanGetTypeID                                         ;
	CFTypeIDFunc	CFBundleGetTypeID                                         ;
	CFTypeIDFunc	CFCalendarGetTypeID                                         ;
	CFTypeIDFunc	CFCharacterSetGetTypeID                                         ;
	CFTypeIDFunc	CFDataGetTypeID                                         ;
	CFTypeIDFunc	CFDateFormatterGetTypeID                                         ;
	CFTypeIDFunc	CFDateGetTypeID                                         ;
	CFTypeIDFunc	CFErrorGetTypeID                                         ;	
	CFTypeIDFunc	CFLocaleGetTypeID                                         ;
	CFTypeIDFunc	CFMessagePortGetTypeID                                         ;
	CFTypeIDFunc	CFNotificationCenterGetTypeID                                         ;
	CFTypeIDFunc	CFNullGetTypeID                                         ;
	CFTypeIDFunc	CFNumberFormatterGetTypeID                                         ;
	CFTypeIDFunc	CFNumberGetTypeID                                         ;
	CFTypeIDFunc	CFPlugInGetTypeID                                         ;
	CFTypeIDFunc	CFPlugInInstanceGetTypeID                                         ;
	CFTypeIDFunc	CFRunArrayGetTypeID                                         ;
	CFTypeIDFunc	CFRunLoopGetTypeID                                         ;
	CFTypeIDFunc	CFRunLoopObserverGetTypeID                                         ;
	CFTypeIDFunc	CFRunLoopSourceGetTypeID                                         ;
	CFTypeIDFunc	CFRunLoopTimerGetTypeID                                         ;
	CFTypeIDFunc	CFSetGetTypeID                                         ;
	CFTypeIDFunc	CFSocketGetTypeID                                         ;
	CFTypeIDFunc	CFStorageGetTypeID                                         ;
	CFTypeIDFunc	CFTimeZoneGetTypeID                                         ;
	CFTypeIDFunc	CFTreeGetTypeID                                         ;
	CFTypeIDFunc	CFTypeGetTypeID                                         ;
	CFTypeIDFunc	CFURLEnumeratorGetTypeID                                         ;
	CFTypeIDFunc	CFURLGetTypeID                                         ;
	CFTypeIDFunc	CFUUIDGetTypeID                                         ;
	CFTypeIDFunc	CFWindowsNamedPipeGetTypeID                                         ;
	CFTypeIDFunc	CFWriteStreamGetTypeID                                         ;
	CFTypeIDFunc	CFXMLNodeGetTypeID                                         ;
	CFTypeIDFunc	CFXMLParserGetTypeID                                         ;

	CFGetDataLenFunc		CFDataGetLength;
	CFGetDataBytePtrFunc	CFDataGetBytePtr;
	CFArrayGetCountFunc		CFArrayGetCount;
	CFArrayGetCountFunc		CFNumberGetByteSize;
	CFArrayGetCountFunc		CFNumberGetType;
	CFDateGetAbsoluteTimeFunc		CFDateGetAbsoluteTime;
	
	CFArrayGetValueAtIndexFunc	CFArrayGetValueAtIndex;

	sqlite3_open_func sqlite3_open;
	sqlite3_open16_func sqlite3_open16;	
	sqlite3_close_func sqlite3_close;
	sqlite3_prepare_func sqlite3_prepare;
	sqlite3_step_func sqlite3_step;
	sqlite3_column_int_func sqlite3_column_int;
	sqlite3_column_int64_func sqlite3_column_int64;
	sqlite3_column_double_func sqlite3_column_double;
	sqlite3_column_text_func sqlite3_column_text;
	sqlite3_finalize_func sqlite3_finalize;
	sqlite3_column_blob_func sqlite3_column_blob;
	sqlite3_column_bytes_func sqlite3_column_bytes;
	sqlite3_exec_func sqlite3_exec;

	Get_Cig_Key_Func m_FuncGetCigKey;

	
	Get_Grappa_Key_Func m_FuncGetGrappaKey;
	Set_Grappa_Value m_FuncSetGrappaValue;;
	
	CreateIXKCR_Func m_FuncCreateIXKCR;

public:
	static CDllsWrapper* getDllsWrapper();

	int						isSuccessLoad;
	static unsigned int		m_offsetItoolsCode;
	WCHAR	*itunesVersion;

	CDllsWrapper();
	~CDllsWrapper();
	int		Load_iTunesDll();
	int		LoadFunctions();
	int		Load_IXKCRDll();
	void	FreeFunctions();

// 	void	CallSystemCBDll();
// 	void	CallSamDirDll();

	bool	GetGrappaKey(BYTE* IN hostInfo, DWORD* IN a2, BYTE** OUT grappa, DWORD* OUT len);
	bool	SetGrappaValue(DWORD IN grappaCKey, BYTE* IN grappaData, DWORD nLen);

	HANDLE	CreateIXKCR();
	bool	GetCigKey(DWORD IN grappaCKey, BYTE* IN pSynclist, DWORD nLen, BYTE** OUT pCigContent, DWORD* OUT len);
	static	GetFileInfo_ITools m_FuncGetFileInfoKey;
};

extern CDllsWrapper __declspec(dllexport) *g_pDllsWrapper;

#define SIZE_FILEKEY	0x21

struct ADDRESSES_ITUNES
{
	unsigned int v129, v131, v132, v133, v134, v135, v136, v137, v138, v139, v140;
};

struct ADDRESSES_AIRTRAFFIC
{
	unsigned int v142, v143;
};

struct ITUNES_FILE_INFO
{
	char strFileKey[SIZE_FILEKEY];
	ADDRESSES_ITUNES addrs;
	//DWORD CigHash;
	//DWORD Kbsync;
	//DWORD KbsyncID;
	//DWORD WriteSIDD;
	//DWORD WriteSIDB;
	//DWORD DeAuthSIDB;
	//DWORD CalcUnkP1;
	//DWORD SetAFSyncRQ;
	//DWORD PreAuthByDSID;
	//DWORD VerifyAFSyncRQ;
	//DWORD GenerateAFSyncRS;
};

struct AIRTRAFFIC_FILE_INFO
{
	char strFileKey[SIZE_FILEKEY];

	ADDRESSES_AIRTRAFFIC addrs;
	//DWORD InitHost;
	//DWORD EstablishKey;
};

struct ERROR_DEVIO
{
	int		 mainError;
	AFCError afcError;
};



#endif /*_DLLWRAPPER_HEADER_*/