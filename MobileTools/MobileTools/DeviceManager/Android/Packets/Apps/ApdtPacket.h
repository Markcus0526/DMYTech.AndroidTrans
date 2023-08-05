#pragma once
#include "packetbase.h"
#include "Global.h"

#define APDT_FILE_NAME_LEN				256
#define APDT_MIN_DATA_SIZE				272
#define APDT_MAX_DATA_LEN				(PKT_SIZE - sizeof(STPacketHeader) - APDT_MIN_DATA_SIZE)

#pragma pack (1)

typedef struct {
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	UCHAR szFileName[APDT_FILE_NAME_LEN];
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[APDT_MAX_DATA_LEN]; // data segment size
} STPacketApdtReq;

typedef struct {
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
} STPacketApdtRsp;

#pragma pack ()

class CApdtPacket :
	public CPacketBase
{
public:
	CApdtPacket(ENPacketType i_enPacketType, int i_nDataSize);

	void setReqCurFileNo(int i_nCurFileNo);
	void setReqTotalFileCount(int i_nTotalFileCount);

	// fill the buffer with the file name as 'utf-8'
	void setReqFileName(LPCTSTR i_szFileName);

	void setReqCurPacketNo(int i_nCurPacketNo);
	void setReqTotalPacketCount(int i_nTotalPacketCount);
	void setReqDataBuf(UCHAR *i_pDataBuf, int i_nDataLen);

	int getRspCurFileNo();
	int getRspTotalFileCount();
	int getRspCurPacketNo();
	int getRspTotalPacketCount();

	static int getDataSegSize(ENPacketType i_enPacketType);
};

