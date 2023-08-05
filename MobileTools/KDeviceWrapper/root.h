#ifndef _WRAPPER_ROOT_HEADER_
#define _WRAPPER_ROOT_HEADER_

#include "CommonData.h"
#include "ErrCodeTable.h"
#include "CommonFunctions.h"
#pragma once
class am_device_notification_callback_info;
class am_device_notification;
class __CFString;
class __CFAllocator;
class __CFDictionary;
class __CFBoolean;
struct sqlite3;
struct sqlite3_stmt;
typedef __CFString* __CFStringRef;

//typedefs
typedef unsigned __int64	uint64;

//defines

#define MAX_STR 0x2000
#define MAX_FNAME 1024
#define MAX_WFNAME 1024 * 3
#define MAX_TIMELEN 64
#define MAX_STRING_BUF	50

#define MAX_TYPE_STRING	8

#define SQLITE_OK	0
#define SQLITE_ROW	100
#define SQLITE_DONE	101

#define BKRST_NONE			0x00000000
#define BKRST_CONTACT		0x00000001
#define BKRST_SMS			0x00000002
#define BKRST_NOTES			0x00000004
#define BKRST_CALENDAR		0x00000008
#define BKRST_CALLHIS		0x00000010
#define BKRST_PLAYLIST		0x00000020
#define BKRST_VIDEO			0x00000040
#define BKRST_MUSIC			0x00000080
#define BKRST_PHOTO			0x00000100
#define BKRST_VOICEMEMO		0x00000200
#define BKRST_APP			0x00000400
#define BKRST_CAMERA		0x00000800

#define BKRST_ALL			(BKRST_CONTACT|BKRST_SMS|BKRST_NOTES|BKRST_CALENDAR|BKRST_CALLHIS|BKRST_PLAYLIST|BKRST_VIDEO|BKRST_MUSIC|BKRST_PHOTO)

#define BKRST_MEDIA			(BKRST_VIDEO|BKRST_MUSIC|BKRST_PLAYLIST)

#define MAX_DEVICE_NUM		16

#define STATE_NORMAL	0
#define STATE_REFRESH	1
#define STATE_PLAY		2
#define STATE_EXPORT	3

#define MAX_DEVICEID_LEN	128

typedef struct _tag_backup_count
{
	char		*filepath;
	SYSTEMTIME	timestamp;

	bool		cam;
	int			cam_count;

	bool		app;
	int			app_count;

	bool		music;
	int			music_count;

	bool		video;
	int			video_count;

	bool		voicememo;
	int			voicememo_count;
	
	bool		photo;
	int			photo_lib_count;

	bool		contact;
	int			contact_count;

	bool		sms;
	int			sms_count;

	bool		note;
	int			note_count;

	bool		calendar;
	int			calendar_count;

	bool		callhis;
	int			callhis_count;

	bool		playlist;
	int			playlist_count;
}BackupInfo, BACKUPINFO;

extern ErrCode	g_ErrCodes[ERRCODE_MAX];

#define TIMESTAMP_KEY			"Create Time Info"
#define CONTACT_INFO_KEY		"Contacts Info"
#define SMS_INFO_KEY			"SMS Info"
#define NOTES_INFO_KEY			"Notes Info"
#define CAMERAROLL_INFO_KEY		"Camera roll Info"
#define CALENDAR_INFO_KEY		"Calendar Info"
#define CALLHISTORY_INFO_KEY	"Call History Info"
#define PLAYLIST_INFO_KEY		"Play list Info"
#define VIDEO_INFO_KEY			"Video Info"
#define MUSIC_INFO_KEY			"Music Info"
#define PHOTO_INFO_KEY			"Photo Info"
#define PHOTO_BUF_KEY			"Photo Buf List"


#define MAX_RECV_TRY_NUM	30


/*
#include "plist\Dictionary.h"
#include "plist\String.h"
#include "plist\Data.h"
#include "plist\Date.h"
#include "plist\Array.h"

*/


#endif /*_WRAPPER_ROOT_HEADER_*/