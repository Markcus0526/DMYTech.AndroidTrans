#ifndef _COMMON_FUNCTIONS_HEADER_
#define _COMMON_FUNCTIONS_HEADER_

#pragma warning(disable : 4005)
#pragma warning(disable : 4018)

#include "plist\plist++.h"
#include <cwchar>
#include "root.h"

#ifndef uint64
	typedef unsigned __int64 uint64;
#endif

#pragma warning(disable :4244)

#define UUID_BYTE_SIZE	16

#define UUID_SIZE		36

#define RJW_DEBUG

#ifdef DEV_TEST
#include <vld.h>
#endif

enum ERRORTYPE{
	ERR_SYNCFINISHED = -1,
	ERR_OK = 0,
	ERR_START_SERVICE,
	ERR_AFC_CONNECT,
	ERR_INVALID_PARAM,
	ERR_INVALID_SOCKET,
	ERR_INVALID_PACKET,
	ERR_INVALID_IDLEEXIT,
	ERR_FILE_MANAGE,
	ERR_FILE_OPEN,
	ERR_DEVIO,
	ERR_FILEACCESS,
	ERR_DIRECTORYACCESS,
	ERR_LOW_DISKSPACE,
	ERR_INVLAID_IBD,
	ERR_ALL_PHOTOS,
	ERR_SQL_OPEN,
	ERR_SQL_PREPARE,
	ERR_SQL_DONE,
	ERR_SQL_EXEC,
	ERR_NOTRUN_MOBILEAPP,
	ERR_NOTSUPPORTED,
	ERR_NOTEXIST_MA,
	ERR_USERNOTALLOW,
	ERR_MOBILEAPP_STATE,
	ERR_DELETE_CAMERA,
	ERR_SYNC_FAILED,

	ERR_END
};

#define SAFE_DELETE(x)	if(x){delete x; x = NULL;}
#define SAFE_FREE(x)	if(x){free(x);  x = NULL;}
#define SAFE_FCLOSE(x)	if(x){fclose(x);  x = NULL;}
#define SAFE_sqlite_finalize(x)	if(x){g_pDllsWrapper->sqlite3_finalize(x);  x = NULL;}

#define SAFE_VECTOR_DELETE(x) \
	for (int i = 0; i < (int)x.size(); i ++ ) \
		if ( x[i] ) delete x[i];	\
	x.clear();

#define SAFE_VECTOR_FREE(x) \
	for (int i = 0; i < (int)x.size(); i ++ ) \
		if ( x[i] ) free(x[i]);	\
	x.clear();

#define COND_FREE_RETURN( cond, freePtr, retval )	\
	if ( cond )					\
	{	\
	SAFE_FREE(freePtr);	\
	return retval;	\
	}	\

#define COND_RETURN( cond, retval )	\
	if ( cond )					\
	{	\
	return retval;	\
	}	

#define COND_RETURN_ERRCODE( cond, merror, afcerr )	\
	if ( cond )					\
	{	\
		retCode.mainError = merror;	\
		retCode.afcError = afcerr;	\
		return retCode;	\
	}	

#define COND_RETURN_ERRCODE( cond, merror)	\
	if ( cond )					\
	{	\
		retCode.mainError = merror;	\
		return retCode;	\
	}	

#define NO_NULL_GOTO_M( val, loc ) \
	nRet = (val);		\
	if ( nRet )	\
	{					\
		if ( nRet == ERR_INVALID_SOCKET || nRet == ERR_INVALID_IDLEEXIT )	\
			FinishServiceMobileSync();		\
		goto loc;		\
	}

#define NO_NULL_GOTO( val, loc ) \
	nRet = (val);		\
	if ( nRet )	\
	{					\
		if ( nRet == ERR_INVALID_SOCKET || nRet == ERR_INVALID_IDLEEXIT || nRet == ERR_SYNC_FAILED)	\
			FinishServiceAtc();		\
		goto loc;		\
	}

#define AGAIN_RUN_INVALID_SOCKET(x)	\
	nRet = (x);						\
	if ( nRet == ERR_INVALID_SOCKET || nRet == ERR_INVALID_IDLEEXIT || nRet == ERR_SYNC_FAILED )	\
	{	\
		if ( nRet == ERR_INVALID_IDLEEXIT  || nRet == ERR_SYNC_FAILED )		\
		{	\
			Sleep(2000);						\
		}	\
		nRet = (x);	\
	}\
	if ( nRet == ERR_SYNCFINISHED )\
		nRet = ERR_OK;	

#define COND_FAIL_GOTO( cond, retVal, loc) \
	if ( cond )					\
	{							\
		nRet = retVal;			\
		goto loc;				\
	}							\

#define COND_FAIL_GOTO_( cond, loc) \
	if ( nRet = (cond) )					\
		goto loc;				

#define MEMSET_ALL_ZERO(val)	memset(val, 0, sizeof(val));

enum MEDIATYPE_ENUM
{
	MEDIATYPE_NONE = 0,
	MEDIATYPE_AUDIO = 1,
	MEDIATYPE_MOVIE = 2,
};


// 1 second = WINDOWS_TICK nano seconds
#define WINDOWS_TICK 10000000
#define SEC_TO_UNIX_EPOCH 11644473600LL


