/*
 * File name : RestoreManager.h
 * 
 * Description :
 * 
 * Author : KimHM
 *
 * Date : 2013.07.06
*/

#pragma once

#include "MobileDeviceWrapper.h"
#include "plist/plist.h"
#include "ContactsData.h"
#include "SMSData.h"
#include "NotesData.h"
#include "CalendarData.h"
#include "CallHistoryData.h"
#include "PlayListData.h"
#include "VideoData.h"
#include "MusicData.h"
#include "PhotoData.h"
#include "AppData.h"

using namespace std;

class __declspec(dllexport) CRestoreManager
{
public:
	CRestoreManager(CMobileDeviceWrapper *pWrapper);
	~CRestoreManager();

	/************************************************************************/
	/*						Setter Getter Functions							*/
	/************************************************************************/
	void					SetAppDatas(AppData *pData);
	AppData*				GetAppDatas();
	const AppData*			GetAppDatas() const;

	void					SetContacts(ContactsData *pData);
	ContactsData*			GetContacts();
	const ContactsData*		GetContacts() const;

	void					SetSMS(SMSData *pData);
	SMSData*				GetSMS();
	const SMSData*			GetSMS() const;

	void					SetNotes(NotesData *pData);
	NotesData*				GetNotes();
	const NotesData*		GetNotes() const;

	void					SetCalendar(CalendarData *pData);
	CalendarData*			GetCalendar();
	const CalendarData*		GetCalendar() const;

	void					SetCallHis(CallHistoryData *pData);
	CallHistoryData*		GetCallHis();
	const CallHistoryData*	GetCallHis() const;

	void					SetPlayList(PlayListData *pData);
	PlayListData*			GetPlayList();
	const PlayListData*		GetPlayList() const;

	void					SetVideo(VideoData *pData);
	VideoData*				GetVideo();
	const VideoData*		GetVideo() const;

	void					SetMusic(MusicData *pData);
	MusicData*				GetMusic();
	const MusicData*		GetMusic() const;

	void					SetPhoto(PhotoData *pData);
	PhotoData*				GetPhoto();
	const PhotoData*		GetPhoto() const;



	void					SetTime(const SYSTEMTIME& inTime);
	SYSTEMTIME&				GetTime();
	const SYSTEMTIME&		GetTime() const;
	/************************************************************************/
	/************************************************************************/
	/************************************************************************/

	int						ReadBackupInfo(FILE *fp, CMobileDeviceWrapper *pWrapper, BackupInfo& outBackupInfo);
	int						ReadVideoData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader);
	int						ReadMusicData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader);
	int						ReadVoiceMemoData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader);
	int						ReadAppData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader);
	int						ReadCameraData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader);
	int						ReadPhotoData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader);
	bool					ReadOtherInfo(plist_t rootNode, __int64 restore_flag, CMobileDeviceWrapper *pWrapper);
	FILE*					Decode(int inIndex, __int64 restore_flag, CMobileDeviceWrapper *pWrapper);
	int						DecodeMain(FILE *fp, __int64 flag, CMobileDeviceWrapper *pWrapper);

	int						RestoreApps(CMobileDeviceWrapper *pWrapper, int nSelectedIndex);
	int						RestoreVoiceMemo(CMobileDeviceWrapper *pDevice, int nSelectedIndex);
	int						RestoreCameraFiles(CMobileDeviceWrapper *pDevice, int nSelectedIndex);

	void					PushBackupInfo(BackupInfo inInfo);
	int						AddBackupInfo(char *filePath, CMobileDeviceWrapper *pWrapper);

	bool					InsertBackupInfo(int inIndex, BackupInfo inInfo);
	bool					RemoveBackupInfo(int inIndex);
	void					RemoveAllInfos();
	BackupInfo&				GetInfoAtIndex(int inIndex);
	const BackupInfo&		GetInfoAtIndex(int inIndex) const;
	int						GetCount() const;
	bool					IsEmpty() const;

	int						Plist2BackupInfo(FILE *fp, BackupInfo& outBackupInfo, CMobileDeviceWrapper *pWrapper);

public:
	MEDIA_HEADER			*m_pMusicHeader;
	MEDIA_HEADER			*m_pVideoHeader;
	PlayListData			*m_pPlayListData;
	VOICEMEMO_HEADER		*m_pVoiceMemoHeader;
	APP_HEADER				*m_pAppHeader;
	CAMERA_HEADER			*m_pCamHeader;
private:

	vector<BackupInfo>		m_arrBackupInfo;

	SYSTEMTIME				m_systime;
	ContactsData			*m_pContactsData;
	SMSData					*m_pSmsData;
	NotesData				*m_pNotesData;
	CalendarData			*m_pCalenData;
	CallHistoryData			*m_pCallHisData;
	VideoData				*m_pVideoData;
	MusicData				*m_pMusicData;
	PhotoData				*m_pPhotoData;
	AppData					*m_pAppData;
	CameraData				*m_pCameraData;

	CMobileDeviceWrapper	*m_pWrapper;
};
