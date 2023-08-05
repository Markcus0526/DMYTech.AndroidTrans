#include "StdAfx.h"
#include "MpdtPacket.h"
#include "Global.h"
#include "MiscUtils.h"


CMpdtPacket::CMpdtPacket(ENPacketType i_enPacketType, int i_nDataSize)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketMpdtReq);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_MPDT & 0xff;
	}
}

void CMpdtPacket::setReqDataType(ENMusicType i_enMusicType)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktMpdtReq->n1DataType = i_enMusicType & 0xff;
	}
}

void CMpdtPacket::setReqCurFileNo(int i_nCurFileNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktMpdtReq->n4CurFileNo = CMiscUtils::swap_uint32(i_nCurFileNo);
	}
}

void CMpdtPacket::setReqTotalFileCount(int i_nTotalFileCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktMpdtReq->n4TotalFileCount = CMiscUtils::swap_uint32(i_nTotalFileCount);
	}
}

void CMpdtPacket::setReqAlbum(LPCTSTR i_szAlbum)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8AlbumName(i_szAlbum, CP_UTF8);
		memset(pPktMpdtReq->szFileName, 0, MPDT_ALBUM_NAME_LEN);
		int nCopiedStrLen = strlen(utf8AlbumName.m_psz)>MPDT_ALBUM_NAME_LEN-1 ? MPDT_ALBUM_NAME_LEN-1 : strlen(utf8AlbumName.m_psz);
		memcpy(pPktMpdtReq->szAlbum, utf8AlbumName.m_psz, nCopiedStrLen);
		pPktMpdtReq->szAlbum[nCopiedStrLen] = 0;
	}
}

int CMpdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMpdtRsp *pPktMpdtRsp = (STPacketMpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMpdtRsp->n4CurFileNo);
	}

	return -1;
}

int CMpdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMpdtRsp *pPktMpdtRsp = (STPacketMpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMpdtRsp->n4TotalFileCount);
	}

	return -1;
}

int CMpdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMpdtRsp *pPktMpdtRsp = (STPacketMpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMpdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CMpdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMpdtRsp *pPktMpdtRsp = (STPacketMpdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMpdtRsp->n4TotalPacketCount);
	}

	return -1;
}

void CMpdtPacket::setReqFileName(LPCTSTR i_szFileName)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		CT2A utf8FileName(i_szFileName, CP_UTF8);
		memset(pPktMpdtReq->szFileName, 0, MPDT_FILE_NAME_LEN);
		int nCopiedStrLen = strlen(utf8FileName.m_psz)>MPDT_FILE_NAME_LEN-1 ? MPDT_FILE_NAME_LEN-1 : strlen(utf8FileName.m_psz);
		memcpy(pPktMpdtReq->szFileName, utf8FileName.m_psz, nCopiedStrLen);
		pPktMpdtReq->szFileName[nCopiedStrLen] = 0;
	}
}

void CMpdtPacket::setReqCurPacketNo(int i_nCurPacketNo)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktMpdtReq->n4CurPacketNo = CMiscUtils::swap_uint32(i_nCurPacketNo);
	}
}

void CMpdtPacket::setReqTotalPacketCount(int i_nTotalPacketCount)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));

		pPktMpdtReq->n4TotalPacketCount = CMiscUtils::swap_uint32(i_nTotalPacketCount);
	}
}

void CMpdtPacket::setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen)
{
	if ( getPacketType() == PACKET_TYPE_REQ ) {
		if ( i_nDataLen > getDataSegSize(PACKET_TYPE_REQ) ) {
			return;
		}

		STPacketMpdtReq *pPktMpdtReq = (STPacketMpdtReq*)((char*)m_pBuf+sizeof(STPacketHeader));
		memcpy ( pPktMpdtReq->data, i_pDataBuf, i_nDataLen );

		STPacketHeader *pPktHdr = (STPacketHeader*)m_pBuf;
		pPktHdr->n2DataLen = CMiscUtils::swap_uint16((USHORT)((i_nDataLen+MPDT_MIN_DATA_SIZE) & 0xffff));
	}
}

int CMpdtPacket::getDataSegSize(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		return PKT_SIZE - sizeof(STPacketHeader) - MPDT_MIN_DATA_SIZE;
		break;

	case PACKET_TYPE_RSP:
		return PKT_SIZE - sizeof(STPacketHeader);
		break;

	default:
		return 0;
	}
}
