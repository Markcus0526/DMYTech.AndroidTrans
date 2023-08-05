// BackupTask.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "BackupTask.h"
#include "DeviceTempl.h"
#include "MyBackupPackageBuilder.h"
#include "Global.h"

#include "MiscUtils.h"

// CBackupTask

IMPLEMENT_DYNCREATE(CBackupTask, CWinThread)

CBackupTask::CBackupTask()
{
}

CBackupTask::~CBackupTask()
{
}

BOOL CBackupTask::InitInstance()
{
	// TODO:  perform and per-thread initialization here
	m_pSourceDevice = NULL;

	m_nCheckedStates = 0;
	m_nTotalPercent = 0;
	m_bIndividualCompleteness = FALSE;

	m_pMyBackupPackageBuilder = new CMyBackupPackageBuilder;

	return TRUE;
}

int CBackupTask::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here
	delete m_pMyBackupPackageBuilder;

	m_pSourceDevice->m_pBackupTask = NULL;
	
	//m_pSourceDevice->exitCurrentJob();

	return CWinThread::ExitInstance();
}


BEGIN_MESSAGE_MAP(CBackupTask, CWinThread)
	ON_THREAD_MESSAGE(MSG_BACKUP_SET_SOURCE_DEVICE, &CBackupTask::onCmdSetSourceDevice)
	ON_THREAD_MESSAGE(MSG_DO_BACKUP, &CBackupTask::onCmdDoBackup)

	ON_THREAD_MESSAGE(MSG_BACKUP_CONTACTS_PROGRESS, &CBackupTask::onBackupContactsProgress)
	ON_THREAD_MESSAGE(MSG_BACKUP_SMS_PROGRESS, &CBackupTask::onBackupSmsProgress)
	ON_THREAD_MESSAGE(MSG_BACKUP_CALLLOGS_PROGRESS, &CBackupTask::onBackupCallLogsProgress)
	ON_THREAD_MESSAGE(MSG_BACKUP_PHOTOS_PROGRESS, &CBackupTask::onBackupPhotosProgress)
	ON_THREAD_MESSAGE(MSG_BACKUP_MUSIC_PROGRESS, &CBackupTask::onBackupMusicProgress)
	ON_THREAD_MESSAGE(MSG_BACKUP_VIDEOS_PROGRESS, &CBackupTask::onBackupVideosProgress)
	ON_THREAD_MESSAGE(MSG_BACKUP_APPS_PROGRESS, &CBackupTask::onBackupAppsProgress)
END_MESSAGE_MAP()


// CBackupTask message handlers

void CBackupTask::onCmdSetSourceDevice(WPARAM i_wParam, LPARAM i_lParam)
{
	m_pSourceDevice = (CDeviceTempl*)i_wParam;

	m_pSourceDevice->m_pBackupTask = this;

	CGlobal::g_szCurBackupPackage = m_pMyBackupPackageBuilder->beginPackage(m_pSourceDevice->getDeviceID(), 
		m_pSourceDevice->getVendor(), m_pSourceDevice->getDisplayName());
}

void CBackupTask::onCmdDoBackup(WPARAM i_wParam, LPARAM i_lParam)
{
	UINT nCheckedStates = (UINT)i_wParam;

	m_nCheckedStates = nCheckedStates;
	m_nTotalPercent = 0;
	m_bIndividualCompleteness = FALSE;

	if ( m_pSourceDevice != NULL ) {
		if ( nCheckedStates & BACKUP_ITEM_CONTACTS ) {
			m_pSourceDevice->backupContactsAsync();
		}

		if ( nCheckedStates & BACKUP_ITEM_SMS ) {
			m_pSourceDevice->backupSmsAsync();
		}

		if ( nCheckedStates & BACKUP_ITEM_CALLLOGS ) {
			m_pSourceDevice->backupCallLogsAsync();
		}

		if ( nCheckedStates & BACKUP_ITEM_PHOTOS ) {
			m_pSourceDevice->backupPhotosAsync();
		}

		if ( nCheckedStates & BACKUP_ITEM_MUSIC ) {
			m_pSourceDevice->backupMusicAsync();
		}

		if ( nCheckedStates & BACKUP_ITEM_VIDEOS ) {
			m_pSourceDevice->backupVideosAsync();
		}

		if ( nCheckedStates & BACKUP_ITEM_APPS ) {
			m_pSourceDevice->backupAppsAsync();
		}
	}
}

