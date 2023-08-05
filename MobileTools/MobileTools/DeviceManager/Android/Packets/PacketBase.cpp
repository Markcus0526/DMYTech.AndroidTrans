#include "StdAfx.h"
#include "PacketBase.h"

#include "Global.h"

#include "portable_endian.h"

CPacketBase::CPacketBase()
{
	m_pBuf = NULL;
	m_nBufLen = 0;
}


CPacketBase::~CPacketBase(void)
{
	if ( m_pBuf != NULL ) {
		GlobalFree(m_pBuf);
	}
}


ENPacketType CPacketBase::getPacketType()
{
	if ( m_pBuf == NULL ) {
		return PACKET_TYPE_NONE;
	}

	STPacketHeader *pPktHeader = (STPacketHeader*)m_pBuf;

	return (ENPacketType)pPktHeader->n1PacketType;
}


ENCommand CPacketBase::getCommand()
{
	if ( m_pBuf == NULL ) {
		return CMD_NONE;
	}

	STPacketHeader *pPktHeader = (STPacketHeader*)m_pBuf;

	return (ENCommand)pPktHeader->n1Cmd;
}


int CPacketBase::getDataLen()
{
	if ( m_pBuf == NULL ) {
		return 0;
	}

	STPacketHeader *pPktHeader = (STPacketHeader*)m_pBuf;

	return (int)pPktHeader->n2DataLen;
}


void* CPacketBase::getBuffer()
{
	return m_pBuf;
}

int CPacketBase::getBufferLen()
{
	return (m_pBuf==NULL) ? 0 : m_nBufLen;
}

/*void CPacketBase::loadFromBuffer(void *i_pBuf)
{
	if ( m_pBuf!=NULL && i_pBuf!=NULL ) {
		memcpy(m_pBuf, i_pBuf, m_nBufLen);
	}
}*/

CPacketBase* CPacketBase::parse(const void *i_pBuf, int i_nParseableLen)
{
	if ( i_nParseableLen < sizeof(STPacketHeader) ) {
		return NULL;
	}

	STPacketHeader *pPktHeader = (STPacketHeader*) i_pBuf;
	if ( i_nParseableLen < sizeof(STPacketHeader)+be16toh(pPktHeader->n2DataLen) ) {
		return NULL;
	}

	//if ( pPktHeader->n2DataLen-sizeof(STPacketHeader) > PKT_SIZE ) {
	//	return NULL;
	//}

	CPacketBase *newPacket = new CPacketBase();
	newPacket->m_nBufLen = sizeof(STPacketHeader)+be16toh(pPktHeader->n2DataLen);

	newPacket->m_pBuf = GlobalAlloc(GPTR, newPacket->m_nBufLen);
	memcpy(newPacket->m_pBuf, i_pBuf, newPacket->m_nBufLen);

	return newPacket;
}
