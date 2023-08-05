#include "StdAfx.h"
#include "LpdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CLpdtPacket::CLpdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketLpdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_LPDT & 0xff;
	}
}

void CLpdtPacket::setReqDataType(int i_nDataType)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketLpdtReq *pPktLpdtReq = (STPacketLpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktLpdtReq->n1DataType = i_nDataType & 0xff;
	}
}

void CLpdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketLpdtReq *pPktLpdtReq = (STPacketLpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktLpdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CLpdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketLpdtReq *pPktLpdtReq = (STPacketLpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktLpdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CLpdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketLpdtReq *pPktLpdtReq = (STPacketLpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktLpdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+LPDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CLpdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLpdtRsp *pPktLpdtRsp = (STPacketLpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktLpdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CLpdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketLpdtRsp *pPktLpdtRsp = (STPacketLpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktLpdtRsp->n4TotalPacketCount);
	}

	return -1;
}

int CLpdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - LPDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
