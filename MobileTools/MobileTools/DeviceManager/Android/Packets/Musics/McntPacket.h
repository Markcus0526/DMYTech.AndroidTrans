#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Count2;
	USHORT n2Count1;
} STPacketMcntRsp;

#pragma pack ()

class CMcntPacket :
	public CPacketBase
{
public:
	CMcntPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	int getRspCount();
};

