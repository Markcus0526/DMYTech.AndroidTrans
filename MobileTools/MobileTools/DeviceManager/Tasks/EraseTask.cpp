// EraseTask.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "EraseTask.h"
#include "DeviceTempl.h"
#include "Global.h"


// CEraseTask

IMPLEMENT_DYNCREATE(CEraseTask, CWinThread)

CEraseTask::CEraseTask()
{
}

CEraseTask::~CEraseTask()
{
}

BOOL CEraseTask::InitInstance()
{
	// TODO:  perform and per-thread initialization here
	m_pDestDevice = NULL;

	return TRUE;
}

int CEraseTask::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here

	m_pDestDevice->m_pEraseTask = NULL;
	
	//m_pDestDevice->exitCurrentJob();

	return CWinThread::ExitInstance();
}


BEGIN_MESSAGE_MAP(CEraseTask, CWinThread)
	ON_THREAD_MESSAGE(MSG_ERASE_SET_DEST_DEVICE, &CEraseTask::onCmdSetDestDevice)
	ON_THREAD_MESSAGE(MSG_DO_ERASE, &CEraseTask::onCmdDoErase)

	ON_THREAD_MESSAGE(MSG_ERASE_PHOTOS_PROGRESS_DEV, &CEraseTask::onErasePhotosProgress)
	ON_THREAD_MESSAGE(MSG_ERASE_MUSIC_VIDEOS_PROGRESS_DEV, &CEraseTask::onEraseMusicVideosProgress)
	ON_THREAD_MESSAGE(MSG_ERASE_APPS_PROGRESS_DEV, &CEraseTask::onEraseAppsProgress)
	ON_THREAD_MESSAGE(MSG_ERASE_SYSTEM_DATA_PROGRESS_DEV, &CEraseTask::onEraseSystemDataProgress)
	ON_THREAD_MESSAGE(MSG_ERASE_OTHERS_PROGRESS_DEV, &CEraseTask::onEraseOthersProgress)
END_MESSAGE_MAP()


// CEraseTask message handlers

void CEraseTask::onCmdSetDestDevice(WPARAM i_wParam, LPARAM i_lParam)
{
	m_pDestDevice = (CDeviceTempl*)i_wParam;

	m_pDestDevice->m_pEraseTask = this;
}

void CEraseTask::onCmdDoErase(WPARAM i_wParam, LPARAM i_lParam)
{
	if ( m_pDestDevice != NULL ) {
		for ( int i=0; i<UI_ERASE_ITEMS_COUNT; i++ ) {
			m_nTotalPercent[i] = 0;
		}

		m_pDestDevice->eraseDeviceAsync();
	}
}

void CEraseTask::onErasePhotosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STEraseProgressData *pData = (STEraseProgressData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			if ( m_nTotalPercent[UI_ERASE_ITEM_PHOTOS] != pData->nEraseProgress ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_ERASE_PHOTOS_PROGRESS, (WPARAM)pData->nRetCode, (LPARAM)pData->nEraseProgress);
				TRACE("Erase Photos Progress %d\n", pData->nEraseProgress);
			}
			m_nTotalPercent[UI_ERASE_ITEM_PHOTOS] = pData->nEraseProgress;
		}
	}
	
	delete pData;
}

void CEraseTask::onEraseMusicVideosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STEraseProgressData *pData = (STEraseProgressData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			if ( m_nTotalPercent[UI_ERASE_ITEM_MUSICVIDEOS] != pData->nEraseProgress ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_ERASE_MUSIC_VIDEOS_PROGRESS, (WPARAM)pData->nRetCode, (LPARAM)pData->nEraseProgress);
				TRACE("Erase MusicVideos Progress %d\n", pData->nEraseProgress);
			}
			m_nTotalPercent[UI_ERASE_ITEM_MUSICVIDEOS] = pData->nEraseProgress;
		}
	}

	delete pData;
}

void CEraseTask::onEraseAppsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STEraseProgressData *pData = (STEraseProgressData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			if ( m_nTotalPercent[UI_ERASE_ITEM_APPS] != pData->nEraseProgress ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_ERASE_APPS_PROGRESS, (WPARAM)pData->nRetCode, (LPARAM)pData->nEraseProgress);
				TRACE("Erase Apps Progress %d\n", pData->nEraseProgress);
			}
			m_nTotalPercent[UI_ERASE_ITEM_APPS] = pData->nEraseProgress;
		}
	}

	delete pData;
}

void CEraseTask::onEraseSystemDataProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STEraseProgressData *pData = (STEraseProgressData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			if ( m_nTotalPercent[UI_ERASE_ITEM_SYSTEM_DATA] != pData->nEraseProgress ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_ERASE_SYSTEM_DATA_PROGRESS, (WPARAM)pData->nRetCode, (LPARAM)pData->nEraseProgress);
				TRACE("Erase SystemData Progress %d\n", pData->nEraseProgress);
			}
			m_nTotalPercent[UI_ERASE_ITEM_SYSTEM_DATA] = pData->nEraseProgress;
		}
	}

	delete pData;
}

void CEraseTask::onEraseOthersProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STEraseProgressData *pData = (STEraseProgressData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			if ( m_nTotalPercent[UI_ERASE_ITEM_OTHERS] != pData->nEraseProgress ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_ERASE_OTHERS_PROGRESS, (WPARAM)pData->nRetCode, (LPARAM)pData->nEraseProgress);
				TRACE("Erase Others Progress %d\n", pData->nEraseProgress);
			}
			m_nTotalPercent[UI_ERASE_ITEM_OTHERS] = pData->nEraseProgress;
		}
	}

	delete pData;
}