SYSTEMTIME GetTimeFromPlist(plist_t dateNode);
plist_t	GetPlistFromTime(SYSTEMTIME date);
uint64_t Get20010101_19700101();
SYSTEMTIME getCurTime();
bool Is64bitOS();

int GetiTunesPathA(CHAR *path, UINT uSize);
int GetMobileDeviceSupportPathW(WCHAR *path, UINT uSize);
int GetMobileDeviceSupportPathA(CHAR *path, UINT uSize);
int GetAppleApplicationSupportPathW(WCHAR *path, UINT uSize);
int GetAppleApplicationSupportPathA(CHAR *path, UINT uSize);
double getInfVal();
int GetFileVersion(LPCWSTR path, WCHAR OUT **strVersion);
bool _declspec(dllexport) str_replace(char *src, char *dst, int dstlen, char org, char pls);
int SetFP(char *path, char *pr, UINT nLen);
char* GetDirectoryPath(char *dirPath);

__int64 GetRand64();
bool GetOnlyFileName(char *fullPath, char *fileName);
void SystemTimeToTextTime(SYSTEMTIME sysTime, char *strTime);
void TextTimeToSystemTime(char *strTime, SYSTEMTIME *sysTime);
void Time_tToSystemTime(time_t dosTime, SYSTEMTIME *systemTime);

SYSTEMTIME TimetToSystemTime(time_t t);
SYSTEMTIME DoubleToSystemTime(double dT);

_declspec(dllexport) void OutputDebugMessage(const char * format, ...);

char *GetMediaFileType(char *srcFilePath);
uint64_t getModifTime(const WCHAR *filepath);
uint64_t getModifTimeFromLinuxEpoch(WCHAR *filepath);
UINT GetFileSize(const WCHAR * filename);
int myfread(void *_DstBuf, uint64 nBytes, FILE *fp, uint64 offset);
bool freadandfwrite(FILE *fpRead, uint64 nSeek, FILE *fpWrite, uint64 nlenWrite);
bool IsBplist(BYTE *pBplist);

bool compare_ipodPath(char *path1, char *path2);
DWORD GetAlignmentAddress(DWORD baseAddress);

void CallSystemCBDll();
void CallSamDirDll();


extern "C"
{
	_declspec(dllexport) int GetFP(char *path, void **pr);
	_declspec(dllexport) void plist_to_file(plist_t plist, char *pPath, bool bVir = true);
	_declspec(dllexport) char* GetFileExtPos(char *path);
	_declspec(dllexport) char* GetMobileFileNamePos(char *path);
	_declspec(dllexport) char* GetFileNamePos(char *path);
	_declspec(dllexport) __int64 get_filesize_fp(FILE *fp);
	_declspec(dllexport) __int64 get_filesize(char* path);
	_declspec(dllexport) int utf8_writeFiletoFP(char *filename, FILE *fp);
	_declspec(dllexport) FILE * utf8_fopen(const char *filename, const char *openmode);
	_declspec(dllexport) bool get_utf8_from_ansi(const char* strAnsi, char *strUtf8);
	_declspec(dllexport) bool get_utf8_from_unic(const WCHAR* wstrUnic, char *strUtf8);
	//_declspec(dllexport) const char* get_utf8_from_unic(const WCHAR* wstrUnic);
	_declspec(dllexport) bool get_ansi_from_unic(const WCHAR* strUnic, char *strAnsi);
	_declspec(dllexport) bool get_ansi_from_utf8(const char* strUtf8, char *strAnsi);
	_declspec(dllexport) bool get_Unic_from_utf8(const char* strUtf8, WCHAR *wstrUnic);
	_declspec(dllexport) char* getNewUUID();
	_declspec(dllexport) int safe_strcmp(const char* str1, const char* str2);
	_declspec(dllexport) char* safe_strstr(const char* str1, const char* str2);
	_declspec(dllexport) int safe_strlen(const char *str);
	_declspec(dllexport) char* safe_strcpy(char * dst, const char * src);
	_declspec(dllexport) void OutLogFile(const char * format, ...);
	_declspec(dllexport) BOOL VALID_TIME(SYSTEMTIME x);

	LPSTR GetCHAR(WCHAR *wStr);
	void	FreeCHAR();

	_declspec(dllexport) BOOL GetExpired();
	_declspec(dllexport) void OutPutStringToFile(const char * format, ...);

	_declspec(dllexport) int MAX_VALUE(int x1, int x2);
	_declspec(dllexport) char* getFileExtension(char* fileName, char *extension, int extenlen);
	_declspec(dllexport) char* eliminateNull(char* str);
	_declspec(dllexport) void convertCharFromInt64(long long data, char* data_str);
	_declspec(dllexport) wchar_t* GetWC(const char *c);
	_declspec(dllexport) char* MakeLower(char *text);
	_declspec(dllexport) char* MakeUpper(char *text);
	_declspec(dllexport) WCHAR* GetMainModuleDirPath();
	_declspec(dllexport) WCHAR* GetMainModulePath();
	_declspec(dllexport) bool Unzip2Folder( BSTR lpZipFile, BSTR lpFolder);
	_declspec(dllexport) void ZipFile(BSTR strSrc, BSTR strDest);

	_declspec(dllexport) char* ReplaceAstropChar(char *orgStr, char *bufStr);

	// for C#


}
#endif /*_COMMON_FUNCTIONS_HEADER_*/



