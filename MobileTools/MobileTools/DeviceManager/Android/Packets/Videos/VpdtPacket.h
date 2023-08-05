#pragma once
#include "packetbase.h"
#include "Global.h"

#define VPDT_ALBUM_NAME_LEN				32
#define VPDT_FILE_NAME_LEN				256
#define VPDT_MIN_DATA_SIZE				304
#define VPDT_MAX_DATA_LEN				(PKT_SIZE - sizeof(STPacketHeader) - VPDT_MIN_DATA_SIZE)

#pragma pack (1)

typedef struct {
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	UCHAR szAlbum[VPDT_ALBUM_NAME_LEN];
	UCHAR szFileName[VPDT_FILE_NAME_LEN];
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[VPDT_MAX_DATA_LEN]; // data segment size
} STPacketVpdtReq;

typedef struct {
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
} STPacketVpdtRsp;

#pragma pack ()

class CVpdtPacket :
	public CPacketBase
{
public:
	CVpdtPacket(ENPacketType i_enPacketType, int i_nDataSize);

	void setReqCurFileNo(int i_nCurFileNo);
	void setReqTotalFileCount(int i_nTotalFileCount);

	// fill the buffer with the album name and the file name as 'utf-8'
	void setReqAlbum(LPCTSTR i_szAlbum);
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

