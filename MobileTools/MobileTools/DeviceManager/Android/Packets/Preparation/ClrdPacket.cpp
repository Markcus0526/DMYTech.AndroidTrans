#include "StdAfx.h"
#include "ClrdPacket.h"


CClrdPacket::CClrdPacket(ENPacketType i_enPacketType)
	: CPacketBase()
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketClrdRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_CLRD & 0xff;
	}
}

int CClrdPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketClrdRsp *pPktClrdRsp = (STPacketClrdRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktClrdRsp->n1Ret;
	}

	return -1;
}

ENEraseItem CClrdPacket::getRspItem()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketClrdRsp *pPktClrdRsp = (STPacketClrdRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (ENEraseItem)pPktClrdRsp->n1Item;
	}

	return ERASE_ITEM_NONE;
}

int CClrdPacket::getRspProgress()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketClrdRsp *pPktClrdRsp = (STPacketClrdRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (int)pPktClrdRsp->n1Progress;
	}

	return -1;
}
