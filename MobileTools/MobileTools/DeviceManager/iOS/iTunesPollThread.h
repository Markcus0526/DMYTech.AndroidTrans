#pragma once

#include "DllsWrapper.h"

// CiTunesPollThread

class CiTunesPollThread : public CWinThread
{
	DECLARE_DYNCREATE(CiTunesPollThread)

protected:
	CiTunesPollThread();           // protected constructor used by dynamic creation
	virtual ~CiTunesPollThread();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	//void setUiThread( CWinThread *i_pUIThread );
	static void onDeviceChanged(am_device_notification_callback_info* info, int code);

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual int Run();

private:
	CWinThread *m_pUIThread;
	int m_nDeviceCount;
};


