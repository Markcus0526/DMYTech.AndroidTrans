#pragma once

#include <afxsock.h>

class CAndroidDevice;
class CPacketBase;

typedef enum {
	STATUS_DISCONNECTED,
	STATUS_CONNECTING,
	STATUS_CONNECTED
} ENSessionStatus;

// CAgentSession command target

class CAgentSession : public CAsyncSocket
{
private:
	CAndroidDevice *m_pDevice;
	ENSessionStatus m_enSessionStatus;

public:
	CAgentSession(CAndroidDevice *i_pDevice);
	virtual ~CAgentSession();

	ENSessionStatus getStatus();

	// CAsyncSocket function redefine
	BOOL Connect(LPCTSTR lpszHostAddress, UINT nHostPort);

protected:
	// CAsyncSocket event handlers
	virtual void OnClose(int nErrorCode);
	virtual void OnConnect(int nErrorCode);
	virtual void OnOutOfBandData(int nErrorCode);
	virtual void OnReceive(int nErrorCode);
	virtual void OnSend(int nErrorCode);
};

