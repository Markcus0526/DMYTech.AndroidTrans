#include "stdafx.h"
#include <stdio.h>
#include "CommonFunctions.h"
#include <fstream>
#include "root.h"


SYSTEMTIME GetTimeFromPlist(plist_t dateNode)
{
	SYSTEMTIME time = {0};
	double dv;
	int sec, usec;
	
	if (plist_get_node_type(dateNode) == PLIST_DATE)
	{
		plist_get_date_val(dateNode,(int*)&sec,(int*)&usec);
		
		time.wYear = 2001;
		time.wMonth = 1;
		time.wDay = 1;
		time.wHour = 0;
		time.wMinute = 0;
		time.wSecond = 0;
		time.wDayOfWeek = 1;
		time.wMilliseconds = 0;
		
		SystemTimeToVariantTime(&time, &dv);
		dv += sec / 86400.0;
		VariantTimeToSystemTime(dv, &time);
	}
	return time;
}

plist_t	GetPlistFromTime(SYSTEMTIME date)
{
	SYSTEMTIME orgDate;
	double currentVal, orgVal;
	orgDate.wYear = 2001;
	orgDate.wMonth = 1;
	orgDate.wDay = 1;
	orgDate.wHour = 0;
	orgDate.wMinute = 0;
	orgDate.wSecond = 0;
	orgDate.wDayOfWeek = 1;
	orgDate.wMilliseconds = 0;

	SystemTimeToVariantTime(&orgDate, &orgVal);
	SystemTimeToVariantTime(&date, &currentVal);

	TIME_ZONE_INFORMATION timeZoneInfo;
	memset(&timeZoneInfo, 0, sizeof(TIME_ZONE_INFORMATION));
	GetTimeZoneInformation(&timeZoneInfo);

	return plist_new_date((int32_t)((currentVal - orgVal) * 86400/* + timeZoneInfo.Bias * 60*/), 0);
}

uint64_t Get20010101_19700101()
{
	SYSTEMTIME date1, date2;

	double val1, val2;
	date1.wYear = 2001;
	date1.wMonth = 1;
	date1.wDay = 1;
	date1.wHour = 0;
	date1.wMinute = 0;
	date1.wSecond = 0;
	date1.wDayOfWeek = 1;
	date1.wMilliseconds = 0;

	date2.wYear = 1970;
	date2.wMonth = 1;
	date2.wDay = 1;
	date2.wHour = 0;
	date2.wMinute = 0;
	date2.wSecond = 0;
	date2.wDayOfWeek = 1;
	date2.wMilliseconds = 0;

	SystemTimeToVariantTime(&date1, &val1);
	SystemTimeToVariantTime(&date2, &val2);

	return (uint64_t)((val1 - val2) * 86400);
}

SYSTEMTIME getCurTime()
{
	time_t curtime = time(0);
	struct tm *now = localtime(&curtime);

	SYSTEMTIME retVal;
	retVal.wYear = now->tm_year + 1900;
	retVal.wMonth = now->tm_mon + 1;
	retVal.wDay = now->tm_mday;
	retVal.wHour = now->tm_hour;
	retVal.wMinute = now->tm_min;
	retVal.wSecond = now->tm_sec;
	retVal.wMilliseconds = 0;

	return retVal;
}

bool Is64bitOS()
{
	char buf[MAX_STR] = {};
	//if ( GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetSystemWow64DirectoryA") )
	//	return true;
	if ( GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetSystemWow64DirectoryA") &&
		::GetSystemWow64DirectoryA(buf, MAX_STR) )
	{
		strcat(buf, "\\kernel32.dll");
		if ( GetFP(buf, NULL) > 0 )
			return true;
	}

	return false;
}

int GetRegistSoftwarePathA(CHAR *path, UINT uSize)
{
	if ( !path )	return 0;
	lstrcpyA(path, "SOFTWARE\\");
	if ( Is64bitOS() )
		lstrcatA(path, "Wow6432Node\\");
	return lstrlenA(path);
}

