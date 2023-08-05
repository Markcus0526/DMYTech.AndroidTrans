// MiscUtils.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "MiscUtils.h"

#include <iphlpapi.h>
#include <Psapi.h>
#include <stdio.h>


// http://msdn.microsoft.com/en-us/library/ms682623%28v=vs.85%29.aspx
CString CMiscUtils::getProcessNameFromID(DWORD i_nPid)
{
	TCHAR szProcessName[MAX_PATH] = TEXT("<unknown>");

	// Get a handle to the process.

	HANDLE hProcess = OpenProcess( PROCESS_QUERY_INFORMATION |
		PROCESS_VM_READ,
		FALSE, i_nPid );

	// Get the process name.

	if (NULL != hProcess )
	{
		HMODULE hMod;
		DWORD cbNeeded;

		if ( EnumProcessModules( hProcess, &hMod, sizeof(hMod), 
			&cbNeeded) )
		{
			GetModuleBaseName( hProcess, hMod, szProcessName, 
				sizeof(szProcessName)/sizeof(TCHAR) );
		}
	}

	// Release the handle to the process.

	CloseHandle( hProcess );

	return CString(szProcessName);
}

// http://stackoverflow.com/questions/4570174/how-to-get-process-name-in-c
CString CMiscUtils::getProcessPathFromID(DWORD i_nPid)
{
	HANDLE Handle = OpenProcess(
		PROCESS_QUERY_INFORMATION | PROCESS_VM_READ,
		FALSE,
		i_nPid /* This is the PID, you can find one from windows task manager */
		);
	TCHAR Buffer[MAX_PATH] = TEXT("<unknown>");

	if (Handle) 
	{
		if (GetModuleFileNameEx(Handle, 0, Buffer, MAX_PATH))
		{
			// At this point, buffer contains the full path to the executable
		}
		else
		{
			// You better call GetLastError() here
		}
		CloseHandle(Handle);
	}

	return CString(Buffer);
}

void CMiscUtils::createProcess()
{

}

// http://stackoverflow.com/questions/13193719/kill-process-started-with-shellexecuteex
void CMiscUtils::killProcess(DWORD i_nPid)
{
	HANDLE h = OpenProcess(PROCESS_TERMINATE, false, i_nPid);
	TerminateProcess(h, 1);
	CloseHandle(h);
}

bool CMiscUtils::runCmd ( CString &i_szCmd )
{
	return true;
}

bool CMiscUtils::getCmdOutput ( CString &i_szCmd, CStringList &o_arrOutputLines )
{
	CT2A utf8Param1(i_szCmd, CP_UTF8);

	FILE* pipe = _popen(utf8Param1, "r");
	if (!pipe) {
		return false;
	}

	char buffer[256];
	while(!feof(pipe)) {
		if(fgets(buffer, 256, pipe) != NULL) {
			o_arrOutputLines.AddTail(CString(buffer));
		}
	}
	_pclose(pipe);

	return true;
}


// CMiscUtils member functions
// http://stackoverflow.com/questions/15573504/getextendedtcptable-donesnt-return-the-same-result-as-netstat-ano
// http://www.mychinaworks.com/blog/lshen/2008/04/16/220/
DWORD CMiscUtils::getPidFromTcpPort(int i_nPort)
{
#if 1
	// this code requires the platform sdk.
	int nOpenedPort;
	DWORD nPid = 0;

	MIB_TCPTABLE_OWNER_PID *pTCPInfo;
	MIB_TCPROW_OWNER_PID *owner;
	DWORD size;
	DWORD dwResult;

	dwResult = GetExtendedTcpTable(NULL, &size, false, AF_INET, TCP_TABLE_OWNER_PID_LISTENER, 0);
	pTCPInfo = (MIB_TCPTABLE_OWNER_PID*)malloc(size);
	dwResult = GetExtendedTcpTable(pTCPInfo, &size, false, AF_INET, TCP_TABLE_OWNER_PID_LISTENER, 0);       
	for (DWORD dwLoop = 0; dwLoop < pTCPInfo->dwNumEntries; dwLoop++)
	{
		owner = &pTCPInfo->table[dwLoop];
		nOpenedPort = 0x0000ffff & ntohs(owner->dwLocalPort);

		if ( i_nPort == nOpenedPort ) {
			nPid = owner->dwOwningPid;
			break;
		}
	}

	return nPid;

#else

	CStringList arrCmdOutput;

	bool bRet = CProcessUtils::getCmdOutput ( CString("netstat -abo"), arrCmdOutput );
	if ( bRet == true ) {
		// TODO: parse the output
	}

	return 0;

#endif
}

