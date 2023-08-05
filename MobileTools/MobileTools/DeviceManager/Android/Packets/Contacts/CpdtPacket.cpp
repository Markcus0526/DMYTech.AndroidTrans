#include "StdAfx.h"
#include "CpdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CCpdtPacket::CCpdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketCpdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_CPDT & 0xff;
	}
}

void CCpdtPacket::setReqDataType(int i_nDataType)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketCpdtReq *pPktCpdtReq = (STPacketCpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktCpdtReq->n1DataType = i_nDataType & 0xff;
	}
}

void CCpdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketCpdtReq *pPktCpdtReq = (STPacketCpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktCpdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CCpdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketCpdtReq *pPktCpdtReq = (STPacketCpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktCpdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CCpdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketCpdtReq *pPktCpdtReq = (STPacketCpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktCpdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+CPDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CCpdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCpdtRsp *pPktCpdtRsp = (STPacketCpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktCpdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CCpdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketCpdtRsp *pPktCpdtRsp = (STPacketCpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktCpdtRsp->n4TotalPacketCount);
	}

	return -1;
}

int CCpdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - CPDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
