#pragma once
#include "packetbase.h"

#pragma pack (1)

typedef struct {
	UCHAR n1Ret;
	UCHAR n1Item;
	UCHAR n1Progress;
	UCHAR n1Reserved;
} STPacketClrdRsp;

#pragma pack ()

typedef enum {
	ERASE_ITEM_NONE,
	ERASE_ITEM_APPS,
	ERASE_ITEM_MUSIC_VIDEOS,
	ERASE_ITEM_PHOTOS,
	ERASE_ITEM_SYSTEM_DATA,
	ERASE_ITEM_OTHERS
} ENEraseItem;


class CClrdPacket :
	public CPacketBase
{
public:
	CClrdPacket(ENPacketType i_enPacketType);

	int getRspRetCode();
	ENEraseItem getRspItem();
	int getRspProgress();
};

