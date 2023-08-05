#pragma once

// CMiscUtils command target

class CMiscUtils
{
public:
	/* -------------- Process utilities -------------- */

	static CString getProcessNameFromID (DWORD i_nPid);
	static CString getProcessPathFromID (DWORD i_nPid);
	static void createProcess();
	static void killProcess(DWORD i_nPid);



	/* -------------- Command utilities -------------- */

	static bool runCmd ( CString &i_szCmd );
	static bool getCmdOutput ( CString &i_szCmd, CStringList &o_arrOutputLines );



	/* -------------- Network utilities -------------- */

	// get the id of the process which listening on a given port.
	// if there is no process listening 'i_nPort' port, return 0.
	static DWORD getPidFromTcpPort(int i_nPort);


	/* --------------- String utilities -------------- */

	// Get substring, chMagic is a character which 
	// makes chSep act as a normal character. 
	// Return TRUE on success. 
	static bool getSubString(CString& strSub, LPCTSTR lpszFullString, 
		int iFullStringLen, int iSubString, TCHAR chSep, TCHAR chMagic);

	static bool splitString(CString &i_szSrc, CString &i_szSep, CStringList &o_arrRes);

	static CStringA UTF16toUTF8(const CStringW& utf16);
	static CStringW UTF8toUTF16(const CStringA& utf8);

	static CStringW CMiscUtils::removeForbiddenChar(CStringW& strName);

	/* --------- Network byte order utilities --------- */

	// Java uses big-endian, while MFC uses little-endian.

	//! Byte swap unsigned short
	static USHORT swap_uint16( USHORT val );

	//! Byte swap short
	static SHORT swap_int16( SHORT val );

	//! Byte swap unsigned int
	static ULONG swap_uint32( ULONG val );

	//! Byte swap int
	static LONG swap_int32( LONG val );

	static ULONG64 swap_uint64( ULONG64 val );

	static LONG64 swap_int64( LONG64 val );
};