int GetiTunesPathA(CHAR *path, UINT uSize)
{
	if ( !path )	return 0;

	int nResult = 0;
	DWORD nSize = uSize;
	DWORD dwType = REG_SZ;
	CHAR strKey[MAX_STR];
	int i;
	
	HKEY hSubKey = NULL;

	lstrcpyA(strKey, "SOFTWARE\\Clients\\Media\\iTunes\\shell\\open\\command");
	//GetRegistSoftwarePathA(strKey, MAX_STR);
	//lstrcatA(strKey, "Apple Computer, Inc.\\iPod\\RegisteredApps\\4");

	if ( ERROR_SUCCESS == RegOpenKeyExA(HKEY_LOCAL_MACHINE, strKey, 0, KEY_READ, &hSubKey) )
	{
		if ( ERROR_SUCCESS == RegQueryValueExA(hSubKey, NULL, NULL, &dwType, (LPBYTE)path, &nSize) )
		{			
			for ( i = safe_strlen(path); i > 0 && path[i] != '\\'; i-- );
			if ( path[i] == '\\' )
			{
				path[i + 1] = 0;
				nResult = lstrlenA(path);
			}
		}
		RegCloseKey(hSubKey);
	}


	return nResult;
}

int GetMobileDeviceSupportPathA(CHAR *path, UINT uSize)
{
	if ( !path )	return 0;

	int nRet = 0;
	CHAR strKey[MAX_STR];
	GetRegistSoftwarePathA(strKey, MAX_STR);

	lstrcatA(strKey, "Apple Inc.\\Apple Mobile Device Support");
	HKEY hSubKey = NULL;
	//if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_READ, &hSubKey) )
	if ( ERROR_SUCCESS == RegOpenKeyExA(HKEY_LOCAL_MACHINE, strKey, 0, KEY_READ, &hSubKey) )
	{		
		DWORD nSize = 200;
		DWORD dwType = REG_SZ;
		if ( ERROR_SUCCESS == RegQueryValueExA(hSubKey, "InstallDir", NULL, &dwType, (LPBYTE)path, &nSize) )
		{
			nRet = nSize;
		}
		RegCloseKey(hSubKey);
	}
	return nRet;
}

int GetMobileDeviceSupportPathW(WCHAR *path, UINT uSize)
{
	if ( !path )	return 0;
	int nRet = 0;
	WCHAR wstrKey[MAX_STR];
	lstrcpyW(wstrKey, L"SOFTWARE\\");
	if ( Is64bitOS() )
	{
		lstrcatW(wstrKey, L"Wow6432Node");
		lstrcatW(wstrKey, L"\\");
	}
	lstrcatW(wstrKey, L"Apple Inc.\\Apple Mobile Device Support");
	HKEY hSubKey = NULL;
	//if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_READ, &hSubKey) )
	if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_READ, &hSubKey) )
	{		
		DWORD nSize = 200;
		DWORD dwType = REG_SZ;
		if ( ERROR_SUCCESS == RegQueryValueExW(hSubKey, L"InstallDir", NULL, &dwType, (LPBYTE)path, &nSize) )
		{
			nRet = nSize;
		}
		RegCloseKey(hSubKey);
	}
	return nRet;
}

int GetAppleApplicationSupportPathA(CHAR *path, UINT uSize)
{
	if ( !path )	return 0;

	int nRet = 0;
	CHAR strKey[MAX_STR];
	lstrcpyA(strKey, "SOFTWARE\\");
	if ( Is64bitOS() )
	{
		lstrcatA(strKey, "Wow6432Node\\");
	}
	lstrcatA(strKey, "Apple Inc.\\Apple Application Support");
	HKEY hSubKey = NULL;
	//if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_READ, &hSubKey) )
	if ( ERROR_SUCCESS == RegOpenKeyExA(HKEY_LOCAL_MACHINE, strKey, 0, KEY_READ, &hSubKey) )
	{		
		DWORD nSize = 200;
		DWORD dwType = REG_SZ;
		if ( ERROR_SUCCESS == RegQueryValueExA(hSubKey, "InstallDir", NULL, &dwType, (LPBYTE)path, &nSize) )
		{
			nRet = nSize;
		}
		RegCloseKey(hSubKey);
	}
	return nRet;
}

