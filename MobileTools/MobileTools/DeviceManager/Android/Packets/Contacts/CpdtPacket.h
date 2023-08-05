#pragma once
#include "packetbase.h"
#include "Global.h"

#define CPDT_MIN_DATA_SIZE				12
#define CPDT_DATA_TYPE_VCF				1
#define CPDT_MAX_DATA_LEN				(PKT_SIZE - sizeof(STPacketHeader) - CPDT_MIN_DATA_SIZE)

#pragma pack (1)

typedef struct {
	UCHAR n1Reserved1;
	UCHAR n1DataType;
	USHORT n2Reserved2;
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[CPDT_MAX_DATA_LEN]; // data segment size
} STPacketCpdtReq;

typedef struct {
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
} STPacketCpdtRsp;

#pragma pack ()

class CCpdtPacket :
	public CPacketBase
{
public:
	CCpdtPacket(ENPacketType i_enPacketType, int i_nDataSize);

	void setReqDataType(int i_nDataType);
	void setReqCurPacketNo(int i_nCurPacketNo);
	void setReqTotalPacketCount(int i_nTotalPacketCount);
	void setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen);

	int getRspCurPacketNo();
	int getRspTotalPacketCount();

	static int getDataSegSize(ENPacketType i_enPacketType);
};

