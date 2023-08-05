#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Type;
	USHORT n2Padding;
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	UCHAR szAlbum[32];
	UCHAR szFileName[256];
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[1];
} STPacketMgdtRsp;

#pragma pack ()

class CMgdtPacket :
	public CPacketBase
{
public:
	CMgdtPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspType();
	int getRspCurFileNo();
	int getRspTotalFileCount();
	CString getRspAlbum();
	CString getRspFileName();
	int getRspCurPacketNo();
	int getRspTotalPacketCount();
	UCHAR* getRspDataBuf();
	int getRspDataLen();
};