int GetAppleApplicationSupportPathW(WCHAR *path, UINT uSize)
{
	if ( !path )	return 0;

	int nRet = 0;
	WCHAR wstrKey[MAX_STR];
	lstrcpyW(wstrKey, L"SOFTWARE\\");
	if ( Is64bitOS() )
	{
		lstrcatW(wstrKey, L"Wow6432Node");
		lstrcatW(wstrKey, L"\\");
	}
	lstrcatW(wstrKey, L"Apple Inc.\\Apple Application Support");
	HKEY hSubKey = NULL;
	//if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_READ, &hSubKey) )
	if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_READ, &hSubKey) )
	{		
		DWORD nSize = 200;
		DWORD dwType = REG_SZ;
		if ( ERROR_SUCCESS == RegQueryValueExW(hSubKey, L"InstallDir", NULL, &dwType, (LPBYTE)path, &nSize) )
		{
			nRet = nSize;
		}
	}
	return nRet;
}


double getInfVal()
{
	unsigned __int64 retVal;
	retVal = 0x7FF0000000000000;
	return *(double*)&retVal;
}

int GetFileVersion(LPCWSTR path, WCHAR OUT **strVersion)
{
	LANGANDCODEPAGE *lpTranslate = NULL;
	DWORD dwHandle = 0;
	DWORD dwSizeVersion = 0;
	WCHAR *pVersion = NULL;
	LPVOID lpBuffer = NULL;
	unsigned int puLen = 0;
	int nRet = 0;

	if ( PathFileExistsW(path) )
	{
		dwSizeVersion = GetFileVersionInfoSizeW(path, &dwHandle);
		pVersion = new WCHAR[dwSizeVersion + 1];
		GetFileVersionInfoW(path, 0, dwSizeVersion, pVersion);

		if ( !VerQueryValueW(pVersion, L"\\", &lpBuffer, &puLen)
			|| !VerQueryValueW(pVersion, L"\\VarFileInfo\\Translation", (LPVOID*)&lpTranslate, &puLen)
			|| !(puLen >> 2) )
		{
			delete pVersion;
			return nRet;
		}		

		WCHAR SubBlock[100];
		//for(int i=0; i < (puLen/sizeof(struct LANGANDCODEPAGE)); i++ )
		{
			swprintf_s(SubBlock, 100,
				L"\\StringFileInfo\\%04x%04x\\FileVersion",
				lpTranslate[0].wLanguage,
				lpTranslate[0].wCodePage);

			// Retrieve file description for language and code page "i". 
			if ( VerQueryValueW(pVersion, SubBlock, &lpBuffer, &puLen) )
			{
				*strVersion = _wcsdup((const wchar_t*) lpBuffer);
				SAFE_DELETE(pVersion);
				return puLen;
			}
		}
	}

	SAFE_DELETE(pVersion);
	return 0;
}

bool str_replace(char *src, char *dst, int dstlen, char org, char pls)
{
	if (!src || !dst || dstlen < (int)safe_strlen(src))
		return false;

	int i = 0;
	for(; i < (int)safe_strlen(src) ; i++)
	{
		if(src[i] == org)
			dst[i] = pls;
		else
			dst[i] = src[i];
	}
	dst[i] = 0;
	return true;
}

__int64 GetRand64()
{
	__int64 ret;
	srand(GetTickCount());
	*(int*)&ret = rand();
	*((int*)&ret + 1) = rand();
	ret ^= 0x453645255425b4c5;
	return ret;		 
}

bool GetOnlyFileName(char *fullPath, char *fileName)
{
	if ( !fullPath || !fileName )	return false;
	int i;
	int nlen = safe_strlen(fullPath);
	for ( i = nlen; fullPath[i] != '/' && fullPath[i] != '\\' && i > 0 ; i-- );
	safe_strcpy(fileName, fullPath + i + 1);

	nlen = safe_strlen(fileName);
	for ( i = nlen; fileName[i] != '.'; i-- );
	fileName[i] = 0;
	return true;
}

