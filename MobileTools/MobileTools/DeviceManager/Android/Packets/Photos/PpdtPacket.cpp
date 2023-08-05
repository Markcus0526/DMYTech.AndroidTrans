#include "StdAfx.h"
#include "PpdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CPpdtPacket::CPpdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketPpdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_PPDT & 0xff;
	}
}

void CPpdtPacket::setReqCurFileNo(int i_nCurFileNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktPpdtReq->n4CurFileNo = CMiscUtils::swap_uint32(i_nCurFileNo);
	}
}

void CPpdtPacket::setReqTotalFileCount(int i_nTotalFileCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktPpdtReq->n4TotalFileCount = CMiscUtils::swap_uint32(i_nTotalFileCount);
	}
}

void CPpdtPacket::setReqAlbum(LPCTSTR i_szAlbum)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8AlbumName(i_szAlbum, CP_UTF8);
		memset(pPktPpdtReq->szFileName, 0, PPDT_ALBUM_NAME_LEN);
		int nCopiedStrLen = strlen(utf8AlbumName.m_psz)>PPDT_ALBUM_NAME_LEN-1 ? PPDT_ALBUM_NAME_LEN-1 : strlen(utf8AlbumName.m_psz);
		memcpy(pPktPpdtReq->szAlbum, utf8AlbumName.m_psz, nCopiedStrLen);
		pPktPpdtReq->szAlbum[nCopiedStrLen] = 0;
	}
}

void CPpdtPacket::setReqFileName(LPCTSTR i_szFileName)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8FileName(i_szFileName, CP_UTF8);
		memset(pPktPpdtReq->szFileName, 0, PPDT_FILE_NAME_LEN);
		int nCopiedStrLen = strlen(utf8FileName.m_psz)>PPDT_FILE_NAME_LEN-1 ? PPDT_FILE_NAME_LEN-1 : strlen(utf8FileName.m_psz);
		memcpy(pPktPpdtReq->szFileName, utf8FileName.m_psz, nCopiedStrLen);
		pPktPpdtReq->szFileName[nCopiedStrLen] = 0;
	}
}

void CPpdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktPpdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CPpdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktPpdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CPpdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketPpdtReq *pPktPpdtReq = (STPacketPpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktPpdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+PPDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CPpdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPpdtRsp *pPktPpdtRsp = (STPacketPpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPpdtRsp->n4CurFileNo);
	}

	return -1;
}

int CPpdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPpdtRsp *pPktPpdtRsp = (STPacketPpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPpdtRsp->n4TotalFileCount);
	}

	return -1;
}

int CPpdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPpdtRsp *pPktPpdtRsp = (STPacketPpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPpdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CPpdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPpdtRsp *pPktPpdtRsp = (STPacketPpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPpdtRsp->n4TotalPacketCount);
	}

	return -1;
}

int CPpdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - PPDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
