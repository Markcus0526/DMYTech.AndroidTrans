#pragma once



// CAdbPollThread

class CAdbPollThread : public CWinThread
{
	DECLARE_DYNCREATE(CAdbPollThread)

protected:
	CAdbPollThread();           // protected constructor used by dynamic creation
	virtual ~CAdbPollThread();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	//void setUiThread( CWinThread *i_pUIThread );

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual int Run();

private:
	CWinThread *m_pUIThread;
	int m_nDeviceCount;
};