int SetFP(char *path, char *pr, UINT nLen)
{
	int nwlen = 0;
	FILE *fp = utf8_fopen(path, "wb");
	if ( fp )
	{
		nwlen = fwrite((const void*)pr, 1, nLen, fp);
		SAFE_FCLOSE(fp);
	}
	return nwlen;
}

int myfread(void *_DstBuf, uint64 nBytes, FILE *fp, uint64 offset)
{
	int errCode = ERR_OK;
	if ( !fp )	return ERR_FILE_MANAGE;
	 if ( _fseeki64(fp, offset, SEEK_SET) )
	//_fseeki64(fp, offset, SEEK_SET);
		return ERR_INVLAID_IBD;
	if ( fread(_DstBuf, 1, (size_t)nBytes, fp) < nBytes )
		return ERR_INVLAID_IBD;
	return ERR_OK;
}

bool freadandfwrite(FILE *fpRead, uint64 nSeek, FILE *fpWrite, uint64 nlenWrite)
{
	if ( !fpRead || !fpWrite || !nlenWrite )
		return false;

	if ( _fseeki64(fpRead, nSeek, SEEK_SET) )
		return false;

#define ONEREADSIZE		0x1000
	BYTE	fBuf[ONEREADSIZE];
	DWORD nForWrite = 0;
	int nRealRead = 0;

	while(nlenWrite > 0)
	{
		if ( nlenWrite >= ONEREADSIZE )
			nForWrite = ONEREADSIZE;
		else
			nForWrite = nlenWrite;

		nRealRead = fread(fBuf, 1, nForWrite, fpRead);
		if ( nRealRead )
			fwrite(fBuf, 1, nRealRead, fpWrite);

		nlenWrite -= nForWrite;
	}
	return true;
}


bool IsBplist(BYTE *pBplist)
{
	if ( !memcmp(pBplist, "bplist00", 8) )
		return true;
	return false;
}

void Time_tToSystemTime(time_t dosTime, SYSTEMTIME *systemTime)
{
	LARGE_INTEGER jan1970FT = {0};
	jan1970FT.QuadPart = 116444736000000000I64; // january 1st 1970

	LARGE_INTEGER utcFT = {0};
	utcFT.QuadPart = ((unsigned __int64)dosTime)*10000000 + jan1970FT.QuadPart;

	FileTimeToSystemTime((FILETIME*)&utcFT, systemTime);
}


void SystemTimeToTextTime(SYSTEMTIME sysTime, char *strTime)
{
	int dYear, dMonth, dDay, dHour, dMinute, dSecond;
	//memset(&sysTime, 0, sizeof(SYSTEMTIME));
	sprintf(strTime,"%04d%02d%02d%02d%02d%02d"
		,(DWORD)sysTime.wYear
		,(DWORD)sysTime.wMonth
		,(DWORD)sysTime.wDay
		,(DWORD)sysTime.wHour
		,(DWORD)sysTime.wMinute
		,(DWORD)sysTime.wSecond);	
}


void TextTimeToSystemTime(char *strTime, SYSTEMTIME *sysTime)
{
	int dYear, dMonth, dDay, dHour, dMinute, dSecond;
	memset(sysTime, 0, sizeof(SYSTEMTIME));
	sscanf(strTime,"%4d%2d%2d%2d%2d%2d",&dYear,&dMonth,&dDay,&dHour,&dMinute,&dSecond);
	sysTime->wYear = dYear;
	sysTime->wMonth = dMonth;
	sysTime->wDay = dDay;
	sysTime->wHour = dHour;
	sysTime->wMinute = dMinute;
	sysTime->wSecond = dSecond;	
}

SYSTEMTIME DoubleToSystemTime(double dT)
{
	return TimetToSystemTime(dT + 31 * 3.15569e7 + 3600 * 12 + 100);
}

