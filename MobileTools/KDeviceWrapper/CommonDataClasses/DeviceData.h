#ifndef _DEVICE_DATA_HEADER_
#define _DEVICE_DATA_HEADER_

class ContactsData;
class NotesData;
class CalendarData;
class SMSData;	
class CallHistoryData;
class MusicData;
class VideoData;
class VoiceMemoData;
class PhotoData;
class PlayListData;
class CameraData;

class DeviceData
{
public:
	DeviceData(void);
	~DeviceData(void);

public:
	ContactsData	*contacts;
	NotesData		*notes;
	CalendarData	*calendar;
	SMSData			*sms;
	CallHistoryData	*callhis;
	MusicData		*musics;
	VideoData		*videos;
	VoiceMemoData	*voicememos;
	PhotoData		*photos;
	CameraData		*cameras;
	PlayListData	*playlists;
};

#endif /*_DEVICE_DATA_HEADER_*/

