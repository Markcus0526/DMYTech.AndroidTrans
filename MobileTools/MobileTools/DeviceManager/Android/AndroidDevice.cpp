#include "StdAfx.h"
#include "AndroidDevice.h"
#include "ADBWrapper.h"

#include "GetCountsInfoTask.h"
#include "BackupTask.h"
#include "RestoreTask.h"
#include "EraseTask.h"

#include "Global.h"

#include "MiscUtils.h"

#include <math.h>

#include "./Contacts/CcntPacket.h"
#include "./Contacts/CgdtPacket.h"
#include "./Contacts/CpdtPacket.h"

#include "./SMS/ScntPacket.h"
#include "./SMS/SgdtPacket.h"
#include "./SMS/SpdtPacket.h"

#include "./CallLogs/LcntPacket.h"
#include "./CallLogs/LgdtPacket.h"
#include "./CallLogs/LpdtPacket.h"

#include "./Photos/PcntPacket.h"
#include "./Photos/PgdtPacket.h"
#include "./Photos/PpdtPacket.h"

#include "./Musics/McntPacket.h"
#include "./Musics/MgdtPacket.h"
#include "./Musics/MpdtPacket.h"

#include "./Videos/VcntPacket.h"
#include "./Videos/VgdtPacket.h"
#include "./Videos/VpdtPacket.h"

#include "./Apps/AcntPacket.h"
#include "./Apps/AgdtPacket.h"
#include "./Apps/ApdtPacket.h"

#include "./Preparation/ClrdPacket.h"


// NOTE: temporary use
#define SEND_DELAY_MS			3

UINT RestoreContactsThread(LPVOID lParam);
UINT RestoreSmsThread(LPVOID lParam);
UINT RestoreCallLogsThread(LPVOID lParam);
UINT RestorePhotosThread(LPVOID lParam);
UINT RestoreMusicThread(LPVOID lParam);
UINT RestoreVideosThread(LPVOID lParam);
UINT RestoreAppsThread(LPVOID lParam);

CAndroidDevice::CAndroidDevice(CString &i_szAdbID)
	: m_psockAgentSession(this)
{
	m_deviceType = DEVICE_ANDROID;

	m_szAdbID = i_szAdbID;
	if ( m_szAdbID.IsEmpty() == false ) {
		m_szVendor = CADBWrapper::getDeviceVendor(m_szAdbID);
		m_szModel = CADBWrapper::getDeviceModel(m_szAdbID);

		// temporary code
		// the code that removes the carriage return should be on ADBWrapper.dll
		m_szVendor.Remove('\r');
		m_szVendor.Remove('\n');

		m_szModel.Remove('\r');
		m_szModel.Remove('\n');
	}

	m_pRestoreContactsData = NULL;
	m_pRestoreSmsData = NULL;
	m_pRestoreCallLogsData = NULL;
	m_pRestorePhotosData = NULL;
	m_pRestoreMusicData = NULL;
	m_pRestoreVideosData = NULL;
	m_pRestoreAppsData = NULL;
}


CAndroidDevice::~CAndroidDevice(void)
{
	closeAgentSession();
}

CString CAndroidDevice::getDeviceID()
{
	return m_szAdbID;
}

CString CAndroidDevice::getVendor()
{
	return m_szVendor;
}

CString CAndroidDevice::getModel()
{
	return m_szModel;
}

CString CAndroidDevice::getDisplayName()
{
	return m_szVendor + _T(" ") + m_szModel;
}

BOOL CAndroidDevice::initAgentSession()
{
	BOOL bRet = FALSE;
	int nRet = 0;
	int nFreePort;

	// prepare buffer
	m_pRcvBuffer = new BYTE[RECV_BUFFER_SIZE];
	memset(m_pRcvBuffer, 0, RECV_BUFFER_SIZE);
	m_nRcvBufLen = 0;

	m_pSndBuffer = new BYTE[SEND_BUFFER_SIZE];
	memset(m_pSndBuffer, 0, SEND_BUFFER_SIZE);
	m_nSndBuflen = 0;

	nRet = CADBWrapper::startAgent(m_szAdbID, APKAGENT_FILEPATH, APKAGENT_VERSIONCODE, APKAGENT_PACKAGENAME, APKAGENT_LAUNCH_ACTIVITY);
	if ( nRet > 0 ) {
		// if install agent fails, just return.
		return FALSE;
	}
	
	// select a free port between 51200 - 52000
	nFreePort = getFreeLocalPort();
	if ( nFreePort < 0 ) {
		return FALSE;
	}

	nRet = CADBWrapper::forwardTcp(m_szAdbID, nFreePort);
	if ( nRet > 0 ) {
		// if 'adb forward' fails, return.
		return FALSE;
	}

	// create session
	bRet = m_psockAgentSession.Create();
	if ( bRet == FALSE ) {
		return FALSE;
	}

	// do blocked connect
	bRet = m_psockAgentSession.Connect(_T("127.0.0.1"), nFreePort);
	if ( bRet == FALSE ) {
		return FALSE;
	}

	return TRUE;
}