SYSTEMTIME TimetToSystemTime(time_t t)
{

	FILETIME ft;

	SYSTEMTIME pst;

	LONGLONG nLL = Int32x32To64(t, 10000000) + 116444736000000000;

	ft.dwLowDateTime = (DWORD)nLL;

	ft.dwHighDateTime = (DWORD)(nLL >> 32);

	FileTimeToSystemTime(&ft, &pst);

	return pst;

}
_declspec(dllexport) void OutputDebugMessage(const char * format, ...)
{
	char	buffer[1024];
	va_list	arglist;
	va_start(arglist, format);
	vsprintf(buffer, format, arglist);
	//OutputDebugStringA("\n");
	OutputDebugStringA(buffer);
}

DWORD GetAlignmentAddress(DWORD baseAddress)
{
	static DWORD szAlign = 0;
	if ( !szAlign )
	{
		SYSTEM_INFO sysInfo = {0};
		GetSystemInfo(&sysInfo);
		szAlign = sysInfo.dwAllocationGranularity;
	}

	DWORD dwRet = 0;
	dwRet = (baseAddress / szAlign) * szAlign;
	return dwRet;
}
//FILE *utf8_fopen(char *filename, char *openmode)
//{
//	FILE *fp = NULL;
//	if ( !filename || !openmode )
//		return NULL;
//
//	int nfLen = safe_strlen(filename);
//	int noLen = safe_strlen(openmode);
//	WCHAR *wstrFile = (WCHAR*)malloc(nfLen * 3);
//	WCHAR *wstrMode = (WCHAR*)malloc(noLen * 3);
//	if ( MultiByteToWideChar(CP_UTF8, 0, filename, nfLen, wstrFile, nfLen) 
//		&& MultiByteToWideChar(CP_UTF8, 0, openmode, noLen, wstrMode, noLen) )
//	{
//		fp = _wfopen(wstrFile, wstrMode);
//	}
//	free(wstrFile);
//	free(wstrMode);
//	return fp;
//}

char* GetDirectoryPath(char *dirPath)
{
	if ( !dirPath || safe_strlen(dirPath) <= 1 )
		return NULL;

	char *retPath = strdup(dirPath);
	int i = safe_strlen(retPath);
	for(; i > 0, retPath[i] != '/' ; i--);
	retPath[i] = 0;
	return retPath;
}

uint64_t getModifTime(const WCHAR *filepath)
{
	FILETIME createTime, lastAccessTime, lastModifTime, sys_basistime;
	HANDLE h = CreateFileW(filepath, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (h == NULL)
		return -1;

	GetFileTime(h, &createTime, &lastAccessTime, &lastModifTime);
	uint64_t retval = 0;

	retval /= WINDOWS_TICK;
	CloseHandle(h);

	SYSTEMTIME sysTime;
	sysTime.wYear = 1970;
	sysTime.wMonth = 1;
	sysTime.wDay = 1;
	sysTime.wHour = 0;
	sysTime.wMinute = 0;
	sysTime.wSecond = 0;
	sysTime.wDayOfWeek = 0;
	sysTime.wMilliseconds = 0;

	SystemTimeToFileTime(&sysTime, &sys_basistime);
	retval = (lastModifTime.dwHighDateTime - sys_basistime.dwHighDateTime);
	retval = retval << 32;
	retval |= (lastModifTime.dwLowDateTime - sys_basistime.dwLowDateTime);

	retval /= WINDOWS_TICK;

	return retval;
}

uint64_t getModifTimeFromLinuxEpoch(WCHAR *filepath)
{
	uint64_t modifTime = getModifTime(filepath);
	if (modifTime < 0)
		return -1;

	return modifTime - SEC_TO_UNIX_EPOCH;
}

UINT GetFileSize(const WCHAR * filename)
{
	HANDLE hFile;
	if ( !filename )	return 0;
	hFile = CreateFileW(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if ( hFile == (HANDLE)-1 )
		return 0;

	DWORD high;
	DWORD low =	::GetFileSize(hFile, &high);
	CloseHandle(hFile);
	return low;
}

int GetRegistSoftwarePathW(WCHAR *path, UINT uSize)
{
	if ( !path )	return 0;
	lstrcpyW(path, L"SOFTWARE\\");
	if ( Is64bitOS() )
		lstrcatW(path, L"Wow6432Node\\");
	return lstrlenW(path);
}

int GetITunesPathW(WCHAR *path, UINT uSize)
{
	if ( !path )	return 0;

	int nResult = 0;
	DWORD nSize = uSize;
	DWORD dwType = REG_SZ;
	WCHAR strKey[MAX_STR];
	int i;

	HKEY hSubKey = NULL;

	GetRegistSoftwarePathW(strKey, MAX_STR);
	lstrcatW(strKey, L"Apple Computer, Inc.\\iPod\\RegisteredApps\\4");

	if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, strKey, 0, KEY_READ, &hSubKey) )
	{
		if ( ERROR_SUCCESS == RegQueryValueExW(hSubKey, L"path", NULL, &dwType, (LPBYTE)path, &nSize) )
		{			
			for ( i = wcslen(path); i > 0 && path[i] != L'\\'; i-- );
			if ( path[i] == L'\\' )
			{
				path[i + 1] = 0;
				nResult = lstrlenW(path);
			}
		}
		RegCloseKey(hSubKey);
	}

	return nResult;
}

