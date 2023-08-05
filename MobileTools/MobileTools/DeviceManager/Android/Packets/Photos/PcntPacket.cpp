#include "StdAfx.h"
#include "PcntPacket.h"

#include "MiscUtils.h"

CPcntPacket::CPcntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketPcntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_PCNT & 0xff;
	}
}

int CPcntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPcntRsp *pPktPcntRsp = (STPacketPcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktPcntRsp->n1Ret;
	}

	return -1;
}

int CPcntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPcntRsp *pPktPcntRsp = (STPacketPcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktPcntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktPcntRsp->n2Count1);
	}

	return -1;
}
