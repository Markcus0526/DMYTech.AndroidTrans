#include "StdAfx.h"
#include "MgdtPacket.h"

#include "MiscUtils.h"


CMgdtPacket::CMgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketMgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_MGDT & 0xff;
	}
}

int CMgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktMgdtRsp->n1Ret;
	}

	return -1;
}

int CMgdtPacket::getRspType()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktMgdtRsp->n1Type;
	}

	return -1;
}

int CMgdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMgdtRsp->n4CurFileNo);
	}

	return -1;
}

int CMgdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMgdtRsp->n4TotalFileCount);
	}

	return -1;
}

CString CMgdtPacket::getRspAlbum()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		// http://stackoverflow.com/questions/2294306/byte-array-to-utf8-cstring
		CStringW szAlbumW = CA2W((char*)pPktMgdtRsp->szAlbum, CP_UTF8);
		CString szAlbum = CW2T(szAlbumW);

		return szAlbum;
	}

	return _T("");
}

CString CMgdtPacket::getRspFileName()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		CStringW szFileNameW = CA2W((char*)pPktMgdtRsp->szFileName, CP_UTF8);
		CString szFileName = CW2T(szFileNameW);

		return szFileName;
	}

	return _T("");
}

int CMgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CMgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktMgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CMgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktMgdtRsp->data;
	}

	return NULL;
}

int CMgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketMgdtRsp *pPktMgdtRsp = (STPacketMgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketMgdtRsp)+sizeof(pPktMgdtRsp->data));
	}

	return -1;
}