// http://www.codeproject.com/Articles/3766/Fast-splitting-of-CString-objects
bool CMiscUtils::getSubString(CString& strSub, LPCTSTR lpszFullString, 
	int iFullStringLen, int iSubString, TCHAR chSep, 
	TCHAR chMagic)
{ 
	int iPos, iPosOrig, iStartPos, iEndPos, iNumMagics; 
	TCHAR* pcSubString; 
	if((lpszFullString == NULL) || 
		(iFullStringLen == 0)) 
		return false; 
	// Find substring begin 
	for(iStartPos = 0; (iStartPos < iFullStringLen) && (iSubString > 0); 
		iStartPos++) 
	{ 
		// May be separator ? 
		if(*(lpszFullString + iStartPos) == chSep) 
		{ 
			if(((iStartPos > 0) && 
				(*(lpszFullString + iStartPos - 1) != chMagic)) 
				|| (iStartPos == 0)) 
			{ 
				// Sure it is a separator! 
				iSubString--; 
			} 
		} 
	} 

	// Return empty string when nothing found 
	if(iSubString > 0) 
	{ 
		strSub.Empty(); 
		return false; 
	} 

	// Find substring end 
	iNumMagics = 0; 
	for(iEndPos = iStartPos; 
		iEndPos < iFullStringLen; 
		iEndPos++) 
	{ 
		// Count magics 
		if(*(lpszFullString + iEndPos) == chMagic) 
		{ 
			iNumMagics++; 
		} 
		// May be separator ? 
		if(*(lpszFullString + iEndPos) == chSep) 
		{ 
			if(((iEndPos > 0) && (*(lpszFullString + iEndPos - 1) 
				!= chMagic)) || (iEndPos == 0)) 
			{ 
				// Sure it is the end 
				break; 
			} 
		} 
	} 

	// Copy substring 
	pcSubString = strSub.GetBufferSetLength(
		iEndPos - iStartPos - iNumMagics); 
	iPosOrig = iStartPos; 
	iEndPos -= iStartPos; 
	if(pcSubString != NULL) 
	{ 
		for(iPos = 0; iPos < iEndPos; iPos += sizeof(TCHAR)) 
		{ 
			if(*(lpszFullString + iPosOrig) != chMagic) 
			{ 
				*(pcSubString + iPos) = *(lpszFullString + iPosOrig); 
			} 
			else 
			{ 
				iPos -= sizeof(TCHAR); 
				iEndPos -= sizeof(TCHAR); 
			} 
			iPosOrig += sizeof(TCHAR); 
		} 
		*(pcSubString + iPos) = 0; 
		return true; 
	} 
	return false; 
};

bool CMiscUtils::splitString(CString &i_szSrc, CString &i_szSep, CStringList &o_arrRes)
{
	int nTokenPos = 0;
	CString strToken = i_szSrc.Tokenize(i_szSep, nTokenPos);

	if ( nTokenPos < 0 ) {
		// if the string does not contain any sep character.
		return false;
	}

	while (!strToken.IsEmpty())
	{
		// do something with strToken
		o_arrRes.AddTail(strToken);
		// ....
		strToken = i_szSrc.Tokenize(i_szSep, nTokenPos);
	}

	return true;
}


