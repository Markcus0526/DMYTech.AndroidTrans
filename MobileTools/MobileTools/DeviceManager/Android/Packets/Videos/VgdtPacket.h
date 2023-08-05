#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Padding1;
	USHORT n2Padding2;
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	UCHAR szAlbum[32];
	UCHAR szFileName[256];
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[1];
} STPacketVgdtRsp;

#pragma pack ()

class CVgdtPacket :
	public CPacketBase
{
public:
	CVgdtPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspCurFileNo();
	int getRspTotalFileCount();
	CString getRspAlbum();
	CString getRspFileName();
	int getRspCurPacketNo();
	int getRspTotalPacketCount();
	UCHAR* getRspDataBuf();
	int getRspDataLen();
};

