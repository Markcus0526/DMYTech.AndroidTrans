// AdbPollThread.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "AdbPollThread.h"

#include "Global.h"
#include "MiscUtils.h"
#include "ADBWrapper.h"
#include "AndroidDevice.h"

// CAdbPollThread

IMPLEMENT_DYNCREATE(CAdbPollThread, CWinThread)

CAdbPollThread::CAdbPollThread()
{
}

CAdbPollThread::~CAdbPollThread()
{
}

BOOL CAdbPollThread::InitInstance()
{
	// TODO:  perform and per-thread initialization here

	m_pUIThread = NULL;
	m_nDeviceCount = 0;

	return TRUE;
}

int CAdbPollThread::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here
	return CWinThread::ExitInstance();
}

//void CAdbPollThread::setUiThread( CWinThread *i_pUIThread )
//{
//	m_pUIThread = i_pUIThread;
//}

BEGIN_MESSAGE_MAP(CAdbPollThread, CWinThread)
END_MESSAGE_MAP()


// CAdbPollThread message handlers


int CAdbPollThread::Run()
{
	bool bRet = false;
	DWORD nPid = 0;
	CString szProcName;

	// check if adb port is in use
// 	nPid = CMiscUtils::getPidFromTcpPort(ADB_PORT);
// 	if ( nPid == 0 ) {
// 		return false;
// 	}
// 
// 	szProcName = CMiscUtils::getProcessNameFromID(nPid);
// 	if ( szProcName.CompareNoCase(OUR_ADB_PROCESS_NAME) == 0 ) {
// 		// if adb port is using by our process, kill that.
// 		CMiscUtils::killProcess(nPid);
// 	} else {
// 		// or is using by other process, save the id and the path of that process.
// 		CGlobal::g_nOtherAdbProcID = nPid;
// 		CGlobal::g_szOtherAdbProcPath = CMiscUtils::getProcessPathFromID(nPid);
// 	}

	CStringList arrDeviceList;
	int nDeviceCountNew;
	POSITION pos, pos2;
	POSITION posprev, posprev2;
	BOOL ok;
	
	// main loop
	while ( 1 ) {
		CGlobal::g_lockExitFlag.Lock();
		if ( CGlobal::g_bExit ) {
			CGlobal::g_lockExitFlag.Unlock();
			break;
		}
		CGlobal::g_lockExitFlag.Unlock();

		arrDeviceList.RemoveAll();
		bRet = CADBWrapper::getDeviceIDList(arrDeviceList);
		if ( bRet == false ) {
			Sleep(500); // milliseconds
			continue;
			// No devices detected.
		}

		nDeviceCountNew = arrDeviceList.GetCount();

		if ( m_nDeviceCount != nDeviceCountNew ) {
			// get the lock of devices list
			CGlobal::g_lockDevices.Lock();

			m_nDeviceCount = nDeviceCountNew;

			pos = CGlobal::g_arrDevices.GetStartPosition();
			while ( pos != NULL ) {
				posprev = pos;

				CDeviceTempl *orgDev = NULL;
				CString szDevID;

				CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, orgDev);
				if ( orgDev->getDeviceType() != DEVICE_ANDROID ) {
					continue;
				}

				ok = FALSE;
				pos2 = arrDeviceList.GetHeadPosition();
				while ( pos2 != NULL ) {
					posprev2 = pos2;
					CString szAdbIDNew = arrDeviceList.GetNext(pos2);

					if ( szDevID.Compare(szAdbIDNew) == 0 ) {
						ok = TRUE;
						break;
					}
				}

				if ( ok == TRUE ) {
					arrDeviceList.RemoveAt(posprev2);
				} else {
					if ( AfxGetApp()->m_pMainWnd != NULL ) {
						CString *pszDisplayName = new CString();
						*pszDisplayName = orgDev->getDisplayName();
						AfxGetApp()->m_pMainWnd->PostMessage(MSG_DEVICE_REMOVED, 
							(WPARAM)(LPCTSTR)*pszDisplayName, 0);
					}

					CGlobal::g_arrDevices.RemoveKey(szDevID);
				}
			}

			pos2 = arrDeviceList.GetHeadPosition();
			while ( pos2 != NULL ) {
				CString *pszNewAdbID = new CString();
				*pszNewAdbID = arrDeviceList.GetNext(pos2);
				CAndroidDevice *newAndroidDev = new CAndroidDevice(*pszNewAdbID);

				CGlobal::g_arrDevices[*pszNewAdbID] = newAndroidDev;

				if ( AfxGetApp()->m_pMainWnd != NULL ) {
					AfxGetApp()->m_pMainWnd->PostMessage(MSG_DEVICE_ADDED, (WPARAM)(LPCTSTR)*pszNewAdbID, 0);
				}
			}

			// release the lock of devices list
			CGlobal::g_lockDevices.Unlock();
		}

		Sleep(500); // milliseconds
	}

	//return CWinThread::Run();
	return ExitInstance();
}