int CAndroidDevice::getFreeLocalPort()
{
	CAsyncSocket sockTest;
	BOOL bRet = FALSE;
	int nFreePort;

	for ( nFreePort=PCPORT_MIN; nFreePort<PCPORT_MAX; nFreePort++ ) {
		bRet = sockTest.Create(nFreePort, SOCK_STREAM, 0x003fL, _T("127.0.0.1"));

		if ( bRet == TRUE ) {
			sockTest.Close();
			break;
		} else {
			DWORD dwErrID = sockTest.GetLastError();
			LPTSTR msgbuf = nullptr;
			size_t size = FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				NULL, dwErrID, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&msgbuf, 0, NULL);
		}
	}
	
	if ( bRet == TRUE ) {
		return nFreePort;
	} else {
		return -1;
	}
}

void CAndroidDevice::closeAgentSession()
{
	if ( m_psockAgentSession.getStatus() != STATUS_DISCONNECTED ) {
		m_psockAgentSession.ShutDown(2);
		// ShutDown후 Close()를 직접 호출하면 오유가 발생한다.
		// 비동기소케트이므로 ShuwDown을 호출한 다음 OnClose callback을 통하여 Close()해야 한다.
		//m_psockAgentSession.Close();
		delete m_pRcvBuffer;
	}
}

void CAndroidDevice::getContactsCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CCcntPacket *pCcntPacket = new CCcntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pCcntPacket);

	delete pCcntPacket;

	// store pending status.
	// TODO: implement the pending process later
	//m_enCmdPending = CMD_CCNT;
	//m_pktPending = ccntPacket;
}

void CAndroidDevice::getSmsCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CScntPacket *pScntPacket = new CScntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pScntPacket);

	delete pScntPacket;
}

void CAndroidDevice::getCallLogsCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CLcntPacket *pLcntPacket = new CLcntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pLcntPacket);

	delete pLcntPacket;
}

void CAndroidDevice::getPhotosCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CPcntPacket *pPcntPacket = new CPcntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pPcntPacket);

	delete pPcntPacket;
}

void CAndroidDevice::getMusicCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CMcntPacket *pMcntPacket = new CMcntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pMcntPacket);

	delete pMcntPacket;
}

void CAndroidDevice::getVideosCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CVcntPacket *pVcntPacket = new CVcntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pVcntPacket);

	delete pVcntPacket;
}

void CAndroidDevice::getAppsCountAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CAcntPacket *pAcntPacket = new CAcntPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pAcntPacket);

	delete pAcntPacket;
}

void CAndroidDevice::backupContactsAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CCgdtPacket *pCgdtPacket = new CCgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pCgdtPacket);

	delete pCgdtPacket;
}

void CAndroidDevice::backupSmsAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CSgdtPacket *pSgdtPacket = new CSgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pSgdtPacket);

	delete pSgdtPacket;
}

void CAndroidDevice::backupCallLogsAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CLgdtPacket *pLgdtPacket = new CLgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pLgdtPacket);

	delete pLgdtPacket;
}

void CAndroidDevice::backupPhotosAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CPgdtPacket *pPgdtPacket = new CPgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pPgdtPacket);

	delete pPgdtPacket;
}

void CAndroidDevice::backupMusicAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CMgdtPacket *pMgdtPacket = new CMgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pMgdtPacket);

	delete pMgdtPacket;
}

void CAndroidDevice::backupVideosAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CVgdtPacket *pVgdtPacket = new CVgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pVgdtPacket);

	delete pVgdtPacket;
}

void CAndroidDevice::backupAppsAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CAgdtPacket *pAgdtPacket = new CAgdtPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pAgdtPacket);

	delete pAgdtPacket;
}

void CAndroidDevice::restoreContactsAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_szContactsPath = i_pPkg->getContactsPath();

	m_pRestoreContactsThread = AfxBeginThread(RestoreContactsThread, this); 
}

void CAndroidDevice::restoreSmsAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_szSmsPath = i_pPkg->getSmsPath();

	m_pRestoreSmsThread = AfxBeginThread(RestoreSmsThread, this); 
}

void CAndroidDevice::restoreCallLogsAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_szCallLogsPath = i_pPkg->getCallLogsPath();

	m_pRestoreCallLogsThread = AfxBeginThread(RestoreCallLogsThread, this); 
}

void CAndroidDevice::restorePhotosAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_nPhotosCount = i_pPkg->getPhotosCount();
	m_arrPhotoItems = new CArray<STPhotoItem>;
	m_arrPhotoItems->Append(i_pPkg->getPhotoItems());

	m_pRestorePhotosThread = AfxBeginThread(RestorePhotosThread, this); 
}

void CAndroidDevice::restoreMusicAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_nMusicsCount = i_pPkg->getMusicCount();
	m_arrMusicItems = new CArray<STMusicItem>;
	m_arrMusicItems->Append(i_pPkg->getMusicItems());

	m_pRestoreMusicThread = AfxBeginThread(RestoreMusicThread, this); 
}

void CAndroidDevice::restoreVideosAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_nVideosCount = i_pPkg->getVideosCount();
	m_arrVideoItems = new CArray<STVideoItem>;
	m_arrVideoItems->Append(i_pPkg->getVideoItems());

	m_pRestoreVideosThread = AfxBeginThread(RestoreVideosThread, this);
}

void CAndroidDevice::restoreAppsAsync(CMyBackupPackage *i_pPkg)
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	m_nAppsCount = i_pPkg->getAppsCount();
	m_arrAppItems = new CArray<STAppItem>;
	m_arrAppItems->Append(i_pPkg->getAppItems());

	m_pRestoreAppsThread = AfxBeginThread(RestoreAppsThread, this);
}

