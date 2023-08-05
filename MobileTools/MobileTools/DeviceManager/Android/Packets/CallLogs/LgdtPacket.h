#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1DataType;
	USHORT n2Reserved;
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[1];
} STPacketLgdtRsp;

#pragma pack ()

class CLgdtPacket :
	public CPacketBase
{
public:
	CLgdtPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspDataType();
	int getRspCurPacketNo();
	int getRspTotalPacketCount();
	UCHAR* getRspDataBuf();
	int getRspDataLen();
};

