#pragma once

#include "EraseProcess.h"

class CDeviceTempl;

// Message codes
#define MSG_ERASE_SET_DEST_DEVICE				(WM_USER+500)
#define MSG_DO_ERASE							(WM_USER+501)

#define MSG_ERASE_PHOTOS_PROGRESS_DEV			(WM_USER+511)
#define MSG_ERASE_MUSIC_VIDEOS_PROGRESS_DEV		(WM_USER+512)
#define MSG_ERASE_APPS_PROGRESS_DEV				(WM_USER+513)
#define MSG_ERASE_SYSTEM_DATA_PROGRESS_DEV		(WM_USER+514)
#define MSG_ERASE_OTHERS_PROGRESS_DEV			(WM_USER+515)


// Data from the message
typedef struct {
	int nRetCode;
	int nEraseProgress;
}STEraseProgressData;

// CEraseTask

class CEraseTask : public CWinThread
{
	DECLARE_DYNCREATE(CEraseTask)

public: // declare these constructor and destructor as public with m_bAutoDelete=FALSE
	CEraseTask();           // protected constructor used by dynamic creation
	virtual ~CEraseTask();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	// http://www.murrayc.com/learning/windows/multithreading.shtml
	// You may have the thread carry out tasks in response to messages which you send it, 
	// or you can override the CWinThread::Run() method which is called after the thread is created. 
	// Note that if you override ::Run() the thread will no longer be able to receive messages.
	// virtual int Run();

	// message handlers from ErasePage
	void onCmdSetDestDevice(WPARAM i_wParam, LPARAM i_lParam);
	void onCmdDoErase(WPARAM i_wParam, LPARAM i_lParam);

	// message handlers from the device
	void onErasePhotosProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onEraseMusicVideosProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onEraseAppsProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onEraseSystemDataProgress(WPARAM i_wParam, LPARAM i_lParam);
	void onEraseOthersProgress(WPARAM i_wParam, LPARAM i_lParam);

	// Erase_ITEM_*, %*100
	// i.e., Erase_ITEM_CONTACTS, 70
	int calcTotalPercent (int i_nItem, double i_nIndividualPercent);

protected:
	DECLARE_MESSAGE_MAP()

private:
	CDeviceTempl *m_pDestDevice;

	int m_nTotalPercent[UI_ERASE_ITEMS_COUNT];
};


