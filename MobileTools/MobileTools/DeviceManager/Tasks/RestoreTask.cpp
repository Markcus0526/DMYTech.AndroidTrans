// BackupTask.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "RestoreTask.h"
#include "DeviceTempl.h"
#include "Global.h"

#include <math.h>

// CRestoreTask

IMPLEMENT_DYNCREATE(CRestoreTask, CWinThread)

CRestoreTask::CRestoreTask()
{
}

CRestoreTask::~CRestoreTask()
{
}

BOOL CRestoreTask::InitInstance()
{
	// TODO:  perform and per-thread initialization here
	m_pDestDevice = NULL;

	m_nCheckedStates = 0;
	m_nTotalPercent = 0;
	m_bIndividualCompleteness = FALSE;

	m_pBackupPackage = NULL;

	return TRUE;
}

int CRestoreTask::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here
	m_pDestDevice->m_pRestoreTask = NULL;
	
	//m_pDestDevice->exitCurrentJob();

	return CWinThread::ExitInstance();
}


BEGIN_MESSAGE_MAP(CRestoreTask, CWinThread)
	ON_THREAD_MESSAGE(MSG_RESTORE_SET_DEST_DEVICE, &CRestoreTask::onCmdSetDestDevice)
	ON_THREAD_MESSAGE(MSG_DO_RESTORE, &CRestoreTask::onCmdDoRestore)

	ON_THREAD_MESSAGE(MSG_RESTORE_CONTACTS_PROGRESS, &CRestoreTask::onRestoreContactsProgress)
	ON_THREAD_MESSAGE(MSG_RESTORE_SMS_PROGRESS, &CRestoreTask::onRestoreSmsProgress)
	ON_THREAD_MESSAGE(MSG_RESTORE_CALLLOGS_PROGRESS, &CRestoreTask::onRestoreCallLogsProgress)
	ON_THREAD_MESSAGE(MSG_RESTORE_PHOTOS_PROGRESS, &CRestoreTask::onRestorePhotosProgress)
	ON_THREAD_MESSAGE(MSG_RESTORE_MUSIC_PROGRESS, &CRestoreTask::onRestoreMusicProgress)
	ON_THREAD_MESSAGE(MSG_RESTORE_VIDEOS_PROGRESS, &CRestoreTask::onRestoreVideosProgress)
	ON_THREAD_MESSAGE(MSG_RESTORE_APPS_PROGRESS, &CRestoreTask::onRestoreAppsProgress)
END_MESSAGE_MAP()


// CRestoreTask message handlers

void CRestoreTask::onCmdSetDestDevice(WPARAM i_wParam, LPARAM i_lParam)
{
	m_pDestDevice = (CDeviceTempl*)i_wParam;

	m_pDestDevice->m_pRestoreTask = this;
}

void CRestoreTask::onCmdDoRestore(WPARAM i_wParam, LPARAM i_lParam)
{
	UINT nCheckedStates = (UINT) i_wParam;
	m_pBackupPackage = (CMyBackupPackage*) i_lParam;

	m_nCheckedStates = nCheckedStates;
	m_nTotalPercent = 0;
	m_bIndividualCompleteness = FALSE;

	if ( m_pDestDevice != NULL ) {
		if ( nCheckedStates & BACKUP_ITEM_CONTACTS ) {
			m_pDestDevice->restoreContactsAsync(m_pBackupPackage);
		}

		if ( nCheckedStates & BACKUP_ITEM_SMS ) {
			m_pDestDevice->restoreSmsAsync(m_pBackupPackage);
		}

		if ( nCheckedStates & BACKUP_ITEM_CALLLOGS ) {
			m_pDestDevice->restoreCallLogsAsync(m_pBackupPackage);
		}

		if ( nCheckedStates & BACKUP_ITEM_PHOTOS ) {
			m_pDestDevice->restorePhotosAsync(m_pBackupPackage);
		}

		if ( nCheckedStates & BACKUP_ITEM_MUSIC ) {
			m_pDestDevice->restoreMusicAsync(m_pBackupPackage);
		}

		if ( nCheckedStates & BACKUP_ITEM_VIDEOS ) {
			m_pDestDevice->restoreVideosAsync(m_pBackupPackage);
		}

		if ( nCheckedStates & BACKUP_ITEM_APPS ) {
			m_pDestDevice->restoreAppsAsync(m_pBackupPackage);
		}
	}
}

