#include "StdAfx.h"
#include "LgdtPacket.h"

#include "MiscUtils.h"


CLgdtPacket::CLgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketLgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_LGDT & 0xff;
	}
}


int CLgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLgdtRsp *pPktLgdtRsp = (STPacketLgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktLgdtRsp->n1Ret;
	}

	return -1;
}

int CLgdtPacket::getRspDataType()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLgdtRsp *pPktLgdtRsp = (STPacketLgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktLgdtRsp->n1DataType;
	}

	return -1;
}

int CLgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLgdtRsp *pPktLgdtRsp = (STPacketLgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktLgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CLgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLgdtRsp *pPktLgdtRsp = (STPacketLgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktLgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CLgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLgdtRsp *pPktLgdtRsp = (STPacketLgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktLgdtRsp->data;
	}

	return NULL;
}

int CLgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLgdtRsp *pPktLgdtRsp = (STPacketLgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketLgdtRsp)+sizeof(pPktLgdtRsp->data));
	}

	return -1;
}
