// GetCountsInfoTask.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "GetCountsInfoTask.h"
#include "DeviceTempl.h"

#include "Global.h"

// CGetCountsInfoTask

IMPLEMENT_DYNCREATE(CGetCountsInfoTask, CWinThread)

CGetCountsInfoTask::CGetCountsInfoTask()
{
}

CGetCountsInfoTask::~CGetCountsInfoTask()
{
}

BOOL CGetCountsInfoTask::InitInstance()
{
	// TODO:  perform and per-thread initialization here
	m_pTargetDevice = NULL;

	return TRUE;
}

int CGetCountsInfoTask::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here
	m_pTargetDevice->m_pGetCountsInfoTask = NULL;

	//m_pTargetDevice->exitCurrentJob();

	return CWinThread::ExitInstance();
}


BEGIN_MESSAGE_MAP(CGetCountsInfoTask, CWinThread)
	ON_THREAD_MESSAGE(MSG_SET_TARGET_DEVICE, &CGetCountsInfoTask::onCmdSetTargetDevice)
	ON_THREAD_MESSAGE(MSG_GET_COUNTS_INFO, &CGetCountsInfoTask::onCmdGetCountsInfo)

	ON_THREAD_MESSAGE(MSG_CONTACT_COUNT_DEV, &CGetCountsInfoTask::onContactCountDev)
	ON_THREAD_MESSAGE(MSG_SMS_COUNT_DEV, &CGetCountsInfoTask::onSmsCountDev)
	ON_THREAD_MESSAGE(MSG_CALLLOG_COUNT_DEV, &CGetCountsInfoTask::onCallLogCountDev)
	ON_THREAD_MESSAGE(MSG_PHOTO_COUNT_DEV, &CGetCountsInfoTask::onPhotoCountDev)
	ON_THREAD_MESSAGE(MSG_MUSIC_COUNT_DEV, &CGetCountsInfoTask::onMusicCountDev)
	ON_THREAD_MESSAGE(MSG_VIDEO_COUNT_DEV, &CGetCountsInfoTask::onVideoCountDev)
	ON_THREAD_MESSAGE(MSG_APP_COUNT_DEV, &CGetCountsInfoTask::onAppCountDev)
END_MESSAGE_MAP()


// CGetCountsInfoTask message handlers

void CGetCountsInfoTask::onCmdSetTargetDevice(WPARAM i_wParam, LPARAM i_lParam)
{
	m_pTargetDevice = (CDeviceTempl*)i_wParam;
	m_pTargetDevice->m_pGetCountsInfoTask = this;
}

void CGetCountsInfoTask::onCmdGetCountsInfo(WPARAM i_wParam, LPARAM i_lParam)
{
	if ( m_pTargetDevice != NULL ) {
		if (m_pTargetDevice->getDeviceType()==DEVICE_IOS)
		{
			m_pTargetDevice->getSmsCountAsync();
		}
		else
		{
			m_pTargetDevice->getContactsCountAsync();
			m_pTargetDevice->getSmsCountAsync();
			m_pTargetDevice->getCallLogsCountAsync();
			m_pTargetDevice->getPhotosCountAsync();
			m_pTargetDevice->getMusicCountAsync();
			m_pTargetDevice->getVideosCountAsync();
			m_pTargetDevice->getAppsCountAsync();
		}
		
	}
}


// device event handlers
void CGetCountsInfoTask::onContactCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_CONTACT_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}

void CGetCountsInfoTask::onSmsCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_SMS_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}

void CGetCountsInfoTask::onCallLogCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_CALLLOG_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}

void CGetCountsInfoTask::onPhotoCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_PHOTO_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}

void CGetCountsInfoTask::onMusicCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_MUSIC_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}

void CGetCountsInfoTask::onVideoCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_VIDEO_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}

void CGetCountsInfoTask::onAppCountDev(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( nRetCode == 0 ) {
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			AfxGetApp()->m_pMainWnd->SendMessageW(MSG_APP_COUNT, (WPARAM)nRetCode, (LPARAM)nCount);
		}
	}
}
