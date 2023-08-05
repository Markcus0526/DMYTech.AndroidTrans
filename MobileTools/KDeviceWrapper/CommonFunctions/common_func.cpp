#include "stdafx.h"
#include "CommonFunctions.h"

extern "C"
{
_declspec(dllexport) 	char* GetFileExtPos(char *path)
{
	if ( !path )
		return NULL;

	int i = safe_strlen(path);
	for(; i > 0, path[i] != '.' ; i--);

	if ( path[i] == '.' )
		return path + i + 1;
	else
		return NULL;
}

_declspec(dllexport) char* GetMobileFileNamePos(char *path)
{
	if ( !path )
		return NULL;

	int i = safe_strlen(path);
	for(; i > 0, path[i] != '/' ; i--);

	if ( path[i] == '/' )
		return path + i + 1;
	else
		return NULL;
}

_declspec(dllexport) char* GetFileNamePos(char *path)
{
	if ( !path )
		return NULL;

	int i = safe_strlen(path);
	for(; i > 0, path[i] != '\\' && path[i] != '/' ; i--);

	if ( path[i] == '\\' || path[i] == '/' )
		return path + i + 1;
	else
		return NULL;
}

_declspec(dllexport) __int64 get_filesize_fp(FILE *fp)
{
	if (!fp)
		return -1;

	uint64 nCurSeek = _ftelli64(fp);

	fseek( fp, 0, SEEK_END );
	uint64 nSize = _ftelli64(fp);

	_fseeki64(fp, nCurSeek, SEEK_SET);

	return nSize;
}

_declspec(dllexport) __int64 get_filesize(char *path)
{
	FILE *pFile = NULL;

	if (!path)
		return -1;

	// get the file stream
	pFile = utf8_fopen( path, "rb" );

	if (!pFile)
		return -1;

	__int64 nSize = get_filesize_fp(pFile);

	// close stream and release buffer
	SAFE_FCLOSE( pFile );

	return nSize;
}

_declspec(dllexport) int utf8_writeFiletoFP(char *filename, FILE *fp)
{
	if ( !filename || !fp )
		return -1;
		
	VOID* pContent = NULL;
	int nFSize = GetFP(filename, &pContent);

	if ( nFSize <= 0 )
		return nFSize;

	fwrite(pContent, 1, nFSize, fp);

	SAFE_FREE(pContent);
}

_declspec(dllexport) FILE *utf8_fopen(const char *filename, const char *openmode)
{
	FILE *fp = NULL;
	if ( !filename || !openmode )
		return NULL;

	int nfLen = safe_strlen(filename);
	int noLen = safe_strlen(openmode);
	WCHAR *wstrFile = (WCHAR*)malloc(nfLen * 3);
	WCHAR *wstrMode = (WCHAR*)malloc(noLen * 3);
	if ( MultiByteToWideChar(CP_UTF8, 0, filename, nfLen + 1, wstrFile, nfLen + 1) 
		&& MultiByteToWideChar(CP_UTF8, 0, openmode, noLen + 1, wstrMode, noLen + 1) )
	{
		fp = _wfopen(wstrFile, wstrMode);
	}
	free(wstrFile);
	free(wstrMode);
	return fp;
}

_declspec(dllexport) bool get_Unic_from_utf8(const char* strUtf8, WCHAR *wstrUnic)
{
	if ( !strUtf8 || !wstrUnic )	return false;

	int nLen = safe_strlen(strUtf8);
	nLen++;
	//if ( nLen > )

	if ( MultiByteToWideChar(CP_UTF8, 0, strUtf8, nLen, wstrUnic, nLen) )
	{
		return true;
	}

	return false;
}

_declspec(dllexport) bool get_utf8_from_ansi(const char* strAnsi, char *strUtf8)
{
	if ( !strAnsi || !strUtf8 )
		return NULL;

	//const char * strUtf8 = NULL;

	bool bRet = false;
	int nlen = safe_strlen(strAnsi) + 1;	
	int nWlen = 0;
	int nU8len = 0;
	WCHAR *wstr = NULL;

	nWlen = MultiByteToWideChar(CP_ACP, 0, strAnsi, nlen, NULL, 0 );
	if ( nWlen )
	{
		nWlen++;
		wstr = new WCHAR[nWlen];
		if ( MultiByteToWideChar(CP_ACP, 0, strAnsi, nlen, wstr, nWlen) )
		{
			bRet = get_utf8_from_unic(wstr, strUtf8);
		}
	}
	
	SAFE_DELETE(wstr);

	return bRet;
}

_declspec(dllexport) bool get_ansi_from_utf8(const char* strUtf8, char *strAnsi)
{
	bool bRet = false;
	WCHAR wstr[MAX_STR];
	if ( !strUtf8 || strAnsi)
		return false;
		
	if ( !get_Unic_from_utf8(strUtf8, wstr) )
		return false;
	
	int nWlen = 0;
	int nU8len = 0;

	nWlen = wcslen(wstr) + 1;

	nWlen = WideCharToMultiByte(CP_ACP, 0, wstr, nWlen, strAnsi, 0x1000, NULL, NULL );
	if ( nWlen )
	{
		return true;
	}

	return false;
}

_declspec(dllexport) bool get_ansi_from_unic(const WCHAR* strUnic, char *strAnsi)
{
	if ( !strUnic || !strAnsi )
		return false;
	
	BOOL bRet = FALSE;
	int nlen = wcslen(strUnic) + 1;	
	int nWlen = 0;
	int nU8len = 0;	

	nWlen = WideCharToMultiByte(CP_ACP, 0, strUnic, nWlen, strAnsi, 0x1000, NULL, NULL );
	if ( nWlen )
	{
		return true;
	}

	return false;
}

CHAR *bufStr = NULL;
LPSTR GetCHAR(WCHAR *wStr)
{
	static UINT nLength = 0;

	UINT nStrLength = (UINT)wcslen(wStr);
	if ( nStrLength == 0 )
		return NULL;

	if ( nStrLength > nLength )
	{
		nLength = nStrLength;

		if ( bufStr )	delete bufStr;		
		bufStr = new CHAR[nLength * 2 + 2];
	}

	if ( WideCharToMultiByte(CP_ACP, 0, wStr, -1, bufStr, nLength * 2 + 2, NULL, NULL) )
		return bufStr;
	else
		return NULL;
}

void	FreeCHAR()
{
	SAFE_DELETE(bufStr);
}

_declspec(dllexport) bool get_utf8_from_unic(const WCHAR* wstrUnic, char *strUtf8)
{
	if ( !wstrUnic || !strUtf8 ) return NULL;

	//static char strUtf8[0x1000];

	bool bRet = false;
	int nWlen = wcslen(wstrUnic) + 1;
	int nU8len = 0;

	nU8len = WideCharToMultiByte(CP_UTF8, 0, wstrUnic, nWlen, NULL, 0, NULL, NULL);
	if ( nU8len )
	{
		//nU8len++;
		if ( nU8len >= 0x1000 )
			nU8len = 0xFFF;
		
		if ( WideCharToMultiByte(CP_UTF8, 0, wstrUnic, nWlen, strUtf8, nU8len, NULL, NULL) )
			bRet = true;					
	}

	return bRet;
}

BYTE GetRandNonZero()
{
	BYTE val = (BYTE)(rand() + GetTickCount());
	if ( val )
		return val;
	else
		return GetRandNonZero();
}

_declspec(dllexport) char* getNewUUID()
{
	static char uuid[UUID_SIZE + 1];

	sprintf(uuid
		, "{%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X}"
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		, GetRandNonZero()
		);

	return uuid;
}

_declspec(dllexport) int safe_strcmp(const char* str1, const char* str2)
{
	if ( !str1 )
	{
		if ( !str2 )
			return 0;
		else if ( !safe_strlen(str2) )
			return 0;
		else
			return -1;
	}
	else if ( !str2 )
	{
		if ( !safe_strlen(str1) )
			return 0;
		else
			return 1;
	}
	else
	{
		return stricmp(str1, str2);
	}
}

//void MakeLower(const char *orgString, char *lowString)
//{	
//	int nLen = safe_strlen(orgString);
//	int i = 0;
//	for ( i = 0; i < nLen; i++)
//	{
//		if ( 'A' <= orgString[i] && orgString[i] <= 'Z' )
//		{
//			static char nDiffLM = 'A' - 'a';
//			lowString[i] = orgString[i] - nDiffLM;
//		}
//		else
//			lowString[i] = orgString[i];
//	}
//	lowString[i] = 0;
//}

_declspec(dllexport) char* safe_strstr(const char* str1, const char* str2)
{
	if ( !str1 )
	{
		return NULL;
	}
	else if ( !str2 )
	{
		return NULL;
	}
	else
	{
		int nStr1 = safe_strlen(str1);
		int nStr2 = safe_strlen(str2);

		char *str1_lower = strdup(MakeLower((char*)str1));
		char *str2_lower = strdup(MakeLower((char*)str2));
		
		char *findStr = strstr(str1_lower, str2_lower);

		char *orgFindStr = NULL;

		if (findStr)
		{
			orgFindStr = (char*)str1 + (findStr - str1_lower);
		}

		SAFE_FREE(str1_lower);
		SAFE_FREE(str2_lower);

		return orgFindStr;
	}
}

_declspec(dllexport) int safe_strlen(const char *str)
{
	if ( str == NULL )
		return 0;
	else
		return strlen(str);
}

_declspec(dllexport) char* safe_strcpy(char * dst, const char * src)
{
	if ( !dst )
		return NULL;
	if ( !src )
	{
		dst[0] = NULL;
		return dst;
	}
	
	return strcpy(dst, src);
}

_declspec(dllexport) void plist_to_file(plist_t plist, char *pPath, bool bVir)
{
#ifndef RJW_DEBUG
	if ( bVir )	return;
#endif
	
	char *pBin = NULL;
	uint32_t nLength = 0;
	plist_to_xml(plist, &pBin, &nLength);
//	if ( !bVir )	OutLogFile()
	if ( !pBin )
		return;

	FILE *fp = utf8_fopen(pPath, "wb");
	if ( fp )
	{
		fwrite(pBin, nLength, 1, fp);
		SAFE_FCLOSE(fp);
	}

	SAFE_FREE(pBin);
	if ( !bVir )
		plist_safe_free(plist);
}

_declspec(dllexport) int GetFP(char *path, void **pr)
{
	FILE *fp = utf8_fopen(path, "rb");
	if ( !fp )	return -1;
	fseek(fp, 0, SEEK_END);
	int nSize = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	if ( pr )
	{
		void *p = malloc(nSize);
		fread(p, 1, nSize, fp);
		*pr = p;
	}
	else
	{
	}
	fclose(fp);
	return nSize;
}

void OutLogFile(const char * format, ...)
{
	return;
	char	buffer[1024];
	va_list	arglist;
	va_start(arglist, format);
	vsprintf(buffer, format, arglist);
	// 	OutputDebugStringA("\n");
	// 	OutputDebugStringA(buffer);
	CreateDirectoryA("c:\\temp1", NULL);

	HANDLE hf = CreateFileA("c:\\temp1\\log.txt", GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	SetFilePointer(hf, 0, 0, SEEK_END);
	DWORD dwSize;
	WriteFile(hf, "\n", 1, &dwSize, NULL);

	SYSTEMTIME st;
	GetSystemTime(&st);

	char bufTime[100];
	sprintf(bufTime, "[%d:%d:%d %d] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
	WriteFile(hf, bufTime, (DWORD)safe_strlen(bufTime), &dwSize, NULL);

	WriteFile(hf, buffer, safe_strlen(buffer), &dwSize, NULL);
	CloseHandle(hf);
}

BOOL VALID_TIME(SYSTEMTIME x)
{
	if (x.wMonth == 0 && x.wYear == 0 && x.wDay == 0)
		return FALSE;
	return TRUE;
}

#define Finished L"RFD"
#define INSTTIME L"Rec"
#define APPNAME L"IOS_HELP"

_declspec(dllexport) BOOL GetExpired()
{
	HKEY hSubKey = NULL;
	BYTE expiredDays[10];
	WCHAR wstrKey[MAX_STR];
	//BYTE *BufInstalled = new BYTE[10000];
	SYSTEMTIME	installTime;
	SYSTEMTIME	currentTime;
	BOOL bFirst = TRUE;
	LSTATUS state = ERROR_SUCCESS;
	
	GetSystemTime(&currentTime);

	lstrcpyW(wstrKey, L"SOFTWARE\\");
	if ( Is64bitOS() )
	{
		lstrcatW(wstrKey, L"Wow6432Node");
		lstrcatW(wstrKey, L"\\");
	}
	lstrcatW(wstrKey, L"dmy");

	if ( ERROR_SUCCESS == RegOpenKeyExW(HKEY_LOCAL_MACHINE, wstrKey, 0, KEY_ALL_ACCESS, &hSubKey) )
	{		
		DWORD nSize = 200;
		DWORD dwType = REG_SZ;
		DWORD dwFinished = 0;

		//If finish flag value is there
		//GetProfileStringW(APPNAME, Finished, )
		if ( ERROR_SUCCESS == RegQueryValueExW(hSubKey, Finished, NULL, &dwType, (LPBYTE)&dwFinished, &nSize) ) 
		{
			// If the value is TRUE, Expired
			if ( dwFinished ) 
			{
				RegCloseKey(hSubKey);
				return FALSE;
			}
		}
		else // If not there, 
		{
			dwFinished = 0;
			state = RegSetValueExW(hSubKey, Finished, 0, REG_DWORD, (const BYTE*)&dwFinished, sizeof(DWORD));
		}

		dwType = REG_BINARY;
		nSize = sizeof(SYSTEMTIME);
		if ( ERROR_SUCCESS == ( state = RegQueryValueExW(hSubKey, INSTTIME, NULL, &dwType, (LPBYTE)&installTime, &nSize)) ) //
		{
			bFirst = FALSE;
			int dwDaysCurrent = currentTime.wYear * 365 + currentTime.wMonth * 30 + currentTime.wDay;
			int dwDaysInstall = installTime.wYear * 365 + installTime.wMonth * 30 + installTime.wDay;

			if ( dwDaysCurrent - dwDaysInstall > 30 || dwDaysCurrent - dwDaysInstall < 0 )
			{
				dwFinished = 1;
				RegSetValueExW(hSubKey, Finished, 0, REG_DWORD, (const BYTE*)&dwFinished, sizeof(DWORD));

				RegCloseKey(hSubKey);
				return	FALSE;
			}
		}
		else
		{
			if ( ERROR_SUCCESS == RegSetValueExW(hSubKey, INSTTIME, 0, REG_BINARY, (const BYTE*)&currentTime, sizeof(SYSTEMTIME)) )
			{
				RegCloseKey(hSubKey);
				return TRUE;
			}
		}
	}
	else
	{
		if ( ERROR_SUCCESS != RegCreateKeyW(HKEY_LOCAL_MACHINE, wstrKey, &hSubKey) )
		{
			return FALSE;
		}
	}

	if ( bFirst )
	{
		if ( ERROR_SUCCESS == RegSetValueExW(hSubKey, INSTTIME, 0, REG_BINARY, (const BYTE*)&currentTime, sizeof(SYSTEMTIME)) )
		{
			RegCloseKey(hSubKey);
			return TRUE;
		}
	}

	if ( hSubKey )
		RegCloseKey(hSubKey);
	return TRUE;
}

#define pathTemp "c:\\IOSTEMP\\"

_declspec(dllexport) void OutPutStringToFile(const char * format, ...)
{
//	return;
	char	buffer[2024];
	va_list	arglist;
	va_start(arglist, format);
	vsprintf(buffer, format, arglist);

	static HANDLE hfFile = NULL;
	if ( hfFile <= 0 )
	{
		CreateDirectoryA(pathTemp, NULL);
		char aaa[1000];
		wsprintfA(aaa, "%s1.txt", pathTemp);

		//hfFile = CreateFileA(aaa, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		//if (hfFile == INVALID_HANDLE_VALUE)
		{
			hfFile = CreateFileA(aaa, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
			if ( hfFile == INVALID_HANDLE_VALUE )
			{
				return;
			}
		}	
	}

	DWORD dwBuf;

	SYSTEMTIME st;
	GetSystemTime(&st);

	char bufTime[100];
	sprintf(bufTime, "[%d:%d:%d %d](%04x) ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, GetCurrentThreadId());
	WriteFile(hfFile, bufTime, (DWORD)safe_strlen(bufTime), &dwBuf, NULL);
	WriteFile(hfFile, buffer, (DWORD)safe_strlen(buffer), &dwBuf, NULL);
	WriteFile(hfFile, "\r\n", 2, &dwBuf, NULL);	
	//CloseHandle(hfFile);
}

_declspec(dllexport) int MAX_VALUE(int x1, int x2)
{
	int res = x1;

	if (x1 > x2)
		res = x1;
	else
		res = x2;

	return res;
}

_declspec(dllexport) char* getFileExtension(char* fileName, char *extension, int extenlen)
{
	char* ext;

	if (!fileName || !extension)
		return "";


	ext = strrchr(fileName, '.');

	if(ext == NULL)
	{
		return "";
	}
	else if (ext + 1)
	{
		strncpy(extension, ext + 1, extenlen);

		return extension;
	}
	else
		return "";
}

_declspec(dllexport) char* eliminateNull(char* str)
{
	if (!str)
		return "";
	else 
		return str;
}

_declspec(dllexport) void convertCharFromInt64(long long data, char* data_str)
{
	int c =0;
	int i = 0;
	long long tmp_data = data;
	int minus_flag = 0;
	if(tmp_data < 0)
	{
		minus_flag = 1;
		tmp_data = -tmp_data;
	}
	while (tmp_data>0)
	{
		c = tmp_data % 10;
		for(int j = i-1; j >=0; j--)
		{
			data_str[j+1] = data_str[j];
		}
		data_str[0] = c+48;
		tmp_data = tmp_data / 10;
		i++;
	}
	if(minus_flag == 1)
	{
		for(int j = i-1; j >=0; j--)
		{
			data_str[j+1] = data_str[j];
		}
		data_str[0]='-';
		data_str[i+1] = 0;
	}else
	{
		data_str[i] = 0;
	}

}

_declspec(dllexport) wchar_t* GetWC(const char *c)
{
	const size_t cSize = safe_strlen(c)+1;
	wchar_t* wc = new wchar_t[cSize];
	mbstowcs(wc, c, cSize);
	return wc;
}

_declspec(dllexport) char* MakeLower(char *text)
{
	if ( !text )	return NULL;
	static char lowerStr[MAX_STR];
	static char nDiffLM = 'A' - 'a';
	
	int nLen = safe_strlen(text);
	int i;
	for(i = 0; i < nLen; i++)
	{
		char curChar = text[i];
		if ( 'A' <= curChar && curChar <= 'Z' )
			lowerStr[i] = curChar - nDiffLM;
		else
			lowerStr[i] = curChar;
	}
	lowerStr[i] = 0;

	return lowerStr;
}

_declspec(dllexport) char* MakeUpper(char *text)
{
	if ( !text )	return NULL;
	static char lowerStr[MAX_STR];
	static char nDiffLM = 'A' - 'a';

	int nLen = safe_strlen(text);
	int i;
	for(i = 0; i < nLen; i++)
	{
		char curChar = text[i];
		if ( 'a' <= curChar && curChar <= 'z' )
			lowerStr[i] = curChar + nDiffLM;
		else
			lowerStr[i] = curChar;
	}
	lowerStr[i] = 0;

	return lowerStr;
}

_declspec(dllexport) WCHAR* GetMainModuleDirPath()
{
	static WCHAR strPath[MAX_WFNAME] = {};

	if ( strPath[0] == 0 )
	{
		GetModuleFileNameW(NULL, strPath, MAX_FNAME);
		int i;
		for(i = wcslen(strPath); strPath[i] != L'\\' && strPath[i] != L'/' && i >= 0; i--);
		strPath[i + 1] = 0;
	}
	return strPath;
}

_declspec(dllexport) WCHAR* GetMainModulePath()
{
	static WCHAR strPath[MAX_WFNAME] = {};

	if ( strPath[0] == 0 )
	{
		GetModuleFileNameW(NULL, strPath, MAX_FNAME);
	}
	return strPath;
}

#include "Shldisp.h"

BOOL CreateEmptyZipFile(BSTR strPath)
{
	BYTE startBuffer[] = {80, 75, 5, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	FILE *f = _wfopen(strPath, _T("wb"));
	//strPath.ReleaseBuffer();
	if ( f )
	{
		fwrite(startBuffer,sizeof(startBuffer),1,f);
		fclose(f); 
		return TRUE;
	}
	return FALSE;
}

_declspec(dllexport) void ZipFile(BSTR strSrc, BSTR strDest)
{
	//Create an empty zip file
	if ( !CreateEmptyZipFile(strDest) )
		return;

// 	BSTR bstrSource = strSrc.AllocSysString();
// 	BSTR bstrDest = strDest.AllocSysString();

	HRESULT hResult = S_FALSE;
	IShellDispatch *pIShellDispatch = NULL;
	Folder *pToFolder = NULL;		
	VARIANT variantDir, variantFile, variantOpt;

	CoInitialize(NULL);

	hResult = CoCreateInstance(CLSID_Shell, NULL, CLSCTX_INPROC_SERVER, 
		IID_IShellDispatch, (void **)&pIShellDispatch);

	if (SUCCEEDED(hResult))
	{
		VariantInit(&variantDir);
		variantDir.vt = VT_BSTR;
		variantDir.bstrVal = strDest;
		hResult = pIShellDispatch->NameSpace(variantDir, &pToFolder);

		if (SUCCEEDED(hResult))
		{
			VariantInit(&variantFile);
			variantFile.vt = VT_BSTR;
			variantFile.bstrVal = strSrc;

			VariantInit(&variantOpt);
			variantOpt.vt = VT_I4;
			variantOpt.lVal = FOF_NO_UI;

			hResult = pToFolder->CopyHere(variantFile, variantOpt);
			Sleep(1000);
			pToFolder->Release();
		}

		pIShellDispatch->Release();
	}

	CoUninitialize();
}

_declspec(dllexport) bool Unzip2Folder( BSTR lpZipFile, BSTR lpFolder)
{
	IShellDispatch *pISD;

	Folder  *pZippedFile = 0L;
	Folder  *pDestination = 0L;

	long FilesCount = 0;
	IDispatch* pItem = 0L;
	FolderItems *pFilesInside = 0L;

	VARIANT Options, OutFolder, InZipFile, Item;
	CoInitialize( NULL);
	__try{
		if (CoCreateInstance(CLSID_Shell, NULL, CLSCTX_INPROC_SERVER, IID_IShellDispatch, (void **)&pISD) != S_OK)
			return 1;

		InZipFile.vt = VT_BSTR;
		InZipFile.bstrVal = lpZipFile;
		pISD->NameSpace( InZipFile, &pZippedFile);
		if (!pZippedFile)
		{
			pISD->Release();
			return 1;
		}

		OutFolder.vt = VT_BSTR;
		OutFolder.bstrVal = lpFolder;
		pISD->NameSpace( OutFolder, &pDestination);
		if(!pDestination)
		{
			pZippedFile->Release();
			pISD->Release();
			return 1;
		}

		pZippedFile->Items(&pFilesInside);
		if(!pFilesInside)
		{
			pDestination->Release();
			pZippedFile->Release();
			pISD->Release();
			return 1;
		}

		pFilesInside->get_Count( &FilesCount);
		if( FilesCount < 1)
		{
			pFilesInside->Release();
			pDestination->Release();
			pZippedFile->Release();
			pISD->Release();
			return 0;
		}

		pFilesInside->QueryInterface(IID_IDispatch,(void**)&pItem);

		Item.vt = VT_DISPATCH;
		Item.pdispVal = pItem;

		Options.vt = VT_I4;
		Options.lVal = FOF_NO_UI;//2048 | 1024 | 512 | 16 | 4;//http://msdn.microsoft.com/en-us/library/bb787866(VS.85).aspx

		bool retval = pDestination->CopyHere( Item, Options) == S_OK;

		pItem->Release();pItem = 0L;
		pFilesInside->Release();pFilesInside = 0L;
		pDestination->Release();pDestination = 0L;
		pZippedFile->Release();pZippedFile = 0L;
		pISD->Release();pISD = 0L;

		return retval;

	}__finally    
	{
		CoUninitialize();
	}
}

_declspec(dllexport) char* ReplaceAstropChar(char *orgStr, char *bufStr)
{
	if ( !orgStr || !bufStr )
	{
		return NULL;
	}

	int nOrg = strlen(orgStr);
	int nNew = 0;
	for ( int i = 0; i < nOrg; i++ )
	{
		bufStr[nNew++] = orgStr[i];
		if (orgStr[i] == '\'')
		{
			bufStr[nNew++] = '\'';
		}
	}
	bufStr[nNew] = NULL;
	return bufStr;
}

}