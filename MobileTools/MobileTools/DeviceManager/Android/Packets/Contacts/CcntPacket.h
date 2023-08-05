#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Count2;
	USHORT n2Count1;
} STPacketCcntRsp;

#pragma pack ()

class CCcntPacket :
	public CPacketBase
{
public:
	CCcntPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspCount();
};