void CBackupTask::onBackupContactsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupContactsData *pData = (STBackupContactsData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100*pData->nCurPacketNo/pData->nTotalPacketCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_CONTACTS, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount);

			if ( pData->nCurPacketNo == 1 ) {
				CString szContactsFile = m_pMyBackupPackageBuilder->beginContacts(m_pSourceDevice->getOldContactsCount());
				m_fBackupContactsFile.Open(szContactsFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupContactsFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupContactsFile.Flush();
				m_fBackupContactsFile.Close();
				
				m_pMyBackupPackageBuilder->endContacts();
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup Contacts %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}
	
	free(pData->pData);
	delete pData;
}

void CBackupTask::onBackupSmsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupSmsData *pData = (STBackupSmsData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100*pData->nCurPacketNo/pData->nTotalPacketCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_SMS, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount);

			if ( pData->nCurPacketNo == 1 ) {
				CString szSmsFile = m_pMyBackupPackageBuilder->beginSms(m_pSourceDevice->getOldSmsCount());
				m_fBackupSmsFile.Open(szSmsFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupSmsFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupSmsFile.Flush();
				m_fBackupSmsFile.Close();

				m_pMyBackupPackageBuilder->endSms();
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup Sms %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}

	free(pData->pData);
	if (m_pSourceDevice->getDeviceType()!= DEVICE_IOS)
		delete pData;
	else
		pData->bBusy=false;
}

void CBackupTask::onBackupCallLogsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupCallLogsData *pData = (STBackupCallLogsData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100*pData->nCurPacketNo/pData->nTotalPacketCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_CALLLOGS, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount);

			if ( pData->nCurPacketNo == 1 ) {
				CString szCallLogsFile = m_pMyBackupPackageBuilder->beginCallLogs(m_pSourceDevice->getOldCallLogsCount());
				m_fBackupCallLogsFile.Open(szCallLogsFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupCallLogsFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupCallLogsFile.Flush();
				m_fBackupCallLogsFile.Close();

				m_pMyBackupPackageBuilder->endCallLogs();
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup CallLogs %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}

	free(pData->pData);
	delete pData;
}

