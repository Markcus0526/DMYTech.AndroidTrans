#pragma once

class CDeviceTempl;
class CMyBackupPackage;

// Message codes
#define MSG_RESTORE_SET_DEST_DEVICE				(WM_USER+400)
#define MSG_DO_RESTORE							(WM_USER+401)

#define MSG_RESTORE_CONTACTS_PROGRESS			(WM_USER+411)
#define MSG_RESTORE_SMS_PROGRESS				(WM_USER+412)
#define MSG_RESTORE_CALLLOGS_PROGRESS			(WM_USER+413)
#define MSG_RESTORE_PHOTOS_PROGRESS				(WM_USER+414)
#define MSG_RESTORE_MUSIC_PROGRESS				(WM_USER+415)
#define MSG_RESTORE_VIDEOS_PROGRESS				(WM_USER+416)
#define MSG_RESTORE_APPS_PROGRESS				(WM_USER+417)

// Data from the message
// BackupTask의 자료구조에서 progress계산에 필요한것만 남기고 나머지는 제거함.
typedef struct {
	int nCurPacketNo;
	int nTotalPacketCount;
}STRestoreContactsData, STRestoreSmsData, STRestoreCallLogsData;

typedef struct {
	int nCurFileNo;
	int nTotalFileCount;
	int nCurPacketNo;
	int nTotalPacketCount;
}STRestorePhotosData, STRestoreMusicData, STRestoreVideosData, STRestoreAppsData;


// CBackupTask

class CRestoreTask : public CWinThread
{
	DECLARE_DYNCREATE(CRestoreTask)

public: // declare these constructor and destructor as public with m_bAutoDelete=FALSE
	CRestoreTask();           // protected constructor used by dynamic creation
	virtual ~CRestoreTask();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	// http://www.murrayc.com/learning/windows/multithreading.shtml
	// You may have the thread carry out tasks in response to messages which you send it, 
	// or you can override the CWinThread::Run() method which is called after the thread is created. 
	// Note that if you override ::Run() the thread will no longer be able to receive messages.
	// virtual int Run();

	// message handlers from BackupPage
	void onCmdSetDestDevice(WPARAM i_wParam, LPARAM i_lParam);
	void onCmdDoRestore(WPARAM i_wParam, LPARAM i_lParam);

	// message handlers from the device
	void onRestoreContactsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onRestoreSmsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onRestoreCallLogsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onRestorePhotosProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onRestoreMusicProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onRestoreVideosProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onRestoreAppsProgress(WPARAM i_wParam, LPARAM i_lParam);

	// BACKUP_ITEM_*, %*100
	// i.e., BACKUP_ITEM_CONTACTS, 70
	int calcTotalPercent (int i_nItem, double i_nIndividualPercent);

protected:
	DECLARE_MESSAGE_MAP()

private:
	CDeviceTempl *m_pDestDevice;
	CMyBackupPackage *m_pBackupPackage;

	CFile m_fRestoreContactsFile;
	CFile m_fRestoreSmsFile;
	CFile m_fRestoreCallLogsFile;
	CFile m_fRestorePhotosFile;
	CFile m_fRestoreMusicFile;
	CFile m_fRestoreVideosFile;
	CFile m_fRestoreAppsFile;

	UINT m_nCheckedStates;
	UINT m_nTotalPercent;
	BOOL m_bIndividualCompleteness; // BackupTask의 주석을 참고할것.
};


