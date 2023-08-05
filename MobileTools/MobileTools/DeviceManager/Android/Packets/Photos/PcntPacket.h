#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Count2;
	USHORT n2Count1;
} STPacketPcntRsp;

#pragma pack ()

class CPcntPacket :
	public CPacketBase
{
public:
	CPcntPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspCount();
};

