#pragma once
#include "devicetempl.h"

#include "AgentSession.h"
#include "PacketBase.h"
#include "RestoreTask.h"
//#include "PpdtPacket.h"

//#include "3rdparty/ByteBufferCpp/ByteBuffer.h"

#define RECV_BUFFER_SIZE			409600
#define SEND_BUFFER_SIZE			409600


class CAndroidDevice :
	public CDeviceTempl
{
public:
	CString m_szContactsPath;
	CString m_szSmsPath;
	CString m_szCallLogsPath;
	CArray<STPhotoItem> *m_arrPhotoItems;
	CArray<STVideoItem> *m_arrVideoItems;
	CArray<STMusicItem> *m_arrMusicItems;
	CArray<STAppItem> *m_arrAppItems;

// 	int m_nPhotosCount;
// 	int m_nVideosCount;
// 	int m_nMusicsCount;
// 	int m_nAppsCount;

	STRestoreContactsData *m_pRestoreContactsData;
	STRestoreSmsData *m_pRestoreSmsData;
	STRestoreCallLogsData *m_pRestoreCallLogsData;
	STRestorePhotosData *m_pRestorePhotosData;
	STRestoreMusicData *m_pRestoreMusicData;
	STRestoreVideosData *m_pRestoreVideosData;
	STRestoreAppsData *m_pRestoreAppsData;

private:
	CString m_szAdbID;
	CString m_szVendor;
	CString m_szModel;
	CString m_szHardwareID;

	CAgentSession m_psockAgentSession;

	BYTE *m_pRcvBuffer;
	int m_nRcvBufLen;

	BYTE *m_pSndBuffer;
	int m_nSndBuflen;
	//CCriticalSection m_lockSndBuffer;

	CWinThread *m_pRestoreContactsThread;
	CWinThread *m_pRestoreSmsThread;
	CWinThread *m_pRestoreCallLogsThread;
	CWinThread *m_pRestorePhotosThread;
	CWinThread *m_pRestoreMusicThread;
	CWinThread *m_pRestoreVideosThread;
	CWinThread *m_pRestoreAppsThread;

public:
	CAndroidDevice(CString &i_szAdbID);
	~CAndroidDevice(void);

	// Get read-only properties
	CString getDeviceID();
	CString getVendor();
	CString getModel();
	CString getDisplayName();

	// Transactions
	void getContactsCountAsync();
	void getSmsCountAsync();
	void getCallLogsCountAsync();
	void getPhotosCountAsync();
	void getMusicCountAsync();
	void getVideosCountAsync();
	void getAppsCountAsync();

	void backupContactsAsync();
	void backupSmsAsync();
	void backupCallLogsAsync();
	void backupPhotosAsync();
	void backupMusicAsync();
	void backupVideosAsync();
	void backupAppsAsync();

	void restoreContactsAsync(CMyBackupPackage *i_pPkg);
	void restoreSmsAsync(CMyBackupPackage *i_pPkg);
	void restoreCallLogsAsync(CMyBackupPackage *i_pPkg);
	void restorePhotosAsync(CMyBackupPackage *i_pPkg);
	void restoreMusicAsync(CMyBackupPackage *i_pPkg);
	void restoreVideosAsync(CMyBackupPackage *i_pPkg);
	void restoreAppsAsync(CMyBackupPackage *i_pPkg);

	void eraseDeviceAsync();

	void exitCurrentJob();

	// handlers for packets to be sent
	int sendPacket(CPacketBase *i_pPkt);

public:
	// Socket events
	void onSessionClose(int nErrorCode);
	void onSessionConnect(int nErrorCode);
	void onSessionOutOfBandData(int nErrorCode);
	void onSessionSend(int nErrorCode);

	void onSessionReceive(int nErrorCode);

private:
	// start the agent app on the target device and establish the socket with the agent.
	BOOL initAgentSession();
	// catch one free port between 51200 - 52000
	int getFreeLocalPort();

	void closeAgentSession();

	// handlers for received packets
	void processReceivedPacket(CPacketBase *i_pPkt);
	void requestHandler(CPacketBase *i_pPkt);
	void responseHandler(CPacketBase *i_pPkt);
	void notificationHandler(CPacketBase *i_pPkt);	
};

