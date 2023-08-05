#pragma once
#include "packetbase.h"
#include "Global.h"

#define SPDT_MIN_DATA_SIZE				12
#define SPDT_DATA_TYPE_XML				1
#define SPDT_MAX_DATA_LEN				(PKT_SIZE - sizeof(STPacketHeader) - SPDT_MIN_DATA_SIZE)

#pragma pack (1)

typedef struct {
	UCHAR n1Reserved1;
	UCHAR n1DataType;
	USHORT n2Reserved2;
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[SPDT_MAX_DATA_LEN]; // data segment size
} STPacketSpdtReq;

typedef struct {
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
} STPacketSpdtRsp;

#pragma pack ()

class CSpdtPacket :
	public CPacketBase
{
public:
	CSpdtPacket(ENPacketType i_enPacketType, int i_nDataSize);

	void setReqDataType(int i_nDataType);
	void setReqCurPacketNo(int i_nCurPacketNo);
	void setReqTotalPacketCount(int i_nTotalPacketCount);
	void setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen);

	int getRspCurPacketNo();
	int getRspTotalPacketCount();

	static int getDataSegSize(ENPacketType i_enPacketType);
};