void CBackupTask::onBackupPhotosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupPhotosData *pData = (STBackupPhotosData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_PHOTOS, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

			if ( pData->nCurFileNo==1 && pData->nCurPacketNo==1 ) {
				m_pMyBackupPackageBuilder->beginPhotos(m_pSourceDevice->getOldPhotosCount());
			}

			if ( pData->nCurPacketNo == 1 ) {
				CString szPhotoFile = m_pMyBackupPackageBuilder->beginPhotoFile(CMiscUtils::removeForbiddenChar(pData->szAlbum), CMiscUtils::removeForbiddenChar(pData->szFileName));

				m_fBackupPhotosFile.Open(szPhotoFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupPhotosFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupPhotosFile.Flush();
				m_fBackupPhotosFile.Close();

				m_pMyBackupPackageBuilder->endPhotoFile();
				if ( pData->nCurFileNo == pData->nTotalFileCount ) {
					m_pMyBackupPackageBuilder->endPhotos();
				}
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup Photos %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}
	if (m_pSourceDevice->getDeviceType()!=DEVICE_IOS)
	{
		free(pData->pData);
		delete pData;
	}
	else
		pData->bBusy=false;
	
}

void CBackupTask::onBackupMusicProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupMusicData *pData = (STBackupMusicData*) i_wParam;
	if ( pData == NULL ) {
		pData->bBusy=false;
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100.0*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100.0*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_MUSIC, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

			if ( pData->nCurFileNo==1 && pData->nCurPacketNo==1 ) {
				m_pMyBackupPackageBuilder->beginMusic(m_pSourceDevice->getOldMusicCount());
			}

			if ( pData->nCurPacketNo == 1 ) {
				CString szMusicFile = m_pMyBackupPackageBuilder->beginMusicFile(pData->nType, CMiscUtils::removeForbiddenChar(pData->szAlbum), CMiscUtils::removeForbiddenChar(pData->szFileName));

				m_fBackupMusicFile.Open(szMusicFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupMusicFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupMusicFile.Flush();
				m_fBackupMusicFile.Close();

				m_pMyBackupPackageBuilder->endMusicFile();
				if ( pData->nCurFileNo == pData->nTotalFileCount ) {
					m_pMyBackupPackageBuilder->endMusic();
				}
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup Music %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}
	if (m_pSourceDevice->getDeviceType()!=DEVICE_IOS)
	{
		free(pData->pData);
		delete pData;
	}
	else
		pData->bBusy=false;
}

void CBackupTask::onBackupVideosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupVideosData *pData = (STBackupVideosData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_VIDEOS, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

			if ( pData->nCurFileNo==1 && pData->nCurPacketNo==1 ) {
				m_pMyBackupPackageBuilder->beginVideos(m_pSourceDevice->getOldVideosCount());
			}

			if ( pData->nCurPacketNo == 1 ) {
				CString szVideoFile = m_pMyBackupPackageBuilder->beginVideoFile(CMiscUtils::removeForbiddenChar(pData->szAlbum), CMiscUtils::removeForbiddenChar(pData->szFileName));

				m_fBackupVideosFile.Open(szVideoFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupVideosFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupVideosFile.Flush();
				m_fBackupVideosFile.Close();

				m_pMyBackupPackageBuilder->endVideoFile();
				if ( pData->nCurFileNo == pData->nTotalFileCount ) {
					m_pMyBackupPackageBuilder->endVideos();
				}
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup Videos %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}
	if (m_pSourceDevice->getDeviceType()!=DEVICE_IOS)
	{
		free(pData->pData);
		delete pData;
	}
	else
		pData->bBusy=false;
}

void CBackupTask::onBackupAppsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	STBackupAppsData *pData = (STBackupAppsData*) i_wParam;
	if ( pData == NULL ) {
		return;
	}

	if ( pData->nRetCode == 0 ) {
		// notify to the UI
		if ( AfxGetApp()->m_pMainWnd != NULL ) {
			double fIndividualPercent = ((double)100*(pData->nCurFileNo-1)/pData->nTotalFileCount + (double)100*pData->nCurPacketNo/pData->nTotalPacketCount/pData->nTotalFileCount);
			int nTotalPercent = calcTotalPercent(BACKUP_ITEM_APPS, fIndividualPercent);
			BOOL bCompleteness = (pData->nCurPacketNo==pData->nTotalPacketCount && pData->nCurFileNo==pData->nTotalFileCount);

			if ( pData->nCurFileNo==1 && pData->nCurPacketNo==1 ) {
				m_pMyBackupPackageBuilder->beginApps(m_pSourceDevice->getOldAppsCount());
			}

			if ( pData->nCurPacketNo == 1 ) {
				CString szAppFile = m_pMyBackupPackageBuilder->beginAppFile(CMiscUtils::removeForbiddenChar(pData->szFileName));
				
				m_fBackupAppsFile.Open(szAppFile, CFile::modeCreate|CFile::modeWrite);
			}

			m_fBackupAppsFile.Write(pData->pData, pData->nDataLen);

			if ( pData->nCurPacketNo == pData->nTotalPacketCount ) {
				m_fBackupAppsFile.Flush();
				m_fBackupAppsFile.Close();

				m_pMyBackupPackageBuilder->endAppFile();
				if ( pData->nCurFileNo == pData->nTotalFileCount ) {
					m_pMyBackupPackageBuilder->endApps();
				}
			}

			if ( nTotalPercent==100 && bCompleteness==TRUE ) {
				m_pMyBackupPackageBuilder->endPackage();
			}

			if ( m_nTotalPercent!=nTotalPercent || m_bIndividualCompleteness!=bCompleteness ) {
				AfxGetApp()->m_pMainWnd->SendMessageW(MSG_BACKUP_PROGRESS, (WPARAM)bCompleteness, (LPARAM)nTotalPercent);
				TRACE("Backup Apps %.2f\n", fIndividualPercent);
			}
			m_nTotalPercent = nTotalPercent;
			m_bIndividualCompleteness = bCompleteness;
		}
	}

	//free(pData->pData);
	//delete pData;
	if (m_pSourceDevice->getDeviceType()!=DEVICE_IOS)
	{
		free(pData->pData);
		delete pData;
	}
	else
		pData->bBusy=false;
}


int CBackupTask::calcTotalPercent (int i_nItem, double i_nIndividualPercent)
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
