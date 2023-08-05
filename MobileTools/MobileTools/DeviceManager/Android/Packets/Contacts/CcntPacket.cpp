#include "StdAfx.h"
#include "CcntPacket.h"

#include "MiscUtils.h"

CCcntPacket::CCcntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketCcntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_CCNT & 0xff;
	}
}

int CCcntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCcntRsp *pPktCcntRsp = (STPacketCcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktCcntRsp->n1Ret;
	}

	return -1;
}

int CCcntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCcntRsp *pPktCcntRsp = (STPacketCcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktCcntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktCcntRsp->n2Count1);
	}

	return -1;
}
