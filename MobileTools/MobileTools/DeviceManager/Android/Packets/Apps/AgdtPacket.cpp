#include "StdAfx.h"
#include "AgdtPacket.h"

#include "MiscUtils.h"


CAgdtPacket::CAgdtPacket(ENPacketType i_enPacketType)
{
	switch ( i_enPacketType ) {
	case PACKET_TYPE_REQ:
		m_nBufLen = sizeof(STPacketHeader);
		break;

	case PACKET_TYPE_RSP:
		m_nBufLen = sizeof(STPacketHeader) + sizeof(STPacketAgdtRsp);
		break;
	}

	if ( m_nBufLen > 0 ) {
		m_pBuf = GlobalAlloc(GPTR, m_nBufLen);
		STPacketHeader *pktHeader = (STPacketHeader*) m_pBuf;
		pktHeader->n1PacketType = i_enPacketType & 0x00ff;
		pktHeader->n1Cmd = CMD_AGDT & 0xff;
	}
}

int CAgdtPacket::getRspRetCode()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktAgdtRsp->n1Ret;
	}

	return -1;
}

int CAgdtPacket::getRspCurFileNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktAgdtRsp->n4CurFileNo);
	}

	return -1;
}

int CAgdtPacket::getRspTotalFileCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktAgdtRsp->n4TotalFileCount);
	}

	return -1;
}

CString CAgdtPacket::getRspFileName()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		CStringW szFileNameW = CA2W((char*)pPktAgdtRsp->szFileName, CP_UTF8);
		CString szFileName = CW2T(szFileNameW);

		return szFileName;
	}

	return _T("");
}

int CAgdtPacket::getRspCurPacketNo()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktAgdtRsp->n4CurPacketNo);
	}

	return -1;
}

int CAgdtPacket::getRspTotalPacketCount()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return CMiscUtils::swap_uint32(pPktAgdtRsp->n4TotalPacketCount);
	}

	return -1;
}

UCHAR* CAgdtPacket::getRspDataBuf()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return pPktAgdtRsp->data;
	}

	return NULL;
}

int CAgdtPacket::getRspDataLen()
{
	if ( getPacketType() == PACKET_TYPE_RSP ) {
		STPacketAgdtRsp *pPktAgdtRsp = (STPacketAgdtRsp*)((char*)m_pBuf+sizeof(STPacketHeader));

		return (getBufferLen()-sizeof(STPacketHeader)-sizeof(STPacketAgdtRsp)+sizeof(pPktAgdtRsp->data));
	}

	return -1;
}
