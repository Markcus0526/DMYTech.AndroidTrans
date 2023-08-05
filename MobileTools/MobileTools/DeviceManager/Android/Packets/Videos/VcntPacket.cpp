#include "StdAfx.h"
#include "VcntPacket.h"

#include "MiscUtils.h"

CVcntPacket::CVcntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketVcntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_VCNT & 0xff;
	}
}

int CVcntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVcntRsp *pPktVcntRsp = (STPacketVcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktVcntRsp->n1Ret;
	}

	return -1;
}

int CVcntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVcntRsp *pPktVcntRsp = (STPacketVcntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktVcntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktVcntRsp->n2Count1);
	}

	return -1;
}
