#include "StdAfx.h"
#include "VgdtPacket.h"

#include "MiscUtils.h"


CVgdtPacket::CVgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketVgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_VGDT & 0xff;
	}
}


int CVgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktVgdtRsp->n1Ret;
	}

	return -1;
}

int CVgdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVgdtRsp->n4CurFileNo);
	}

	return -1;
}

int CVgdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVgdtRsp->n4TotalFileCount);
	}

	return -1;
}

CString CVgdtPacket::getRspAlbum()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		CStringW szAlbumW = CA2W((char*)pPktVgdtRsp->szAlbum, CP_UTF8);
		CString szAlbum = CW2T(szAlbumW);

		return szAlbum;
	}

	return _T("");
}

CString CVgdtPacket::getRspFileName()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		CStringW szFileNameW = CA2W((char*)pPktVgdtRsp->szFileName, CP_UTF8);
		CString szFileName = CW2T(szFileNameW);

		return szFileName;
	}

	return _T("");
}

int CVgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CVgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktVgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CVgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktVgdtRsp->data;
	}

	return NULL;
}

int CVgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketVgdtRsp *pPktVgdtRsp = (STPacketVgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketVgdtRsp)+sizeof(pPktVgdtRsp->data));
	}

	return -1;
}

