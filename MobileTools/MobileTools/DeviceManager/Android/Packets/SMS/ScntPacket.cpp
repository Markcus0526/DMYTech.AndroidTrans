#include "StdAfx.h"
#include "ScntPacket.h"

#include "MiscUtils.h"

CScntPacket::CScntPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketScntRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_SCNT & 0xff;
	}
}

int CScntPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketScntRsp *pPktScntRsp = (STPacketScntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktScntRsp->n1Ret;
	}

	return -1;
}

int CScntPacket::getRspCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketScntRsp *pPktScntRsp = (STPacketScntRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return ((int)pPktScntRsp->n1Count2 << 16) + CMiscUtils::swap_uint16(pPktScntRsp->n2Count1);
	}

	return -1;
}