bool compare_ipodPath(char *path1, char *path2)
{
	if ( !path1 || !path2 )
		return false;
	char buf1[MAX_FNAME];
	char buf2[MAX_FNAME];

	str_replace(path1, buf1, safe_strlen(path1), '/', ':');
	str_replace(path2, buf2, safe_strlen(path2), '/', ':');

	if ( _strcmpi(buf1, buf2) == 0 )
		return true;
	return false;
}

BOOL IsDots(const WCHAR* str) {
	if(wcscmp(str,L".") && wcscmp(str,L"..")) 
		return FALSE;
	return TRUE;
}

#include <sys/stat.h>

BOOL DeleteDirectory(const WCHAR* sPath) {
	HANDLE hFind;  // file handle
	WIN32_FIND_DATAW FindFileData;

	WCHAR DirPath[MAX_PATH];
	WCHAR FileName[MAX_PATH];

	wcscpy(DirPath,sPath);
	wcscat(DirPath,L"\\*");    // searching all files
	wcscpy(FileName,sPath);
	wcscat(FileName,L"\\");

	hFind = FindFirstFileW(DirPath,&FindFileData); // find the first file
	if(hFind == INVALID_HANDLE_VALUE) return FALSE;
	wcscpy(DirPath,FileName);

	bool bSearch = true;
	while(bSearch) { // until we finds an entry
		if(FindNextFileW(hFind,&FindFileData)) {
			if(IsDots(FindFileData.cFileName)) continue;
			wcscat(FileName,FindFileData.cFileName);
			if((FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {

				// we have found a directory, recurse
				if(!DeleteDirectory(FileName)) { 
					FindClose(hFind); 
					return FALSE; // directory couldn't be deleted
				}
				RemoveDirectoryW(FileName); // remove the empty directory
				wcscpy(FileName,DirPath);
			}
			else {
				if(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					_wchmod(FileName, _S_IWRITE); // change read-only file mode
				if(!DeleteFileW(FileName)) {  // delete the file
					FindClose(hFind); 
					return FALSE; 
				}                 
				wcscpy(FileName,DirPath);
			}
		}
		else {
			if(GetLastError() == ERROR_NO_MORE_FILES) // no more files there
				bSearch = false;
			else {
				// some error occured, close the handle and return FALSE
				FindClose(hFind); 
				return FALSE;
			}

		}

	}
	FindClose(hFind);  // closing file handle

	return RemoveDirectoryW(sPath); // remove the empty directory

}

void CallSystemCBDll()
{
	char modPath[MAX_FNAME];
	bool bLoadSystemDll = false;

	if ( Is64bitOS() )
		GetSystemWow64DirectoryA(modPath, MAX_FNAME);
	else 
		GetSystemDirectoryA(modPath, MAX_FNAME); 

	strcat(modPath, "\\");
	strcat(modPath, "cryptbase.dll");

	if ( GetFP(modPath, NULL) <= 0 )
		return;

	HMODULE hModCryptBase = GetModuleHandleA("cryptbase.dll");
	if ( hModCryptBase )
	{
		GetModuleFileNameA(hModCryptBase, modPath, MAX_FNAME);

		if ( strstr(MakeLower(modPath), "windows") )
			bLoadSystemDll = true;
		else
			FreeLibrary(hModCryptBase);
	}

	if ( !bLoadSystemDll )
	{
		// 		GetModuleFileNameA(NULL, modPath, MAX_FNAME);
		// 		char *fName = GetFileNamePos(modPath);
		// 		strcpy(fName, "cryptbase.dll");

		if ( !LoadLibraryA(modPath) )
			LoadLibraryA("cryptbase.dll");
	}
}

void CallSamDirDll()
{
	char modPath[MAX_FNAME];
	bool bLoadSystemDll = false;

	HMODULE hModCryptBase = GetModuleHandleA("cryptbase.dll");
	if ( hModCryptBase )
	{
		GetModuleFileNameA(hModCryptBase, modPath, MAX_FNAME);

		if ( strstr(MakeLower(modPath), "windows") )
		{
			FreeLibrary(hModCryptBase);
			bLoadSystemDll = true;
		}
	}

	if ( bLoadSystemDll )
	{
		// 		GetModuleFileNameA(NULL, modPath, MAX_FNAME);
		// 		char *fName = GetFileNamePos(modPath);
		// 		strcpy(fName, "cryptbase.dll");
		GetModuleFileNameA(NULL, modPath, MAX_FNAME);
		*(char*)GetFileNamePos(modPath) = NULL;
		//strcat(modPath, "\\");
		strcat(modPath, "cryptbase.dll");
		LoadLibraryA(modPath);
	}
}

int DeleteDirectory(const std::wstring &refcstrRootDirectory,
	bool              bDeleteSubdirectories = true)
{
	bool            bSubdirectory = false;       // Flag, indicating whether
	// subdirectories have been found
	HANDLE          hFile;                       // Handle to directory
	std::wstring     strFilePath;                 // Filepath
	std::wstring     strPattern;                  // Pattern
	WIN32_FIND_DATAW FileInformation;             // File information


	strPattern = refcstrRootDirectory + L"\\*.*";
	hFile = ::FindFirstFileW(strPattern.c_str(), &FileInformation);
	if(hFile != INVALID_HANDLE_VALUE)
	{
		do
		{
			if(FileInformation.cFileName[0] != L'.')
			{
				strFilePath.erase();
				strFilePath = refcstrRootDirectory + L"\\" + FileInformation.cFileName;

				if(FileInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					if(bDeleteSubdirectories)
					{
						// Delete subdirectory
						int iRC = DeleteDirectory(strFilePath, bDeleteSubdirectories);
						if(iRC)
							return iRC;
					}
					else
						bSubdirectory = true;
				}
				else
				{
					// Set file attributes
					if(::SetFileAttributes(strFilePath.c_str(),
						FILE_ATTRIBUTE_NORMAL) == FALSE)
						return ::GetLastError();

					// Delete file
					if(::DeleteFileW(strFilePath.c_str()) == FALSE)
						return ::GetLastError();
				}
			}
		} while(::FindNextFile(hFile, &FileInformation) == TRUE);

		// Close handle
		::FindClose(hFile);

		DWORD dwError = ::GetLastError();
		if(dwError != ERROR_NO_MORE_FILES)
			return dwError;
		else
		{
			if(!bSubdirectory)
			{
				// Set directory attributes
				if(::SetFileAttributes(refcstrRootDirectory.c_str(),
					FILE_ATTRIBUTE_NORMAL) == FALSE)
					return ::GetLastError();

				// Delete directory
				if(::RemoveDirectory(refcstrRootDirectory.c_str()) == FALSE)
					return ::GetLastError();
			}
		}
	}

	return 0;
}