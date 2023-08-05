#include "StdAfx.h"
#include "AcntPacket.h"

#include "MiscUtils.h"

CAcntPacket::CAcntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketAcntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_ACNT & 0xff;
	}
}

int CAcntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAcntRsp *pPktAcntRsp = (STPacketAcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktAcntRsp->n1Ret;
	}

	return -1;
}

int CAcntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAcntRsp *pPktAcntRsp = (STPacketAcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktAcntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktAcntRsp->n2Count1);
	}

	return -1;
}
