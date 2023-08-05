#include "StdAfx.h"
#include "CgdtPacket.h"

#include "MiscUtils.h"

CCgdtPacket::CCgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketCgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_CGDT & 0xff;
	}
}


int CCgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCgdtRsp *pPktCgdtRsp = (STPacketCgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktCgdtRsp->n1Ret;
	}

	return -1;
}

int CCgdtPacket::getRspDataType()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCgdtRsp *pPktCgdtRsp = (STPacketCgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktCgdtRsp->n1DataType;
	}

	return -1;
}

int CCgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCgdtRsp *pPktCgdtRsp = (STPacketCgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktCgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CCgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCgdtRsp *pPktCgdtRsp = (STPacketCgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktCgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CCgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCgdtRsp *pPktCgdtRsp = (STPacketCgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktCgdtRsp->data;
	}

	return NULL;
}

int CCgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCgdtRsp *pPktCgdtRsp = (STPacketCgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketCgdtRsp)+sizeof(pPktCgdtRsp->data));
	}

	return -1;
}
