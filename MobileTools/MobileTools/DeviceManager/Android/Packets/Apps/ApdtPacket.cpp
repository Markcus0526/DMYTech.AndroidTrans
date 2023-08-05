#include "StdAfx.h"
#include "ApdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CApdtPacket::CApdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketApdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_APDT & 0xff;
	}
}

void CApdtPacket::setReqCurFileNo(int i_nCurFileNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketApdtReq *pPktApdtReq = (STPacketApdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktApdtReq->n4CurFileNo = CMiscUtils::swap_uint32(i_nCurFileNo);
	}
}

void CApdtPacket::setReqTotalFileCount(int i_nTotalFileCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketApdtReq *pPktApdtReq = (STPacketApdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktApdtReq->n4TotalFileCount = CMiscUtils::swap_uint32(i_nTotalFileCount);
	}
}

void CApdtPacket::setReqFileName(LPCTSTR i_szFileName)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketApdtReq *pPktApdtReq = (STPacketApdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8FileName(i_szFileName, CP_UTF8);
		memset(pPktApdtReq->szFileName, 0, APDT_FILE_NAME_LEN);
		int nCopiedStrLen = strlen(utf8FileName.m_psz)>APDT_FILE_NAME_LEN-1 ? APDT_FILE_NAME_LEN-1 : strlen(utf8FileName.m_psz);
		memcpy(pPktApdtReq->szFileName, utf8FileName.m_psz, nCopiedStrLen);
		pPktApdtReq->szFileName[nCopiedStrLen] = 0;
	}
}

void CApdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketApdtReq *pPktApdtReq = (STPacketApdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktApdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CApdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketApdtReq *pPktApdtReq = (STPacketApdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktApdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CApdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketApdtReq *pPktApdtReq = (STPacketApdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktApdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+APDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CApdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketApdtRsp *pPktApdtRsp = (STPacketApdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktApdtRsp->n4CurFileNo);
	}

	return -1;
}

int CApdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketApdtRsp *pPktApdtRsp = (STPacketApdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktApdtRsp->n4TotalFileCount);
	}

	return -1;
}

int CApdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketApdtRsp *pPktApdtRsp = (STPacketApdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktApdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CApdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketApdtRsp *pPktApdtRsp = (STPacketApdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktApdtRsp->n4TotalPacketCount);
	}

	return -1;
}

int CApdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - APDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