// http://www.codeproject.com/Articles/26134/UTF-to-UTF-to-UTF-simple-CString-based-conver
CStringA CMiscUtils::UTF16toUTF8(const CStringW& utf16)
{
	LPSTR pszUtf8 = NULL;
	CStringA utf8("");

	if (utf16.IsEmpty()) 
		return utf8; //empty imput string

	size_t nLen16 = utf16.GetLength();
	size_t nLen8 = 0;

	if ((nLen8 = WideCharToMultiByte (CP_UTF8, 0, utf16, nLen16, 
		NULL, 0, 0, 0) + 2) == 2)
		return utf8; //conversion error!

	pszUtf8 = new char [nLen8];
	if (pszUtf8)
	{
		memset (pszUtf8, 0x00, nLen8);
		WideCharToMultiByte(CP_UTF8, 0, utf16, nLen16, pszUtf8, nLen8, 0, 0);
		utf8 = CStringA(pszUtf8);
	}

	delete [] pszUtf8;
	return utf8; //utf8 encoded string
}


CStringW CMiscUtils::UTF8toUTF16(const CStringA& utf8)
{
	LPWSTR pszUtf16 = NULL;
	CStringW utf16("");

	if (utf8.IsEmpty()) 
		return utf16; //empty imput string

	size_t nLen8 = utf8.GetLength();
	size_t nLen16 = 0;

	if ((nLen16 = MultiByteToWideChar (CP_UTF8, 0, utf8, nLen8, NULL, 0)) == 0)
		return utf16; //conversion error!

	pszUtf16 = new wchar_t[nLen16];
	if (pszUtf16)
	{
		wmemset (pszUtf16, 0x00, nLen16);
		MultiByteToWideChar (CP_UTF8, 0, utf8, nLen8, pszUtf16, nLen16);
		utf16 = CStringW(pszUtf16);
	}

	delete [] utf16;
	return utf16; //utf16 encoded string
}


// http://stackoverflow.com/questions/2182002/convert-big-endian-to-little-endian-in-c-without-using-provided-func
//! Byte swap unsigned short
USHORT CMiscUtils::swap_uint16( USHORT val ) 
{
	return (val << 8) | (val >> 8 );
}

//! Byte swap short
SHORT CMiscUtils::swap_int16( SHORT val ) 
{
	return (val << 8) | ((val >> 8) & 0xFF);
}

//! Byte swap unsigned int
ULONG CMiscUtils::swap_uint32( ULONG val )
{
	val = ((val << 8) & 0xFF00FF00 ) | ((val >> 8) & 0xFF00FF ); 
	return (val << 16) | (val >> 16);
}

//! Byte swap int
LONG CMiscUtils::swap_int32( LONG val )
{
	val = ((val << 8) & 0xFF00FF00) | ((val >> 8) & 0xFF00FF ); 
	return (val << 16) | ((val >> 16) & 0xFFFF);
}

ULONG64 CMiscUtils::swap_uint64( ULONG64 val )
{
	val = ((val << 8) & 0xFF00FF00FF00FF00ULL ) | ((val >> 8) & 0x00FF00FF00FF00FFULL );
	val = ((val << 16) & 0xFFFF0000FFFF0000ULL ) | ((val >> 16) & 0x0000FFFF0000FFFFULL );
	return (val << 32) | (val >> 32);
}

LONG64 CMiscUtils::swap_int64( LONG64 val )
{
	val = ((val << 8) & 0xFF00FF00FF00FF00ULL ) | ((val >> 8) & 0x00FF00FF00FF00FFULL );
	val = ((val << 16) & 0xFFFF0000FFFF0000ULL ) | ((val >> 16) & 0x0000FFFF0000FFFFULL );
	return (val << 32) | ((val >> 32) & 0xFFFFFFFFULL);
}

CStringW CMiscUtils::removeForbiddenChar(CStringW& strName)
{
	CStringW illegalChars = CStringW("\\/:?\"<>|");
	for (int i = 0; i < strName.GetLength(); i++)
	{
		if (illegalChars.Find(strName.GetAt(i)) > -1)
		{
			strName.Replace(strName.GetAt(i), '_');
		}
	}

	return strName;
}
