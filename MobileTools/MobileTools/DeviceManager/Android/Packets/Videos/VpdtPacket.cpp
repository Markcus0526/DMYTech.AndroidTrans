#include "StdAfx.h"
#include "VpdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CVpdtPacket::CVpdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketVpdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_VPDT & 0xff;
	}
}

void CVpdtPacket::setReqCurFileNo(int i_nCurFileNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktVpdtReq->n4CurFileNo = CMiscUtils::swap_uint32(i_nCurFileNo);
	}
}

void CVpdtPacket::setReqTotalFileCount(int i_nTotalFileCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktVpdtReq->n4TotalFileCount = CMiscUtils::swap_uint32(i_nTotalFileCount);
	}
}

void CVpdtPacket::setReqAlbum(LPCTSTR i_szAlbum)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8AlbumName(i_szAlbum, CP_UTF8);
		memset(pPktVpdtReq->szFileName, 0, VPDT_ALBUM_NAME_LEN);
		int nCopiedStrLen = strlen(utf8AlbumName.m_psz)>VPDT_ALBUM_NAME_LEN-1 ? VPDT_ALBUM_NAME_LEN-1 : strlen(utf8AlbumName.m_psz);
		memcpy(pPktVpdtReq->szAlbum, utf8AlbumName.m_psz, nCopiedStrLen);
		pPktVpdtReq->szAlbum[nCopiedStrLen] = 0;
	}
}

void CVpdtPacket::setReqFileName(LPCTSTR i_szFileName)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8FileName(i_szFileName, CP_UTF8);
		memset(pPktVpdtReq->szFileName, 0, VPDT_FILE_NAME_LEN);
		int nCopiedStrLen = strlen(utf8FileName.m_psz)>VPDT_FILE_NAME_LEN-1 ? VPDT_FILE_NAME_LEN-1 : strlen(utf8FileName.m_psz);
		memcpy(pPktVpdtReq->szFileName, utf8FileName.m_psz, nCopiedStrLen);
		pPktVpdtReq->szFileName[nCopiedStrLen] = 0;
	}
}

void CVpdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktVpdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CVpdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktVpdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CVpdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketVpdtReq *pPktVpdtReq = (STPacketVpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktVpdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+VPDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CVpdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVpdtRsp *pPktVpdtRsp = (STPacketVpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVpdtRsp->n4CurFileNo);
	}

	return -1;
}

int CVpdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVpdtRsp *pPktVpdtRsp = (STPacketVpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVpdtRsp->n4TotalFileCount);
	}

	return -1;
}

int CVpdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVpdtRsp *pPktVpdtRsp = (STPacketVpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVpdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CVpdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVpdtRsp *pPktVpdtRsp = (STPacketVpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVpdtRsp->n4TotalPacketCount);
	}

	return -1;
}

int CVpdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - VPDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
