// AgentSession.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "AgentSession.h"

#include "AndroidDevice.h"
#include "PacketBase.h"

// CAgentSession

CAgentSession::CAgentSession(CAndroidDevice *i_pDevice)
{
	m_pDevice = i_pDevice;
	m_enSessionStatus = STATUS_DISCONNECTED;
}

CAgentSession::~CAgentSession()
{
	CAsyncSocket::ShutDown();
	CAsyncSocket::Close();
}


// CAgentSession member functions


void CAgentSession::OnClose(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	TRACE("OnClose\n");
	CAsyncSocket::Close();

	m_enSessionStatus = STATUS_DISCONNECTED;

	if ( m_pDevice != NULL ) {
		m_pDevice->onSessionClose(nErrorCode);
	}

	CAsyncSocket::OnClose(nErrorCode);
}


void CAgentSession::OnConnect(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	m_enSessionStatus = STATUS_CONNECTED;

	if ( m_pDevice != NULL ) {
		m_pDevice->onSessionConnect(nErrorCode);
	}

	CAsyncSocket::OnConnect(nErrorCode);
}


void CAgentSession::OnOutOfBandData(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	TRACE("OnOutOfBandData\n");
	if ( m_pDevice != NULL ) {
		m_pDevice->onSessionOutOfBandData(nErrorCode);
	}

	CAsyncSocket::OnOutOfBandData(nErrorCode);
}


void CAgentSession::OnReceive(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	if ( m_pDevice != NULL ) {
		m_pDevice->onSessionReceive(nErrorCode);
	}

	CAsyncSocket::OnReceive(nErrorCode);
}


void CAgentSession::OnSend(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	if ( m_pDevice != NULL ) {
		m_pDevice->onSessionSend(nErrorCode);
	}

	CAsyncSocket::OnSend(nErrorCode);
}

ENSessionStatus CAgentSession::getStatus()
{
	return m_enSessionStatus;
}

BOOL CAgentSession::Connect(LPCTSTR lpszHostAddress, UINT nHostPort)
{
	BOOL bRet;
	
	m_enSessionStatus = STATUS_CONNECTING;

#if 0
	// non-blocking mode
	bRet = CAsyncSocket::Connect(lpszHostAddress, nHostPort);
	if ( bRet == FALSE ) {
		DWORD dwErrID = GetLastError();

		if ( dwErrID == WSAEWOULDBLOCK ) {
			bRet = TRUE;
		} else {
			bRet = FALSE;
		}
	}
#else
	// blocking mode
	// http://msgroups.net/microsoft.public.vc.mfc/casyncsocket-connect-blocking/550663
	CAsyncSocket::AsyncSelect(0);

	// enable blocking for the connect call
	//
	DWORD dwValue = 0;
	if (!CAsyncSocket::IOCtl(FIONBIO, &dwValue)) {
		return FALSE;
	}

	bRet = CAsyncSocket::Connect(lpszHostAddress, nHostPort);

	// set socket back to non-blocking after Connect
	// finished
	//
	dwValue = 1;
	CAsyncSocket::IOCtl(FIONBIO, &dwValue);
	CAsyncSocket::AsyncSelect(FD_READ | FD_WRITE | FD_CLOSE);

	m_enSessionStatus = STATUS_CONNECTED;
#endif

	return bRet;
}
