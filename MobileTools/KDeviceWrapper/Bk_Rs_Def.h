#ifndef BK_RS_DEF
#define BK_RS_DEF

#define STR_APP					"Applications"
#define STR_CONTACT				"Contacts"
#define STR_SMS					"Messages"
#define STR_NOTES				"Notes"
#define STR_CAMERAROLL			"CameraRoll"
#define STR_CALENDAR			"Calendars"
#define STR_CALLHISTORY			"Call History"
#define STR_PLAYLIST			"Play list"
#define STR_VIDEO				"Video"
#define STR_MUSIC				"Music"
#define STR_VOICEMEMO			"Voice Memos"
#define STR_PHOTO				"Photo"

struct OTHERLIST_HEADER
{
	uint64 sizecontent;
	uint64 offset;
};

struct PHOTO_FILE_HEADER
{
	BYTE uuid[UUID_BYTE_SIZE];
	DWORD sizephoto;
	uint64 offset;
};

struct PHOTO_HEADER
{
	DWORD sizeheader;
	DWORD numphotos;
	PHOTO_FILE_HEADER photofiles[0];
};

#define TRACK_TYPE_LEN	8
#define MEDIA_TITLE_LEN	0x100
#define TRACK_PATH_LEN	0x30

struct TRACK_HEADER
{
	char type[TRACK_TYPE_LEN];
	char title[MEDIA_TITLE_LEN];
	char path[TRACK_PATH_LEN];
	__int64 sizetrack;
	__int64 offset;
};

struct MEDIA_HEADER
{
	DWORD sizeheader;
	DWORD numtrack;
	TRACK_HEADER trackdata[0];
};

struct VMFILE_HEADER
{
	char path[MEDIA_TITLE_LEN];
	__int64 sizetrack;
	__int64 offset;
};

enum DBFILE
{
	IDORGDB = 0,
	IDSHMDB,
	IDWALDB,
	NUMDBFILE
};

struct VOICEMEMO_HEADER
{
	DWORD sizeheader;
	__int64 offsetDBFiles;
	int szDBFiles[NUMDBFILE];
	DWORD numtrack;
	VMFILE_HEADER trackdata[0];
};

struct APP_INFO
{
	__int64 sizetrack;
	__int64 offset;
	char appName[MAX_FNAME];
};

struct APP_HEADER
{
	DWORD sizeheader;
	DWORD numApp;
	APP_INFO appInfos[0];
};

struct CAMERA_FILE_HEADER
{
	DWORD sizephoto;
	uint64 offset;
	char type[MAX_TYPE_STRING];
};

struct CAMERA_HEADER
{
	DWORD sizeheader;
	DWORD numfiles;
	CAMERA_FILE_HEADER camfiles[0];
};

// struct PLAYLIST_TRACK_DATA
// {
// 	char trackpath[TRACK_PATH_LEN];
// };

// struct PLAYLIST_DATA
// {
// 	char title[MEDIA_TITLE_LEN];
// 	DWORD numtrack;
// 	PLAYLIST_TRACK_DATA trackdata[0];
// };

// struct PLAYLIST_HEADER
// {
// 	DWORD sizeheader;
// 	DWORD numplaylists;
// 	uint64 offsetplaylists[0];
// };

struct IBD_HEADER	//Ios Backup Database header
{
	uint64 offsetOtherInfoHeader;
	uint64 offsetPhotoHeader;
	uint64 offsetMusicHeader;
	uint64 offsetVideoHeader;
	uint64 offsetVoiceMemoHeader;
	uint64 offsetAppHeader;
	uint64 offsetCameraHeader;
};

#endif