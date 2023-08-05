#pragma once
#include "packetbase.h"
#include "Global.h"

#define MPDT_ALBUM_NAME_LEN				32
#define MPDT_FILE_NAME_LEN				256
#define MPDT_MIN_DATA_SIZE				308
#define MPDT_MAX_DATA_LEN				(PKT_SIZE - sizeof(STPacketHeader) - MPDT_MIN_DATA_SIZE)

typedef enum {
	MUSIC_TYPE_NONE,
	MUSIC_TYPE_ALARM,
	MUSIC_TYPE_MUSIC,
	MUSIC_TYPE_NOTIFICATION,
	MUSIC_TYPE_PODCAST,
	MUSIC_TYPE_RINGTONE
}ENMusicType;

#pragma pack (1)

typedef struct {
	UCHAR n1Reserved1;
	UCHAR n1DataType;
	USHORT n2Reserved2;
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	UCHAR szAlbum[MPDT_ALBUM_NAME_LEN];
	UCHAR szFileName[MPDT_FILE_NAME_LEN];
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
	UCHAR data[MPDT_MAX_DATA_LEN]; // data segment size
} STPacketMpdtReq;

typedef struct {
	ULONG n4CurFileNo;
	ULONG n4TotalFileCount;
	ULONG n4CurPacketNo;
	ULONG n4TotalPacketCount;
} STPacketMpdtRsp;

#pragma pack ()

class CMpdtPacket :
	public CPacketBase
{
public:
	CMpdtPacket(ENPacketType i_enPacketType, int i_nDataSize);

	void setReqDataType(ENMusicType i_enMusicType);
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

