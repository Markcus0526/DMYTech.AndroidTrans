#include "StdAfx.h"
#include "McntPacket.h"

#include "MiscUtils.h"

CMcntPacket::CMcntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketMcntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_MCNT & 0xff;
	}
}

int CMcntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMcntRsp *pPktMcntRsp = (STPacketMcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktMcntRsp->n1Ret;
	}

	return -1;
}

int CMcntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMcntRsp *pPktMcntRsp = (STPacketMcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktMcntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktMcntRsp->n2Count1);
	}

	return -1;
}
