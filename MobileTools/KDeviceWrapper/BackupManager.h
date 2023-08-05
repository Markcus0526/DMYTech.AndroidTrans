/*
 * File Name	: BackupManager.h
 *
 * Description	:
 *
 * Author		: Kim HM
 *
 * Date			: 2013.07.03
*/

#pragma once

/*
#define BACKUP_CONTACT		0x000000001
#define BACKUP_SMS			0x000000010
#define BACKUP_NOTES		0x000000100
#define BACKUP_CALENDAR		0x000001000
#define BACKUP_CALLHIS		0x000010000
#define BACKUP_PLAYLIST		0x000100000
#define BACKUP_VIDEO		0x001000000
#define BACKUP_MUSIC		0x010000000
#define BACKUP_PHOTO		0x100000000
*/

#include "MobileDeviceWrapper.h"
#include "plist/plist.h"
#include "AppData.h"
#include "ContactsData.h"
#include "SMSData.h"
#include "NotesData.h"
#include "CalendarData.h"
#include "CallHistoryData.h"
#include "PlayListData.h"
#include "VideoData.h"
#include "MusicData.h"
#include "CameraData.h"
#include "PhotoData.h"
#include "CameraData.h"
#include "Bk_Rs_Def.h"

class __declspec(dllexport) CBackupManager
{
public:
	/************************************************************************/
	/*						Constructor & Destructor						*/
	/************************************************************************/
	CBackupManager();
	~CBackupManager();
	/************************************************************************/
	/************************************************************************/



	/************************************************************************/
	/*						Setter Getter Functions							*/
	/************************************************************************/
	void					SetContacts() { m_bContact = true; }
	void					SetContacts(ContactsData *pData);
	ContactsData*			GetContacts();
	const ContactsData*		GetContacts() const;

	void					SetSMS() { m_bSmsData = true; }
	void					SetSMS(SMSData *pData);
	SMSData*				GetSMS();
	const SMSData*			GetSMS() const;

	void					SetNotes() { m_bNotesData = true; }
	void					SetNotes(NotesData *pData);
	NotesData*				GetNotes();
	const NotesData*		GetNotes() const;

	void					SetCalendar() { m_bCalenData = true; }
	void					SetCalendar(CalendarData *pData);
	CalendarData*			GetCalendar();
	const CalendarData*		GetCalendar() const;

	void					SetCallHis() { m_bCallHisData = true; }
	void					SetCallHis(CallHistoryData *pData);
	CallHistoryData*		GetCallHis();
	const CallHistoryData*	GetCallHis() const;

	void					SetPlayList();
	void					SetPlayList(PlayListData *pData);
	PlayListData*			GetPlayList();
	const PlayListData*		GetPlayList() const;

	void					SetVideo() { m_bVideoData = true; }
	void					SetVideo(VideoData *pData);
	VideoData*				GetVideo();
	const VideoData*		GetVideo() const;

	void					SetMusic() { m_bMusicData = true; }
	void					SetMusic(MusicData *pData);
	MusicData*				GetMusic();
	const MusicData*		GetMusic() const;

	void					SetApp() { m_bAppData = true; }
	void					SetApp(AppData *pData);
	AppData*				GetApp();
	const AppData*			GetApp() const;

	void					SetVoiceMemo() { m_bVoiceMemoData = true; }
	void					SetVoiceMemo(VoiceMemoData *pData);

	void					SetPhoto() { m_bPhotoData = true; }
	void					SetPhoto(PhotoData *pData);
	PhotoData*				GetPhoto();
	const PhotoData*		GetPhoto() const;

	void					SetCamera() { m_bCameraData = true; }
	void					SetCamera(CameraData *pData);
	CameraData*				GetCamera();
	const CameraData*		GetCamera() const;

	void					StartBackup();

	/************************************************************************/
	/************************************************************************/
	/************************************************************************/

	int						EncodeOther(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);
	int						EncodePhoto(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);
	int						EncodeMusic(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);
	int						EncodeVideo(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);
	int						EncodeVoiceMemo(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);
	int						EncodeApp(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);
	int						EncodeCamera(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader);

	int						Encode(CMobileDeviceWrapper *pWrapper, FILE *fp);
	plist_t					contacts_plist();
	plist_t					sms_plist();
	plist_t					notes_plist();
	plist_t					calendar_plist();
	plist_t					callhis_plist();
	plist_t					playlist_plist();
	plist_t					xml_video();
	plist_t					xml_music();
	plist_t					photo_plist();

	bool					Decode(plist_t data);

	int						getSize(CMobileDeviceWrapper *pWrapper);
	int						contacts_size();
	int						sms_size();
	int						notes_size();
	int						calendar_size();
	int						callhis_size();
	int						playlist_size();
	int						video_size();
	int						music_size();
	int						photo_size();

	int						Save(const char* filePath, CMobileDeviceWrapper *pWrapper);

private:
	ContactsData			*m_pContactsData;
	SMSData					*m_pSmsData;
	NotesData				*m_pNotesData;
	CalendarData			*m_pCalenData;
	CallHistoryData			*m_pCallHisData;
	PlayListData			*m_pPlayListData;
	VideoData				*m_pVideoData;
	MusicData				*m_pMusicData;
	AppData					*m_pAppData;
	VoiceMemoData			*m_pVoiceMemoData;
	PhotoData				*m_pPhotoData;
	CameraData				*m_pCameraData;

	bool					m_bContact;
	bool					m_bSmsData;
	bool					m_bNotesData;
	bool					m_bCalenData;
	bool					m_bCallHisData;
	bool					m_bPlayListData;
	bool					m_bVideoData;
	bool					m_bMusicData;
	bool					m_bAppData;
	bool					m_bVoiceMemoData;
	bool					m_bPhotoData;
	bool					m_bCameraData;
};
