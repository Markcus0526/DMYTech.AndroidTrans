#include "StdAfx.h"
#include "SgdtPacket.h"

#include "MiscUtils.h"


CSgdtPacket::CSgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketSgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_SGDT & 0xff;
	}
}


int CSgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSgdtRsp *pPktSgdtRsp = (STPacketSgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktSgdtRsp->n1Ret;
	}

	return -1;
}

int CSgdtPacket::getRspDataType()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSgdtRsp *pPktSgdtRsp = (STPacketSgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktSgdtRsp->n1DataType;
	}

	return -1;
}

int CSgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSgdtRsp *pPktSgdtRsp = (STPacketSgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktSgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CSgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSgdtRsp *pPktSgdtRsp = (STPacketSgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktSgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CSgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSgdtRsp *pPktSgdtRsp = (STPacketSgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktSgdtRsp->data;
	}

	return NULL;
}

int CSgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSgdtRsp *pPktSgdtRsp = (STPacketSgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketSgdtRsp)+sizeof(pPktSgdtRsp->data));
	}

	return -1;
}