void CAndroidDevice::eraseDeviceAsync()
{
	BOOL bRet = TRUE;

	if ( m_psockAgentSession.getStatus() == STATUS_DISCONNECTED ) {
		bRet = initAgentSession();
	}

	if ( bRet == FALSE ) {
		return;
	}

	CClrdPacket *pClrdPacket = new CClrdPacket(PACKET_TYPE_REQ);
	int ret = sendPacket(pClrdPacket);

	delete pClrdPacket;
}

void CAndroidDevice::exitCurrentJob()
{
	closeAgentSession();
}

int CAndroidDevice::sendPacket(CPacketBase *i_pPkt)
{
	size_t nAvailableLen;
	void *pAvailableBuf;
	int nSent;

	pAvailableBuf = i_pPkt->getBuffer();
	nAvailableLen = sizeof(STPacketHeader) + CMiscUtils::swap_uint16(i_pPkt->getDataLen() & 0xffff);

	int nPos=0;
	int nLenToBeSent;
	int nError;
	while ( 1 ) {
		nLenToBeSent = nAvailableLen - nPos;
		if ( nLenToBeSent > 0 ) {
			nSent = m_psockAgentSession.Send((char*)pAvailableBuf+nPos, nLenToBeSent);
			if ( nSent > 0 ) {
				nPos += nSent;
			}

			if ( nSent < 0 ) {
				nError = m_psockAgentSession.GetLastError();
				if ( nError != WSAEWOULDBLOCK ) {
					break;
				}

				Sleep(10);
			}

			if ( nSent == 0 ) {
				nError = -1;
				break;
			}
		} else {
			nError = 0;
			break;
		}
	}

	return nError;
}

void CAndroidDevice::onSessionClose(int nErrorCode)
{

}

void CAndroidDevice::onSessionConnect(int nErrorCode)
{
	
}

void CAndroidDevice::onSessionOutOfBandData(int nErrorCode)
{

}

void CAndroidDevice::onSessionSend(int nErrorCode)
{

}

void CAndroidDevice::onSessionReceive(int nErrorCode)
{
	STPacketHeader *pPktHeader = NULL;

	// http://msdn.microsoft.com/en-us/library/wfttx1af.aspx

	int nRead;
	nRead = m_psockAgentSession.Receive(m_pRcvBuffer+m_nRcvBufLen, RECV_BUFFER_SIZE-m_nRcvBufLen);

	switch (nRead)
	{
	case 0:
		m_psockAgentSession.Close();
		break;

	case SOCKET_ERROR:
		if (GetLastError() != WSAEWOULDBLOCK) 
		{
			// AfxMessageBox (_T("Error occurred"));
			m_psockAgentSession.Close();
		}
		break;

	default:
		{
			TRACE("read\n");

			m_nRcvBufLen += nRead;

			CPacketBase *pPkt;

			// parse and process
			while ( 1 ) {
				pPkt = NULL;

				if ( m_nRcvBufLen >= sizeof(STPacketHeader) ) {
					pPkt = CPacketBase::parse(m_pRcvBuffer, m_nRcvBufLen);
				}

				// if parsing fails, return
				if ( pPkt == NULL ) {
					break;
				}

				//if (pPkt->getCommand() != CMD_PGDT ) {

				// increase the read position of the receive buffer.
				m_nRcvBufLen -= pPkt->getBufferLen();
				memmove(m_pRcvBuffer, m_pRcvBuffer+pPkt->getBufferLen(), m_nRcvBufLen);
				
				processReceivedPacket(pPkt);
				//}

				delete pPkt;
			}
			break;
		}
	}
}

void CAndroidDevice::processReceivedPacket(CPacketBase *i_pPkt)
{
	switch ( i_pPkt->getPacketType() ) {
	case PACKET_TYPE_REQ:
		requestHandler(i_pPkt);
		break;

	case PACKET_TYPE_RSP:
		responseHandler(i_pPkt);
		break;

	case PACKET_TYPE_NTF:
		notificationHandler(i_pPkt);
		break;
	}
}

void CAndroidDevice::requestHandler(CPacketBase *i_pPkt)
{
	
}