void CRestoreTask::onRestoreContactsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestoreContactsData *pData = (STRestoreContactsData*) i_wParam;

	double fIndividualPercent = ((double)100*pData->nCurPacketNo/pData->nTotalPacketCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_CONTACTS, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore Contacts %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}

void CRestoreTask::onRestoreSmsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestoreSmsData *pData = (STRestoreSmsData*) i_wParam;

	double fIndividualPercent = ((double)100*pData->nCurPacketNo/pData->nTotalPacketCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_SMS, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore Sms %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}

void CRestoreTask::onRestoreCallLogsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestoreCallLogsData *pData = (STRestoreCallLogsData*) i_wParam;

	double fIndividualPercent = ((double)100*pData->nCurPacketNo/pData->nTotalPacketCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_CALLLOGS, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore CallLogs %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}

void CRestoreTask::onRestorePhotosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestorePhotosData *pData = (STRestorePhotosData*) i_wParam;

	double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_PHOTOS, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore Photos %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}

void CRestoreTask::onRestoreMusicProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestoreMusicData *pData = (STRestoreMusicData*) i_wParam;

	double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_MUSIC, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore Music %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}

void CRestoreTask::onRestoreVideosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestoreVideosData *pData = (STRestoreVideosData*) i_wParam;

	double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_VIDEOS, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore Videos %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}

void CRestoreTask::onRestoreAppsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STRestoreAppsData *pData = (STRestoreAppsData*) i_wParam;

	double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
	int nTotalPercent = calcTotalPercent(BACKUP_ITEM_APPS, fIndividualPercent);
	BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

	if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
		AfxGetApp()->m_pMainWnd->SendMessageW(MSG_RESTORE_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
		TRACE("Restore Apps %.2f\n", fIndividualPercent);
	}
	m_nTotalPercent = nTotalPercent;
	m_bIndividualCompleteness = bCompleteness;
}


int CRestoreTask::calcTotalPercent (int i_nItem, double i_nIndividualPercent)
{
	/// Total: 100
	// Contacts: 3
	// SMS: 3
	// CallLogs: 3
	// Photos: 20
	// Music: 20
	// Videos: 20
	// Apps: 31
	int nTotalPercent;
	double nTotalSum=0.0, nIndividualSum=0.0;

	if ( m_nCheckedStates & BACKUP_ITEM_CONTACTS ) {
		nTotalSum += 3;

		if ( i_nItem == BACKUP_ITEM_CONTACTS ) {
			nIndividualSum += (3*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_CONTACTS ) {
			nIndividualSum += 3;
		}
	}

	if ( m_nCheckedStates & BACKUP_ITEM_SMS ) {
		nTotalSum += 3;

		if ( i_nItem == BACKUP_ITEM_SMS ) {
			nIndividualSum += (3*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_SMS ) {
			nIndividualSum += 3;
		}
	}

	if ( m_nCheckedStates & BACKUP_ITEM_CALLLOGS ) {
		nTotalSum += 3;

		if ( i_nItem == BACKUP_ITEM_CALLLOGS ) {
			nIndividualSum += (3*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_CALLLOGS ) {
			nIndividualSum += 3;
		}
	}

	if ( m_nCheckedStates & BACKUP_ITEM_PHOTOS ) {
		nTotalSum += 20;

		if ( i_nItem == BACKUP_ITEM_PHOTOS ) {
			nIndividualSum += (int)(20*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_PHOTOS ) {
			nIndividualSum += 20;
		}
	}

	if ( m_nCheckedStates & BACKUP_ITEM_MUSIC ) {
		nTotalSum += 20;

		if ( i_nItem == BACKUP_ITEM_MUSIC ) {
			nIndividualSum += (20*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_MUSIC ) {
			nIndividualSum += 20;
		}
	}

	if ( m_nCheckedStates & BACKUP_ITEM_VIDEOS ) {
		nTotalSum += 20;

		if ( i_nItem == BACKUP_ITEM_VIDEOS ) {
			nIndividualSum += (20*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_VIDEOS ) {
			nIndividualSum += 20;
		}
	}

	if ( m_nCheckedStates & BACKUP_ITEM_APPS ) {
		nTotalSum += 31;

		if ( i_nItem == BACKUP_ITEM_APPS ) {
			nIndividualSum += (31*i_nIndividualPercent/100);
		} else if ( i_nItem > BACKUP_ITEM_APPS ) {
			nIndividualSum += 31;
		}
	}


	if ( nTotalSum == 0 ) {
		return 0;
	}

	nTotalPercent = (int)ceil(100*nIndividualSum/nTotalSum);

	return nTotalPercent;
}
