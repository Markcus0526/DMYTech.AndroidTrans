#include "StdAfx.h"
#include "Global.h"

DWORD CGlobal::g_nOtherAdbProcID = 0;
CString CGlobal::g_szOtherAdbProcPath = TEXT("");

CCriticalSection CGlobal::g_lockDevices;
CMap<CString, LPCTSTR, CDeviceTempl*, CDeviceTempl*> CGlobal::g_arrDevices;

BOOL CGlobal::g_bExit;
CCriticalSection CGlobal::g_lockExitFlag;

CDllsWrapper* CGlobal::g_pKDeviceDlls = NULL;

CMyBackupPackageManager* CGlobal::g_pMyBackupPackageManager = NULL;

CString CGlobal::g_szWorkingPath = TEXT("");

CString CGlobal::g_szCurBackupPackage = TEXT("");

CGlobal::CGlobal(void)
{
}


CGlobal::~CGlobal(void)
{
}

CString CGlobal::getWorkingPath()
{
	if ( g_szWorkingPath.IsEmpty() ) {
		// http://stackoverflow.com/questions/1010002/mfc-getcurrentdirectory-function
		TCHAR currentDir[MAX_PATH];
		GetCurrentDirectory( MAX_PATH, currentDir );

		g_szWorkingPath.Format(_T("%s\\"), currentDir);
	}

	return g_szWorkingPath;
}
