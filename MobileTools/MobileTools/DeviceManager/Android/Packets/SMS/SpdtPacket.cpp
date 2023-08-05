#include "StdAfx.h"
#include "SpdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CSpdtPacket::CSpdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketSpdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_SPDT & 0xff;
	}
}

void CSpdtPacket::setReqDataType(int i_nDataType)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketSpdtReq *pPktSpdtReq = (STPacketSpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktSpdtReq->n1DataType = i_nDataType & 0xff;
	}
}

void CSpdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketSpdtReq *pPktSpdtReq = (STPacketSpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktSpdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CSpdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketSpdtReq *pPktSpdtReq = (STPacketSpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktSpdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CSpdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketSpdtReq *pPktSpdtReq = (STPacketSpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktSpdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+SPDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CSpdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSpdtRsp *pPktSpdtRsp = (STPacketSpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktSpdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CSpdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketSpdtRsp *pPktSpdtRsp = (STPacketSpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktSpdtRsp->n4TotalPacketCount);
	}

	return -1;
}

int CSpdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - SPDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
