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
} STPacketCgdtRsp;

#pragma pack ()

class CCgdtPacket :
	public CPacketBase
{
public:
	CCgdtPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspDataType();
	int getRspCurPacketNo();
	int getRspTotalPacketCount();
	UCHAR* getRspDataBuf();
	int getRspDataLen();
};

