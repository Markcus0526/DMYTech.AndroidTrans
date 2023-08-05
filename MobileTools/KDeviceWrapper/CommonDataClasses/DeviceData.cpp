#include "StdAfx.h"
#include "DeviceData.h"
#include "root.h"

#include "ContactsData.h"
#include "NotesData.h"
#include "CalendarData.h"
#include "SMSData.h"
#include "CallHistoryData.h"
#include "MusicData.h"
#include "VideoData.h"
#include "PhotoData.h"
#include "CameraData.h"
#include "PlayListData.h"

DeviceData::DeviceData(void)
{
	contacts = NULL;
	notes = NULL;
	calendar = NULL;
	sms = NULL;
	callhis = NULL;
	musics = NULL;
	videos = NULL;
	voicememos = NULL;
	photos = NULL;
	cameras = NULL;
	playlists = NULL;
}


DeviceData::~DeviceData(void)
{
	SAFE_DELETE(contacts);
	SAFE_DELETE(notes);
	SAFE_DELETE(calendar);
	SAFE_DELETE(sms);
	SAFE_DELETE(callhis);
	SAFE_DELETE(musics);
	SAFE_DELETE(videos);
	SAFE_DELETE(voicememos);
	SAFE_DELETE(photos);
	SAFE_DELETE(playlists);
}