void CAndroidDevice::responseHandler(CPacketBase *i_pPkt)
{
	switch ( i_pPkt->getCommand() ) {
	case CMD_NONE:
		break;

	case CMD_INIT:
		break;

	case CMD_CCNT:
		{
			CCcntPacket *pCcntPacket = (CCcntPacket*)i_pPkt;

			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pCcntPacket->getRspRetCode();
				m_nContactsCount = (nRetCode==0) ? pCcntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_CONTACT_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nContactsCount);
			}
		}
		break;

	case CMD_CGDT:
		{
			CCgdtPacket *pCgdtPacket = (CCgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupContactsData *pData = new STBackupContactsData;

				pData->nRetCode = pCgdtPacket->getRspRetCode();
				pData->nDataType = pCgdtPacket->getRspDataType();
				pData->nCurPacketNo = pCgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pCgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pCgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pCgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_CONTACTS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_CPDT:
		{
			CCpdtPacket *pCpdtPacket = (CCpdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestoreContactsData = new STRestoreContactsData;

				m_pRestoreContactsData->nCurPacketNo = pCpdtPacket->getRspCurPacketNo();
				m_pRestoreContactsData->nTotalPacketCount = pCpdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_SCNT:
		{
			CScntPacket *pScntPacket = (CScntPacket*)i_pPkt;
			
			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pScntPacket->getRspRetCode();
				m_nSmsCount = (nRetCode==0) ? pScntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_SMS_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nSmsCount);
			}
		}
		break;

	case CMD_SGDT:
		{
			CSgdtPacket *pSgdtPacket = (CSgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupSmsData *pData = new STBackupSmsData;

				pData->nRetCode = pSgdtPacket->getRspRetCode();
				pData->nDataType = pSgdtPacket->getRspDataType();
				pData->nCurPacketNo = pSgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pSgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pSgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pSgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_SMS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_SPDT:
		{
			CSpdtPacket *pSpdtPacket = (CSpdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestoreSmsData = new STRestoreSmsData;

				m_pRestoreSmsData->nCurPacketNo = pSpdtPacket->getRspCurPacketNo();
				m_pRestoreSmsData->nTotalPacketCount = pSpdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_LCNT:
		{
			CLcntPacket *pLcntPacket = (CLcntPacket*)i_pPkt;
			
			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pLcntPacket->getRspRetCode();
				m_nCallLogsCount = (nRetCode==0) ? pLcntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_CALLLOG_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nCallLogsCount);
			}
		}
		break;

	case CMD_LGDT:
		{
			CLgdtPacket *pLgdtPacket = (CLgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupCallLogsData *pData = new STBackupCallLogsData;

				pData->nRetCode = pLgdtPacket->getRspRetCode();
				pData->nDataType = pLgdtPacket->getRspDataType();
				pData->nCurPacketNo = pLgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pLgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pLgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pLgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_CALLLOGS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_LPDT:
		{
			CLpdtPacket *pLpdtPacket = (CLpdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestoreCallLogsData = new STRestoreCallLogsData;

				m_pRestoreCallLogsData->nCurPacketNo = pLpdtPacket->getRspCurPacketNo();
				m_pRestoreCallLogsData->nTotalPacketCount = pLpdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_PCNT:
		{
			CPcntPacket *pPcntPacket = (CPcntPacket*)i_pPkt;

			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pPcntPacket->getRspRetCode();
				m_nPhotosCount = (nRetCode==0) ? pPcntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_PHOTO_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nPhotosCount);
			}
		}
		break;

	case CMD_PGDT:
		{
			CPgdtPacket *pPgdtPacket = (CPgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupPhotosData *pData = new STBackupPhotosData;

				pData->nRetCode = pPgdtPacket->getRspRetCode();
				pData->nCurFileNo = pPgdtPacket->getRspCurFileNo();
				pData->nTotalFileCount = pPgdtPacket->getRspTotalFileCount();
				pData->szAlbum = pPgdtPacket->getRspCategory();
				pData->szFileName = pPgdtPacket->getRspFileName();
				pData->nCurPacketNo = pPgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pPgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pPgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pPgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_PHOTOS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_PPDT:
		{
			CPpdtPacket *pPpdtPacket = (CPpdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestorePhotosData = new STRestorePhotosData;

				m_pRestorePhotosData->nCurFileNo = pPpdtPacket->getRspCurFileNo();
				m_pRestorePhotosData->nTotalFileCount = pPpdtPacket->getRspTotalFileCount();
				m_pRestorePhotosData->nCurPacketNo = pPpdtPacket->getRspCurPacketNo();
				m_pRestorePhotosData->nTotalPacketCount = pPpdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_MCNT:
		{
			CMcntPacket *pMcntPacket = (CMcntPacket*)i_pPkt;
			
			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pMcntPacket->getRspRetCode();
				m_nMusicsCount = (nRetCode==0) ? pMcntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_MUSIC_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nMusicsCount);
			}
		}
		break;

	case CMD_MGDT:
		{
			CMgdtPacket *pMgdtPacket = (CMgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupMusicData *pData = new STBackupMusicData;

				pData->nRetCode = pMgdtPacket->getRspRetCode();
				pData->nType = pMgdtPacket->getRspType();
				pData->nCurFileNo = pMgdtPacket->getRspCurFileNo();
				pData->nTotalFileCount = pMgdtPacket->getRspTotalFileCount();
				pData->szAlbum = pMgdtPacket->getRspAlbum();
				pData->szFileName = pMgdtPacket->getRspFileName();
				pData->nCurPacketNo = pMgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pMgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pMgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pMgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_MUSIC_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_MPDT:
		{
			CMpdtPacket *pMpdtPacket = (CMpdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestoreMusicData = new STRestoreMusicData;

				m_pRestoreMusicData->nCurFileNo = pMpdtPacket->getRspCurFileNo();
				m_pRestoreMusicData->nTotalFileCount = pMpdtPacket->getRspTotalFileCount();
				m_pRestoreMusicData->nCurPacketNo = pMpdtPacket->getRspCurPacketNo();
				m_pRestoreMusicData->nTotalPacketCount = pMpdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_VCNT:
		{
			CVcntPacket *pVcntPacket = (CVcntPacket*)i_pPkt;
			
			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pVcntPacket->getRspRetCode();
				m_nVideosCount = (nRetCode==0) ? pVcntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_VIDEO_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nVideosCount);
			}
		}
		break;

	case CMD_VGDT:
		{
			CVgdtPacket *pVgdtPacket = (CVgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupVideosData *pData = new STBackupVideosData;

				pData->nRetCode = pVgdtPacket->getRspRetCode();
				pData->nCurFileNo = pVgdtPacket->getRspCurFileNo();
				pData->nTotalFileCount = pVgdtPacket->getRspTotalFileCount();
				pData->szAlbum = pVgdtPacket->getRspAlbum();
				pData->szFileName = pVgdtPacket->getRspFileName();
				pData->nCurPacketNo = pVgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pVgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pVgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pVgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_VIDEOS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_VPDT:
		{
			CVpdtPacket *pVpdtPacket = (CVpdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestoreVideosData = new STRestoreVideosData;

				m_pRestoreVideosData->nCurFileNo = pVpdtPacket->getRspCurFileNo();
				m_pRestoreVideosData->nTotalFileCount = pVpdtPacket->getRspTotalFileCount();
				m_pRestoreVideosData->nCurPacketNo = pVpdtPacket->getRspCurPacketNo();
				m_pRestoreVideosData->nTotalPacketCount = pVpdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_ACNT:
		{
			CAcntPacket *pAcntPacket = (CAcntPacket*)i_pPkt;

			if ( m_pGetCountsInfoTask != NULL ) {
				int nRetCode = pAcntPacket->getRspRetCode();
				m_nAppsCount = (nRetCode==0) ? pAcntPacket->getRspCount() : -1;

				m_pGetCountsInfoTask->PostThreadMessage(MSG_APP_COUNT_DEV, (WPARAM)nRetCode, (LPARAM)m_nAppsCount);
			}
		}
		break;

	case CMD_AGDT:
		{
			CAgdtPacket *pAgdtPacket = (CAgdtPacket*)i_pPkt;

			if ( m_pBackupTask != NULL ) {
				// notify to the task
				STBackupAppsData *pData = new STBackupAppsData;

				pData->nRetCode = pAgdtPacket->getRspRetCode();
				pData->nCurFileNo = pAgdtPacket->getRspCurFileNo();
				pData->nTotalFileCount = pAgdtPacket->getRspTotalFileCount();
				pData->szFileName = pAgdtPacket->getRspFileName();
				pData->nCurPacketNo = pAgdtPacket->getRspCurPacketNo();
				pData->nTotalPacketCount = pAgdtPacket->getRspTotalPacketCount();
				pData->nDataLen = pAgdtPacket->getRspDataLen();
				pData->pData = (UCHAR*)malloc(pData->nDataLen);
				memcpy ( pData->pData, pAgdtPacket->getRspDataBuf(), pData->nDataLen);

				m_pBackupTask->PostThreadMessage(MSG_BACKUP_APPS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			}
		}
		break;

	case CMD_APDT:
		{
			CApdtPacket *pApdtPacket = (CApdtPacket*)i_pPkt;

			if ( m_pRestoreTask != NULL ) {
				// notify to the task
				m_pRestoreAppsData = new STRestoreAppsData;

				m_pRestoreAppsData->nCurFileNo = pApdtPacket->getRspCurFileNo();
				m_pRestoreAppsData->nTotalFileCount = pApdtPacket->getRspTotalFileCount();
				m_pRestoreAppsData->nCurPacketNo = pApdtPacket->getRspCurPacketNo();
				m_pRestoreAppsData->nTotalPacketCount = pApdtPacket->getRspTotalPacketCount();
			}
		}
		break;

	case CMD_CLRD:
		{
			CClrdPacket *pClrdPacket = (CClrdPacket*)i_pPkt;

			if ( m_pEraseTask != NULL ) {
				// notify to the task
				STEraseProgressData *pData = new STEraseProgressData;

				pData->nRetCode = pClrdPacket->getRspRetCode();
				pData->nEraseProgress = pClrdPacket->getRspProgress();

				ENEraseItem enEraseItem = pClrdPacket->getRspItem();
				switch ( enEraseItem ) {
				case ERASE_ITEM_APPS:
					m_pEraseTask->PostThreadMessage(MSG_ERASE_APPS_PROGRESS_DEV, (WPARAM)pData, (LPARAM)0);
					break;

				case ERASE_ITEM_MUSIC_VIDEOS:
					m_pEraseTask->PostThreadMessage(MSG_ERASE_MUSIC_VIDEOS_PROGRESS_DEV, (WPARAM)pData, (LPARAM)0);
					break;

				case ERASE_ITEM_PHOTOS:
					m_pEraseTask->PostThreadMessage(MSG_ERASE_PHOTOS_PROGRESS_DEV, (WPARAM)pData, (LPARAM)0);
					break;
				
				case ERASE_ITEM_SYSTEM_DATA:
					m_pEraseTask->PostThreadMessage(MSG_ERASE_SYSTEM_DATA_PROGRESS_DEV, (WPARAM)pData, (LPARAM)0);
					break;

				case ERASE_ITEM_OTHERS:
					m_pEraseTask->PostThreadMessage(MSG_ERASE_OTHERS_PROGRESS_DEV, (WPARAM)pData, (LPARAM)0);
					break;
				}
			}
		}
		break;

	default:
		break;
	}
}

void CAndroidDevice::notificationHandler(CPacketBase *i_pPkt)
{
	
}

UINT RestoreContactsThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	CString szContactsPath = pAndroidDevice->m_szContactsPath;

	// check if the file exists
	CFile fileContact;

	BOOL bRet = fileContact.Open(szContactsPath, CFile::modeRead|CFile::typeBinary);
	if ( bRet == FALSE ) {
		return 0;
	}

	int nDataSegSize = CCpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
	int nCurPacketNo = 1;
	UINT64 llLeftLen = fileContact.GetLength();
	int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
	UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

	while ( nCurPacketNo <= nTotalPacketCount ) {
		// calculate the data size to be sent
		int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

		// read data
		fileContact.Read(bufRead, nToBeSent);

		// build a new packet
		CCpdtPacket *pCpdtPacket = new CCpdtPacket(PACKET_TYPE_REQ, nToBeSent);

		pCpdtPacket->setReqDataType(LPDT_DATA_TYPE_XML);
		pCpdtPacket->setReqCurPacketNo(nCurPacketNo);
		pCpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
		pCpdtPacket->setReqDataBuf(bufRead, nToBeSent);

		pAndroidDevice->sendPacket(pCpdtPacket);

		while (TRUE)
		{
			if (pAndroidDevice->m_pRestoreContactsData != NULL && 
				pAndroidDevice->m_pRestoreContactsData->nCurPacketNo == nCurPacketNo &&
				pAndroidDevice->m_pRestoreContactsData->nTotalPacketCount == nTotalPacketCount)
			{			
				pAndroidDevice->m_pRestoreTask->onRestoreContactsProgress((WPARAM)pAndroidDevice->m_pRestoreContactsData, (LPARAM)0);
				break;
			}
			Sleep(SEND_DELAY_MS);
		}

		delete pCpdtPacket;

		// next turn
		nCurPacketNo ++;
		llLeftLen -= nToBeSent;
	}

	free(bufRead);

	fileContact.Close();
	return 1;
}

UINT RestoreSmsThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	CString szSmsPath = pAndroidDevice->m_szSmsPath;

	// check if the file exists
	CFile fileSms;

	BOOL bRet = fileSms.Open(szSmsPath, CFile::modeRead|CFile::typeBinary);
	if ( bRet == FALSE ) {
		return 0;
	}

	int nDataSegSize = CSpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
	int nCurPacketNo = 1;
	UINT64 llLeftLen = fileSms.GetLength();
	int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
	UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

	while ( nCurPacketNo <= nTotalPacketCount ) {
		// calculate the data size to be sent
		int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

		// read data
		fileSms.Read(bufRead, nToBeSent);

		// build a new packet
		CSpdtPacket *pSpdtPacket = new CSpdtPacket(PACKET_TYPE_REQ, nToBeSent);

		pSpdtPacket->setReqDataType(LPDT_DATA_TYPE_XML);
		pSpdtPacket->setReqCurPacketNo(nCurPacketNo);
		pSpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
		pSpdtPacket->setReqDataBuf(bufRead, nToBeSent);

		pAndroidDevice->sendPacket(pSpdtPacket);

		while (TRUE)
		{
			if (pAndroidDevice->m_pRestoreSmsData != NULL && 
				pAndroidDevice->m_pRestoreSmsData->nCurPacketNo == nCurPacketNo &&
				pAndroidDevice->m_pRestoreSmsData->nTotalPacketCount == nTotalPacketCount)
			{			
				pAndroidDevice->m_pRestoreTask->onRestoreSmsProgress((WPARAM)pAndroidDevice->m_pRestoreSmsData, (LPARAM)0);
				break;
			}
			Sleep(SEND_DELAY_MS);
		}

		delete pSpdtPacket;

		// next turn
		nCurPacketNo ++;
		llLeftLen -= nToBeSent;
	}

	free(bufRead);

	fileSms.Close();
	return 1;
}

UINT RestoreCallLogsThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	CString szCallLogsPath = pAndroidDevice->m_szCallLogsPath;

	// check if the file exists
	CFile fileCallLogs;

	BOOL bRet = fileCallLogs.Open(szCallLogsPath, CFile::modeRead|CFile::typeBinary);
	if ( bRet == FALSE ) {
		return 0;
	}

	int nDataSegSize = CLpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
	int nCurPacketNo = 1;
	UINT64 llLeftLen = fileCallLogs.GetLength();
	int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
	UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

	while ( nCurPacketNo <= nTotalPacketCount ) {
		// calculate the data size to be sent
		int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

		// read data
		fileCallLogs.Read(bufRead, nToBeSent);

		// build a new packet
		CLpdtPacket *pLpdtPacket = new CLpdtPacket(PACKET_TYPE_REQ, nToBeSent);

		pLpdtPacket->setReqDataType(LPDT_DATA_TYPE_XML);
		pLpdtPacket->setReqCurPacketNo(nCurPacketNo);
		pLpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
		pLpdtPacket->setReqDataBuf(bufRead, nToBeSent);

		pAndroidDevice->sendPacket(pLpdtPacket);

		while (TRUE)
		{
			if (pAndroidDevice->m_pRestoreCallLogsData != NULL && 
				pAndroidDevice->m_pRestoreCallLogsData->nCurPacketNo == nCurPacketNo &&
				pAndroidDevice->m_pRestoreCallLogsData->nTotalPacketCount == nTotalPacketCount)
			{			
				pAndroidDevice->m_pRestoreTask->onRestoreCallLogsProgress((WPARAM)pAndroidDevice->m_pRestoreCallLogsData, (LPARAM)0);
				break;
			}
			Sleep(SEND_DELAY_MS);
		}

		delete pLpdtPacket;

		// next turn
		nCurPacketNo ++;
		llLeftLen -= nToBeSent;
	}

	free(bufRead);

	fileCallLogs.Close();
	return 1;
}

UINT RestorePhotosThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	int nPhotosCount = pAndroidDevice->m_nPhotosCount;
	CArray<STPhotoItem> *arrPhotoItems = pAndroidDevice->m_arrPhotoItems;

	for ( int i=0; i<nPhotosCount; i++ ) {
		STPhotoItem photoItem = arrPhotoItems->GetAt(i);

		CFile filePhoto;

		BOOL bRet = filePhoto.Open(photoItem.szPath, CFile::modeRead|CFile::typeBinary);
		if ( bRet == FALSE ) {
			return 0;
		}

		int nDataSegSize = CPpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
		int nCurPacketNo = 1;
		UINT64 llLeftLen = filePhoto.GetLength();
		int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
		UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

		while ( nCurPacketNo <= nTotalPacketCount ) {
			// calculate the data size to be sent
			int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

			// read data
			filePhoto.Read(bufRead, nToBeSent);

			// build a new packet
			CPpdtPacket *pPpdtPacket = new CPpdtPacket(PACKET_TYPE_REQ, nToBeSent);

			pPpdtPacket->setReqCurFileNo(i+1);
			pPpdtPacket->setReqTotalFileCount(nPhotosCount);
			pPpdtPacket->setReqAlbum(photoItem.szAlbum);
			pPpdtPacket->setReqFileName(filePhoto.GetFileName());
			pPpdtPacket->setReqCurPacketNo(nCurPacketNo);
			pPpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
			pPpdtPacket->setReqDataBuf(bufRead, nToBeSent);

			pAndroidDevice->sendPacket(pPpdtPacket);

			STRestorePhotosData *pRestorePhotosData = pAndroidDevice->m_pRestorePhotosData;
			while (TRUE)
			{
				if (pAndroidDevice->m_pRestorePhotosData != NULL && 
					pAndroidDevice->m_pRestorePhotosData->nCurFileNo == i+1 &&
					pAndroidDevice->m_pRestorePhotosData->nTotalFileCount == nPhotosCount &&
					pAndroidDevice->m_pRestorePhotosData->nCurPacketNo == nCurPacketNo &&
					pAndroidDevice->m_pRestorePhotosData->nTotalPacketCount == nTotalPacketCount)
				{			
					pAndroidDevice->m_pRestoreTask->onRestorePhotosProgress((WPARAM)pAndroidDevice->m_pRestorePhotosData, (LPARAM)0);
					delete pRestorePhotosData;
					break;
				}
				Sleep(SEND_DELAY_MS);
			}

			delete pPpdtPacket;

			// next turn
			nCurPacketNo ++;
			llLeftLen -= nToBeSent;
		}

		free(bufRead);

		filePhoto.Close();
	}

	return 1;
}

UINT RestoreMusicThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	int nMusicsCount = pAndroidDevice->m_nMusicsCount;
	CArray<STMusicItem> *arrMusicItems = pAndroidDevice->m_arrMusicItems;

	for ( int i=0; i<nMusicsCount; i++ ) {
		STMusicItem musicItem = arrMusicItems->GetAt(i);

		CFile fileMusic;

		BOOL bRet = fileMusic.Open(musicItem.szPath, CFile::modeRead|CFile::typeBinary);
		if ( bRet == FALSE ) {
			return 0;
		}

		int nDataSegSize = CMpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
		int nCurPacketNo = 1;
		UINT64 llLeftLen = fileMusic.GetLength();
		int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
		UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

		while ( nCurPacketNo <= nTotalPacketCount ) {
			// calculate the data size to be sent
			int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

			// read data
			fileMusic.Read(bufRead, nToBeSent);

			// build a new packet
			CMpdtPacket *pMpdtPacket = new CMpdtPacket(PACKET_TYPE_REQ, nToBeSent);

			pMpdtPacket->setReqCurFileNo(i+1);
			pMpdtPacket->setReqTotalFileCount(nMusicsCount);
			pMpdtPacket->setReqAlbum(musicItem.szAlbum);
			pMpdtPacket->setReqFileName(fileMusic.GetFileName());
			pMpdtPacket->setReqCurPacketNo(nCurPacketNo);
			pMpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
			pMpdtPacket->setReqDataBuf(bufRead, nToBeSent);

			pAndroidDevice->sendPacket(pMpdtPacket);

			STRestoreMusicData *pRestoreMusicsData = pAndroidDevice->m_pRestoreMusicData;
			while (TRUE)
			{
				if (pAndroidDevice->m_pRestoreMusicData != NULL && 
					pAndroidDevice->m_pRestoreMusicData->nCurFileNo == i+1 &&
					pAndroidDevice->m_pRestoreMusicData->nTotalFileCount == nMusicsCount &&
					pAndroidDevice->m_pRestoreMusicData->nCurPacketNo == nCurPacketNo &&
					pAndroidDevice->m_pRestoreMusicData->nTotalPacketCount == nTotalPacketCount)
				{			
					pAndroidDevice->m_pRestoreTask->onRestoreMusicProgress((WPARAM)pAndroidDevice->m_pRestoreMusicData, (LPARAM)0);
					delete pRestoreMusicsData;
					break;
				}
				Sleep(SEND_DELAY_MS);
			}

			delete pMpdtPacket;

			// next turn
			nCurPacketNo ++;
			llLeftLen -= nToBeSent;
		}

		free(bufRead);

		fileMusic.Close();
	}

	return 1;
}

UINT RestoreVideosThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	int nVideosCount = pAndroidDevice->m_nVideosCount;
	CArray<STVideoItem> *arrVideoItems = pAndroidDevice->m_arrVideoItems;

	for ( int i=0; i<nVideosCount; i++ ) {
		STVideoItem videoItem = arrVideoItems->GetAt(i);

		CFile fileVideo;

		BOOL bRet = fileVideo.Open(videoItem.szPath, CFile::modeRead|CFile::typeBinary);
		if ( bRet == FALSE ) {
			return 0;
		}

		int nDataSegSize = CVpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
		int nCurPacketNo = 1;
		UINT64 llLeftLen = fileVideo.GetLength();
		int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
		UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

		while ( nCurPacketNo <= nTotalPacketCount ) {
			// calculate the data size to be sent
			int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

			// read data
			fileVideo.Read(bufRead, nToBeSent);

			// build a new packet
			CVpdtPacket *pVpdtPacket = new CVpdtPacket(PACKET_TYPE_REQ, nToBeSent);

			pVpdtPacket->setReqCurFileNo(i+1);
			pVpdtPacket->setReqTotalFileCount(nVideosCount);
			pVpdtPacket->setReqAlbum(videoItem.szAlbum);
			pVpdtPacket->setReqFileName(fileVideo.GetFileName());
			pVpdtPacket->setReqCurPacketNo(nCurPacketNo);
			pVpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
			pVpdtPacket->setReqDataBuf(bufRead, nToBeSent);

			pAndroidDevice->sendPacket(pVpdtPacket);

			STRestoreVideosData *pRestoreVideosData = pAndroidDevice->m_pRestoreVideosData;
			while (TRUE)
			{
				if (pAndroidDevice->m_pRestoreVideosData != NULL && 
					pAndroidDevice->m_pRestoreVideosData->nCurFileNo == i+1 &&
					pAndroidDevice->m_pRestoreVideosData->nTotalFileCount == nVideosCount &&
					pAndroidDevice->m_pRestoreVideosData->nCurPacketNo == nCurPacketNo &&
					pAndroidDevice->m_pRestoreVideosData->nTotalPacketCount == nTotalPacketCount)
				{			
					pAndroidDevice->m_pRestoreTask->onRestoreVideosProgress((WPARAM)pAndroidDevice->m_pRestoreVideosData, (LPARAM)0);
					delete pRestoreVideosData;
					break;
				}
				Sleep(SEND_DELAY_MS);
			}

			delete pVpdtPacket;

			// next turn
			nCurPacketNo ++;
			llLeftLen -= nToBeSent;
		}

		free(bufRead);

		fileVideo.Close();
	}

	return 1;
}

UINT RestoreAppsThread(LPVOID lParam)
{
	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	int nPhotosCount = pAndroidDevice->m_nAppsCount;
	CArray<STAppItem> *arrAppsItems = pAndroidDevice->m_arrAppItems;

	for ( int i=0; i<nPhotosCount; i++ ) {
		STAppItem appItem = arrAppsItems->GetAt(i);

		CFile filePhoto;

		BOOL bRet = filePhoto.Open(appItem.szPath, CFile::modeRead|CFile::typeBinary);
		if ( bRet == FALSE ) {
			return 0;
		}

		int nDataSegSize = CPpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
		int nCurPacketNo = 1;
		UINT64 llLeftLen = filePhoto.GetLength();
		int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
		UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

		while ( nCurPacketNo <= nTotalPacketCount ) {
			// calculate the data size to be sent
			int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

			// read data
			filePhoto.Read(bufRead, nToBeSent);

			// build a new packet
			CApdtPacket *pApdtPacket = new CApdtPacket(PACKET_TYPE_REQ, nToBeSent);

			pApdtPacket->setReqCurFileNo(i+1);
			pApdtPacket->setReqTotalFileCount(nPhotosCount);
			pApdtPacket->setReqFileName(filePhoto.GetFileName());
			pApdtPacket->setReqCurPacketNo(nCurPacketNo);
			pApdtPacket->setReqTotalPacketCount(nTotalPacketCount);
			pApdtPacket->setReqDataBuf(bufRead, nToBeSent);

			pAndroidDevice->sendPacket(pApdtPacket);

			STRestoreAppsData *pRestoreAppsData = pAndroidDevice->m_pRestoreAppsData;
			while (TRUE)
			{
				if (pAndroidDevice->m_pRestoreAppsData != NULL && 
					pAndroidDevice->m_pRestoreAppsData->nCurFileNo == i+1 &&
					pAndroidDevice->m_pRestoreAppsData->nTotalFileCount == nPhotosCount &&
					pAndroidDevice->m_pRestoreAppsData->nCurPacketNo == nCurPacketNo &&
					pAndroidDevice->m_pRestoreAppsData->nTotalPacketCount == nTotalPacketCount)
				{			
					pAndroidDevice->m_pRestoreTask->onRestoreAppsProgress((WPARAM)pAndroidDevice->m_pRestoreAppsData, (LPARAM)0);
					delete pRestoreAppsData;
					break;
				}
				Sleep(SEND_DELAY_MS);
			}

			delete pApdtPacket;

			// next turn
			nCurPacketNo ++;
			llLeftLen -= nToBeSent;
		}

		free(bufRead);

		filePhoto.Close();
	}

	return 1;
}