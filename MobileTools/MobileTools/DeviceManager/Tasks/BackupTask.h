#pragma once

class CDeviceTempl;
class CMyBackupPackageBuilder;

// Message codes
#define MSG_BACKUP_SET_SOURCE_DEVICE			(WM_USER+300)
#define MSG_DO_BACKUP							(WM_USER+301)

#define MSG_BACKUP_CONTACTS_PROGRESS			(WM_USER+311)
#define MSG_BACKUP_SMS_PROGRESS					(WM_USER+312)
#define MSG_BACKUP_CALLLOGS_PROGRESS			(WM_USER+313)
#define MSG_BACKUP_PHOTOS_PROGRESS				(WM_USER+314)
#define MSG_BACKUP_MUSIC_PROGRESS				(WM_USER+315)
#define MSG_BACKUP_VIDEOS_PROGRESS				(WM_USER+316)
#define MSG_BACKUP_APPS_PROGRESS				(WM_USER+317)

// Data from the message
typedef struct {
	int nRetCode;
	int nDataType;
	int nCurPacketNo;
	int nTotalPacketCount;
	UCHAR *pData;
	int nDataLen;
	bool bBusy;
}STBackupContactsData, STBackupSmsData, STBackupCallLogsData;

typedef struct {
	int nRetCode;
	int nCurFileNo;
	int nTotalFileCount;
	CString szAlbum;
	CString szFileName;
	int nCurPacketNo;
	int nTotalPacketCount;
	UCHAR *pData;
	int nDataLen;
	bool bBusy;
}STBackupPhotosData, STBackupVideosData;

typedef struct {
	int nRetCode;
	int nType;
	int nCurFileNo;
	int nTotalFileCount;
	CString szAlbum;
	CString szFileName;
	int nCurPacketNo;
	int nTotalPacketCount;
	UCHAR *pData;
	int nDataLen;
	bool bBusy;
}STBackupMusicData;

typedef struct {
	int nRetCode;
	int nCurFileNo;
	int nTotalFileCount;
	CString szFileName;
	int nCurPacketNo;
	int nTotalPacketCount;
	UCHAR *pData;
	int nDataLen;
	bool bBusy;
}STBackupAppsData;

// CBackupTask

class CBackupTask : public CWinThread
{
	DECLARE_DYNCREATE(CBackupTask)

public: // declare these constructor and destructor as public with m_bAutoDelete=FALSE
	CBackupTask();           // protected constructor used by dynamic creation
	virtual ~CBackupTask();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	// http://www.murrayc.com/learning/windows/multithreading.shtml
	// You may have the thread carry out tasks in response to messages which you send it, 
	// or you can override the CWinThread::Run() method which is called after the thread is created. 
	// Note that if you override ::Run() the thread will no longer be able to receive messages.
	// virtual int Run();

	// message handlers from BackupPage
	void onCmdSetSourceDevice(WPARAM i_wParam, LPARAM i_lParam);
	void onCmdDoBackup(WPARAM i_wParam, LPARAM i_lParam);

	// message handlers from the device
	void onBackupContactsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onBackupSmsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onBackupCallLogsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onBackupPhotosProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onBackupMusicProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onBackupVideosProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onBackupAppsProgress(WPARAM i_wParam, LPARAM i_lParam);

	// BACKUP_ITEM_*, %*100
	// i.e., BACKUP_ITEM_CONTACTS, 70
	int calcTotalPercent (int i_nItem, double i_nIndividualPercent);

protected:
	DECLARE_MESSAGE_MAP()

private:
	CDeviceTempl *m_pSourceDevice;
	CMyBackupPackageBuilder *m_pMyBackupPackageBuilder;

	CFile m_fBackupContactsFile;
	CFile m_fBackupSmsFile;
	CFile m_fBackupCallLogsFile;
	CFile m_fBackupPhotosFile;
	CFile m_fBackupMusicFile;
	CFile m_fBackupVideosFile;
	CFile m_fBackupAppsFile;

	UINT m_nCheckedStates;
	UINT m_nTotalPercent;
	BOOL m_bIndividualCompleteness; // TotalPercent값이 100에서 변하지 않는 상태에서 
									// Completeness가 TRUE로 되는 경우의 처리를 위하여 이 변수를 리용함.
};


