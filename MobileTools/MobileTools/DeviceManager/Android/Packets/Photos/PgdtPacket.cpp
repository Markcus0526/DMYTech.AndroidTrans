#include "StdAfx.h"
#include "PgdtPacket.h"

#include "MiscUtils.h"


CPgdtPacket::CPgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketPgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_PGDT & 0xff;
	}
}

int CPgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktPgdtRsp->n1Ret;
	}

	return -1;
}

int CPgdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPgdtRsp->n4CurFileNo);
	}

	return -1;
}

int CPgdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPgdtRsp->n4TotalFileCount);
	}

	return -1;
}

CString CPgdtPacket::getRspCategory()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		CStringW szCategoryW = CA2W((char*)pPktPgdtRsp->szCategory, CP_UTF8);
		CString szCategory = CW2T(szCategoryW);

		return szCategory;
	}

	return _T("");
}

CString CPgdtPacket::getRspFileName()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		CStringW szFileNameW = CA2W((char*)pPktPgdtRsp->szFileName, CP_UTF8);
		CString szFileName = CW2T(szFileNameW);

		return szFileName;
	}

	return _T("");
}

int CPgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CPgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktPgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CPgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktPgdtRsp->data;
	}

	return NULL;
}

int CPgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketPgdtRsp *pPktPgdtRsp = (STPacketPgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketPgdtRsp)+sizeof(pPktPgdtRsp->data));
	}

	return -1;
}

