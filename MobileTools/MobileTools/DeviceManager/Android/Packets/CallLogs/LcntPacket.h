#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Count2;
	USHORT n2Count1;
} STPacketLcntRsp;

#pragma pack ()

class CLcntPacket :
	public CPacketBase
{
public:
	CLcntPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspCount();
};

