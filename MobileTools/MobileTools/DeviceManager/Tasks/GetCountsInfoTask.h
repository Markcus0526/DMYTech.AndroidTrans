#pragma once

class CDeviceTempl;

#define MSG_SET_TARGET_DEVICE			(WM_USER+200)
#define MSG_GET_COUNTS_INFO				(WM_USER+201)

#define MSG_CONTACT_COUNT_DEV				(WM_USER+211)
#define MSG_SMS_COUNT_DEV					(WM_USER+212)
#define MSG_CALLLOG_COUNT_DEV				(WM_USER+213)
#define MSG_PHOTO_COUNT_DEV					(WM_USER+214)
#define MSG_MUSIC_COUNT_DEV					(WM_USER+215)
#define MSG_VIDEO_COUNT_DEV					(WM_USER+216)
#define MSG_APP_COUNT_DEV					(WM_USER+217)

#define ITEM_COUNT						7

// CGetCountsInfoTask

class CGetCountsInfoTask : public CWinThread
{
	DECLARE_DYNCREATE(CGetCountsInfoTask)

public: // declare these constructor and destructor as public with m_bAutoDelete=FALSE
	CGetCountsInfoTask();           // protected constructor used by dynamic creation
	virtual ~CGetCountsInfoTask();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	// http://www.murrayc.com/learning/windows/multithreading.shtml
	// You may have the thread carry out tasks in response to messages which you send it, 
	// or you can override the CWinThread::Run() method which is called after the thread is created. 
	// Note that if you override ::Run() the thread will no longer be able to receive messages.
	// virtual int Run();

	// message handlers from UI
	void onCmdSetTargetDevice(WPARAM i_wParam, LPARAM i_lParam);
	void onCmdGetCountsInfo(WPARAM i_wParam, LPARAM i_lParam);

	// message handlers from the device
	void onContactCountDev(WPARAM i_wParam, LPARAM i_lParam);
	void onSmsCountDev(WPARAM i_wParam, LPARAM i_lParam);
	void onCallLogCountDev(WPARAM i_wParam, LPARAM i_lParam);
	void onPhotoCountDev(WPARAM i_wParam, LPARAM i_lParam);
	void onMusicCountDev(WPARAM i_wParam, LPARAM i_lParam);
	void onVideoCountDev(WPARAM i_wParam, LPARAM i_lParam);
	void onAppCountDev(WPARAM i_wParam, LPARAM i_lParam);

protected:
	DECLARE_MESSAGE_MAP()

private:
	CDeviceTempl *m_pTargetDevice;
};


