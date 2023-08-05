#include "StdAfx.h"
#include "LcntPacket.h"

#include "MiscUtils.h"

CLcntPacket::CLcntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketLcntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_LCNT & 0xff;
	}
}


int CLcntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLcntRsp *pPktLcntRsp = (STPacketLcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktLcntRsp->n1Ret;
	}

	return -1;
}

int CLcntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLcntRsp *pPktLcntRsp = (STPacketLcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktLcntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktLcntRsp->n2Count1);
	}

	return -1;
}
