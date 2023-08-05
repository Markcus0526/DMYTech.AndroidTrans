// AdbPollThread.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "iTunesPollThread.h"

#include "Global.h"
#include "MiscUtils.h"
#include "iOSDevice.h"

// CiTunesPollThread

IMPLEMENT_DYNCREATE(CiTunesPollThread, CWinThread)

CiTunesPollThread::CiTunesPollThread()
{
}

CiTunesPollThread::~CiTunesPollThread()
{
}

BOOL CiTunesPollThread::InitInstance()
{
	// TODO:  perform and per-thread initialization here

	m_pUIThread = NULL;
	m_nDeviceCount = 0;

	return TRUE;
}

int CiTunesPollThread::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here
	return CWinThread::ExitInstance();
}

//void CiTunesPollThread::setUiThread( CWinThread *i_pUIThread )
//{
//	m_pUIThread = i_pUIThread;
//}

BEGIN_MESSAGE_MAP(CiTunesPollThread, CWinThread)
END_MESSAGE_MAP()


// CiTunesPollThread message handlers


int CiTunesPollThread::Run()
{
	/*
	//am_device_notification* device_notification = NULL;
	//if ((CGlobal::g_pKDeviceDlls->AMDeviceNotificationSubscribe) 
	//	(onDeviceChanged, 0, 0, 0, &device_notification) != 0) {
	//		return -1;
	//}

	// main loop
	while ( 1 ) {
		CGlobal::g_lockExitFlag.Lock();
		if ( CGlobal::g_bExit ) {
			//(CGlobal::g_pKDeviceDlls->AMDeviceDisconnect) (NULL);
			CGlobal::g_lockExitFlag.Unlock();
			//(CGlobal::g_pKDeviceDlls->AMDeviceNotificationSubscribe) (NULL, 0, 0, 0, NULL);
			break;
		}
		CGlobal::g_lockExitFlag.Unlock();

		Sleep(500); // milliseconds
	}

	ExitInstance();
	//return CWinThread::Run();

	return 0;
	*/
	am_device_notification* device_notification = NULL;
	if ((CGlobal::g_pKDeviceDlls->AMDeviceNotificationSubscribe) 
		(onDeviceChanged, 0, 0, 0, &device_notification) != 0) {
			return -1;
	}

	// main loop
	while ( 1 ) {
		Sleep(500); // milliseconds
	}
	return CWinThread::Run();
}


void CiTunesPollThread::onDeviceChanged(am_device_notification_callback_info* info, int code)
{
	if ( info == NULL ) {
		return;
	}

	CGlobal::g_lockExitFlag.Lock();
	if ( CGlobal::g_bExit ) {
		CGlobal::g_lockExitFlag.Unlock();
		return;
	}

	STAMDeviceNotificationSubscribeData* pAMDNSData = (STAMDeviceNotificationSubscribeData*) info;
	__CFString* pcfszDevID;
	char szDevID[256] = {0};

	//UINT64 size;
	//int inserted_flag;

	CGlobal::g_pKDeviceDlls->AMDeviceRetain(*(DWORD *)info);

	int nDevType = CGlobal::g_pKDeviceDlls->AMDeviceGetInterfaceType(pAMDNSData->pDev);

	switch ( nDevType ) {
	case AM_DEVICE_TYPE_IPHONE_IPAD:
		{
			CiOSDevice *piOSDev = NULL;

			pcfszDevID = CGlobal::g_pKDeviceDlls->AMDeviceCopyDeviceIdentifier(pAMDNSData->pDev);
			CGlobal::g_pKDeviceDlls->CFStringGetCString(pcfszDevID, szDevID, 100, 0x8000100);

			switch ( pAMDNSData->nNotificationCode ) {
			case AM_NOTIFICATION_DEVICE_ADDED:
				{
					piOSDev = new CiOSDevice(pAMDNSData->pDev);

					// Connected device;
					piOSDev->initIOSHelper();

					if ( piOSDev->connectToDevice(true) )
					{
						CString *psziOSDevID = new CString();
						*psziOSDevID = piOSDev->getDeviceID();

						// get the lock of devices list
						//piOSDev->backupDevice();
						CGlobal::g_lockDevices.Lock();

						if ( CGlobal::g_arrDevices[*psziOSDevID] == NULL ) {
							CGlobal::g_arrDevices[*psziOSDevID] = piOSDev;

							if ( AfxGetApp()->m_pMainWnd != NULL ) {
								AfxGetApp()->m_pMainWnd->PostMessageW(MSG_DEVICE_ADDED, (WPARAM)(LPCTSTR)*psziOSDevID, 0);
							}
						} else {
							SAFE_DELETE(piOSDev);
						}

						// release the lock of devices list
						CGlobal::g_lockDevices.Unlock();
					} else {
						SAFE_DELETE(piOSDev);
					}
				}
				break;

			case AM_NOTIFICATION_DEVICE_REMOVED:
				{
					// get the lock of devices list
					CGlobal::g_lockDevices.Lock();

					piOSDev = (CiOSDevice*)CGlobal::g_arrDevices[CString(szDevID)];
					if ( piOSDev != NULL ) {
						if ( AfxGetApp()->m_pMainWnd != NULL ) {
							CString *pszDisplayName = new CString();
							*pszDisplayName = piOSDev->getDisplayName();
							AfxGetApp()->m_pMainWnd->PostMessageW(MSG_DEVICE_REMOVED, 
								(WPARAM)(LPCTSTR)*pszDisplayName, 0);
						}

						CGlobal::g_arrDevices.RemoveKey(CString(szDevID));

						SAFE_DELETE(piOSDev);
					}

					// release the lock of devices list
					CGlobal::g_lockDevices.Unlock();
				}
				break;
			}
		}
		break;

	case AM_DEVICE_TYPE_IPOD:
	default:
		{
			// TODO
		}
		break;
	}

	CGlobal::g_lockExitFlag.Unlock();
}
