/*
 * File Name	: BackupManager.cpp
 *
 * Description	:
 *
 * Author		: Kim HM
 *
 * Date			: 2013.07.03
*/

#include "stdafx.h"
#include "BackupManager.h"
#include "CommonFunctions.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define DEVPHOTO_MAX_LEN		100

CBackupManager::CBackupManager()
{
	m_pContactsData = NULL;
	m_pSmsData = NULL;
	m_pNotesData = NULL;
	m_pCalenData = NULL;
	m_pCallHisData = NULL;
	m_pPlayListData = NULL;
	m_pVideoData = NULL;
	m_pMusicData = NULL;
	m_pPhotoData = NULL;
	m_pVoiceMemoData = NULL;
	m_pAppData = NULL;

	m_bContact = false;
	m_bSmsData = false;
	m_bNotesData = false;
	m_bCalenData = false;
	m_bCallHisData = false;
	m_bPlayListData = false;
	m_bVideoData = false;
	m_bMusicData = false;
	m_bVoiceMemoData = false;
	m_bPhotoData = false;
	m_bCameraData = false;
	m_bAppData = false;
}

CBackupManager::~CBackupManager()
{
/*	SAFE_DELETE(m_pContactsData);
	SAFE_DELETE(m_pSmsData);
	SAFE_DELETE(m_pNotesData);
	SAFE_DELETE(m_pCalenData);
	SAFE_DELETE(m_pCallHisData);
	SAFE_DELETE(m_pPlayListData);
	SAFE_DELETE(m_pVideoData);
	SAFE_DELETE(m_pMusicData);
	SAFE_DELETE(m_pPhotoData);	*/
}

void CBackupManager::SetContacts(ContactsData *pData)
{
	m_pContactsData = pData;
}

ContactsData* CBackupManager::GetContacts()
{
	return m_pContactsData;
}

const ContactsData* CBackupManager::GetContacts() const
{
	return m_pContactsData;
}

void CBackupManager::SetSMS(SMSData *pData)
{
	m_pSmsData = pData;
}

SMSData* CBackupManager::GetSMS()
{
	return m_pSmsData;
}

const SMSData* CBackupManager::GetSMS() const
{
	return m_pSmsData;
}

void CBackupManager::SetNotes(NotesData *pData)
{
	m_pNotesData = pData;
}

NotesData* CBackupManager::GetNotes()
{
	return m_pNotesData;
}

const NotesData* CBackupManager::GetNotes() const
{
	return m_pNotesData;
}

void CBackupManager::SetCalendar(CalendarData *pData)
{
	m_pCalenData = pData;
}

CalendarData* CBackupManager::GetCalendar()
{
	return m_pCalenData;
}

const CalendarData* CBackupManager::GetCalendar() const
{
	return m_pCalenData;
}

void CBackupManager::SetCallHis(CallHistoryData *pData)
{
	m_pCallHisData = pData;
}

CallHistoryData* CBackupManager::GetCallHis()
{
	return m_pCallHisData;
}

const CallHistoryData* CBackupManager::GetCallHis() const
{
	return m_pCallHisData;
}

void CBackupManager::SetPlayList()
{
	m_bPlayListData = true;
}

void CBackupManager::SetPlayList(PlayListData *pData)
{
	m_pPlayListData = pData;
}

PlayListData* CBackupManager::GetPlayList()
{
	return m_pPlayListData;
}

const PlayListData* CBackupManager::GetPlayList() const
{
	return m_pPlayListData;
}

void CBackupManager::SetVoiceMemo(VoiceMemoData *pData)
{
	m_pVoiceMemoData = pData;
}


void CBackupManager::StartBackup()
{
	m_bContact = false;
	m_bSmsData = false;
	m_bNotesData = false;
	m_bCalenData = false;
	m_bCallHisData = false;
	m_bPlayListData = false;
	m_bVideoData = false;
	m_bMusicData = false;
	m_bPhotoData = false;
	m_bVoiceMemoData = false;
	m_bAppData = false;
	m_bCameraData = false;
}

void CBackupManager::SetVideo(VideoData *pData)
{
	m_pVideoData = pData;
}

VideoData* CBackupManager::GetVideo()
{
	return m_pVideoData;
}

const VideoData* CBackupManager::GetVideo() const
{
	return m_pVideoData;
}

void CBackupManager::SetMusic(MusicData *pData)
{
	m_pMusicData = pData;
}

MusicData* CBackupManager::GetMusic()
{
	return m_pMusicData;
}

const MusicData* CBackupManager::GetMusic() const
{
	return m_pMusicData;
}


void	CBackupManager::SetApp(AppData *pData)
{  
	m_pAppData = pData;
}

AppData* CBackupManager::GetApp()
{
	return m_pAppData;
}

const AppData* CBackupManager::GetApp() const
{
	return m_pAppData;
}

void CBackupManager::SetPhoto(PhotoData *pData)
{
	m_pPhotoData = pData;
}

PhotoData* CBackupManager::GetPhoto()
{
	return m_pPhotoData;
}

const PhotoData* CBackupManager::GetPhoto() const
{
	return m_pPhotoData;
}

void CBackupManager::SetCamera(CameraData *pData)
{
	m_pCameraData = pData;
}

CameraData* CBackupManager::GetCamera()
{
	return m_pCameraData;
}

const CameraData* CBackupManager::GetCamera() const
{
	return m_pCameraData;
}

void plist_to_file1(plist_t plist, char *pPath)
{
	char *pBin = NULL;
	uint32_t nLength = 0;
	plist_to_xml(plist, &pBin, &nLength);
	if ( !pBin )
		return;

	FILE *fp = utf8_fopen(pPath, "wb");
	if ( fp )
	{
		fwrite(pBin, nLength, 1, fp);
		SAFE_FCLOSE(fp);
	}

	SAFE_FREE(pBin);
}

int CBackupManager::EncodeOther(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int nRet = ERR_OK;
	plist_t rootNode = NULL, childNode = NULL;

	rootNode = plist_new_dict();


	childNode = GetPlistFromTime(getCurTime());
	if (childNode)
		plist_dict_insert_item(rootNode, TIMESTAMP_KEY, childNode);

	//childNode = contacts_plist();
	//if (childNode)
	//	plist_dict_insert_item(rootNode, CONTACT_INFO_KEY, childNode);

	if ( m_bPlayListData )
	{
		pMobile->PrintStatusString("Backing up playlists...");
		if ( !(nRet = pMobile->LoadMediaData()) )
		{
			childNode = pMobile->playlists->GetPlist();
			plist_dict_insert_item(rootNode, PLAYLIST_INFO_KEY, childNode);
		}
		else
		{
			//plist_safe_free(rootNode);
			//return nRet;
		}
	}

	if ( m_bPhotoData )
	{
		if ( !(nRet = pMobile->LoadPhotoData(), nRet) )
		{
			childNode = pMobile->photos->getPlist();
			plist_dict_insert_item(rootNode, PHOTO_INFO_KEY, childNode);
		}
		else
		{
			//plist_safe_free(rootNode);
			//return nRet;
		}		
	}

	if ( m_bContact )
	{
		pMobile->PrintStatusString("Backing up contacts...");
		AGAIN_RUN_INVALID_SOCKET(pMobile->LoadContactsData());

		if ( nRet == ERR_OK )
		{
			childNode = pMobile->contacts->GetPlist(1);
			plist_dict_insert_item(rootNode, CONTACT_INFO_KEY, childNode);
		}
		else
		{
			//plist_safe_free(rootNode);
			//return nRet;
		}
	}
	
	//childNode = notes_plist();
	//if (childNode)
	//	plist_dict_insert_item(rootNode, NOTES_INFO_KEY, childNode);
	if ( m_bNotesData )
	{
		pMobile->PrintStatusString("Backing up notes...");
		AGAIN_RUN_INVALID_SOCKET(pMobile->LoadNotesData());
		if ( nRet == ERR_OK )
		{
			childNode = pMobile->notes->GetPlist();
			plist_dict_insert_item(rootNode, NOTES_INFO_KEY, childNode);
		}
		else
		{
			//plist_safe_free(rootNode);
			//return nRet;
		}
	}

	//childNode = calendar_plist();
	//if (childNode)
	//	plist_dict_insert_item(rootNode, CALENDAR_INFO_KEY, childNode);
	if ( m_bCalenData )
	{
		pMobile->PrintStatusString("Backing up calendars...");
		AGAIN_RUN_INVALID_SOCKET(pMobile->LoadCalendarData());
		if ( nRet == ERR_OK )
		{
			childNode = pMobile->calendar->GetPlist();
			plist_dict_insert_item(rootNode, CALENDAR_INFO_KEY, childNode);
		}
		else
		{
			//plist_safe_free(rootNode);
			//return nRet;
		}
	}

	
	char *pData = NULL;
	uint32_t length = 0;

	plist_to_bin(rootNode, &pData, &length);
	plist_safe_free(rootNode);

	//if ( length > 0 )
	{
		OTHERLIST_HEADER otherInfo;
		otherInfo.sizecontent = length;
		otherInfo.offset = _ftelli64(fp);

		COND_RETURN( fwrite(pData, 1, length, fp) < length, ERR_LOW_DISKSPACE );

		*offsetHeader = _ftelli64(fp);

		COND_RETURN( fwrite(&otherInfo, 1, sizeof(OTHERLIST_HEADER), fp) < sizeof(OTHERLIST_HEADER), ERR_LOW_DISKSPACE);
	}	

	return nRet;
}


int	CBackupManager::EncodePhoto(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int retVal = 0;
	int i = 0;
	uint64 sizeFile = 0;
	uint64 offsetBefore = 0;
	uint64 offsetCurrent = 0;	

	pMobile->PrintStatusString("Backing up photos...");
	COND_RETURN(!m_bPhotoData, ERR_END);
	SetPhoto(pMobile->photos);
	int nPhotos = m_pPhotoData->m_arrPhotos.size();
	int nHeaderSize = sizeof(PHOTO_HEADER) + nPhotos * sizeof(PHOTO_FILE_HEADER);
	PHOTO_HEADER *photoHeader = (PHOTO_HEADER*)malloc(nHeaderSize);
	int nRealPhotos = 0;

	offsetBefore = _ftelli64(fp);

	char status[MAX_FNAME];
	for ( ; i < nPhotos; i++ )
	{		
		sprintf_s(status, sizeof(status), "Backing up Photo... [%d/%d]", i + 1, nPhotos);
		
		pMobile->PrintStatusString(status);
		ERROR_DEVIO errCode = pMobile->ExportPhotoFile(m_pPhotoData->m_arrPhotos[i].getUUID().getbptr(), fp);
		if ( (errCode.mainError == ERR_DEVIO && errCode.afcError == kAMDNotConnectedError) 
			|| errCode.mainError == ERR_LOW_DISKSPACE )
		{
			free(photoHeader);
			return ERR_DEVIO;
		}

		offsetCurrent = _ftelli64(fp);
		sizeFile = offsetCurrent - offsetBefore;

		if ( sizeFile > 0 )
		{
			photoHeader->photofiles[nRealPhotos].sizephoto = (DWORD)sizeFile;
			memcpy(photoHeader->photofiles[nRealPhotos].uuid
				, m_pPhotoData->m_arrPhotos[i].getUUID().getbptr()
				, UUID_BYTE_SIZE);
			photoHeader->photofiles[nRealPhotos].offset = offsetBefore;
			nRealPhotos++;
			offsetBefore = offsetCurrent;
		}
	}

	photoHeader->sizeheader = sizeof(PHOTO_HEADER) + nRealPhotos * sizeof(PHOTO_FILE_HEADER);
	photoHeader->numphotos = nRealPhotos;
	COND_RETURN( fwrite(photoHeader, 1, photoHeader->sizeheader, fp) < photoHeader->sizeheader, ERR_LOW_DISKSPACE );
	*offsetHeader = offsetBefore;

	free(photoHeader);

	return ERR_OK;
}

int	CBackupManager::EncodeMusic(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int retVal = ERR_OK;
	int i = 0;
	uint64 sizeFile = 0;
	uint64 offsetBefore = 0;
	uint64 offsetCurrent = 0;	
	int nRealMusics = 0;

	COND_RETURN(!m_bMusicData, ERR_END);

	//COND_RETURN( retVal = pMobile->LoadMediaData(true), retVal );
	SetMusic(pMobile->musics);

	int nMusics = m_pMusicData->m_entities.size();
	int nHeaderSize = sizeof(MEDIA_HEADER) + nMusics * sizeof(TRACK_HEADER);
	
	MEDIA_HEADER *musicHeader = (MEDIA_HEADER*)malloc(nHeaderSize);

	offsetBefore = _ftelli64(fp);
	//wchar_t *music_name, *ext;
	char status[MAX_FNAME];
	char *filePath;
	for ( ; i < nMusics; i++ )
	{
 		filePath = m_pMusicData->m_entities[i]->GetFilePath();
// 		ext = GetWC(filePath + safe_strlen(filePath) - 3);
//		music_name = (wchar_t *)g_utf8_to_utf16 (m_pMusicData->m_entities[i]->GetFileName(), -1, NULL, NULL, NULL);
		sprintf_s(status, sizeof(status),"Backing up Music... [%d/%d]", i + 1, nMusics);
		//g_safe_free(music_name);
		//SAFE_DELETE(ext);
		pMobile->PrintStatusString(status);
		ERROR_DEVIO errCode = pMobile->ReadToFileFromDevice(filePath, fp);
		if ( (errCode.mainError == ERR_DEVIO && errCode.afcError == kAMDNotConnectedError)
			|| errCode.mainError == ERR_LOW_DISKSPACE )
		{
			free(musicHeader);
			return errCode.mainError;
		}
		offsetCurrent = _ftelli64(fp);
		sizeFile = offsetCurrent - offsetBefore;
		if ( sizeFile > 0 )
		{
			musicHeader->trackdata[nRealMusics].sizetrack = sizeFile;
			strcpy_s(musicHeader->trackdata[nRealMusics].title, MEDIA_TITLE_LEN, m_pMusicData->m_entities[i]->GetFileName());
			strcpy_s(musicHeader->trackdata[nRealMusics].type, TRACK_TYPE_LEN, GetFileExtPos(m_pMusicData->m_entities[i]->GetFilePath()));
			strcpy_s(musicHeader->trackdata[nRealMusics].path, TRACK_PATH_LEN, m_pMusicData->m_entities[i]->GetFilePath());
			
			musicHeader->trackdata[nRealMusics].offset = offsetBefore;
			nRealMusics++;
			offsetBefore = offsetCurrent;
		}
	}

	musicHeader->sizeheader = sizeof(TRACK_HEADER) + nRealMusics * sizeof(TRACK_HEADER);
	musicHeader->numtrack = nRealMusics;
	COND_RETURN( fwrite(musicHeader, 1, musicHeader->sizeheader, fp) < musicHeader->sizeheader, ERR_LOW_DISKSPACE );
	*offsetHeader = offsetBefore;

	free(musicHeader);
	return retVal;
}

int	CBackupManager::EncodeVideo(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int retVal = ERR_OK;
	int i = 0;
	uint64 sizeFile = 0;
	uint64 offsetBefore = 0;
	uint64 offsetCurrent = 0;	
	int nRealVideos = 0;

	COND_RETURN(!m_bVideoData, ERR_END);

	//COND_RETURN( retVal = pMobile->LoadMediaData(true), retVal );
	SetVideo(pMobile->videos);

	int nVideos = m_pVideoData->m_entities.size();
	int nHeaderSize = sizeof(MEDIA_HEADER) + nVideos * sizeof(TRACK_HEADER);

	MEDIA_HEADER *videoHeader = (MEDIA_HEADER*)malloc(nHeaderSize);

	offsetBefore = _ftelli64(fp);
//	wchar_t *video_name, *ext;
	char status[MAX_FNAME];
	char *filePath;
	for ( ; i < nVideos; i++ )
	{
		filePath = m_pVideoData->m_entities[i]->GetFilePath();
// 		ext = GetWC(filePath + safe_strlen(filePath) - 3);
// 		video_name = (wchar_t *)g_utf8_to_utf16 (m_pVideoData->m_entities[i]->GetFileName(), -1, NULL, NULL, NULL);
		sprintf_s(status, sizeof(status), "Backing up Video... [%d/%d]", i + 1, nVideos);
//		g_safe_free(video_name);
//		SAFE_DELETE(ext);
		pMobile->PrintStatusString(status);
		ERROR_DEVIO errCode = pMobile->ReadToFileFromDevice(filePath, fp);
		if ( (errCode.mainError == ERR_DEVIO && errCode.afcError == kAMDNotConnectedError)
			|| errCode.mainError == ERR_LOW_DISKSPACE )
		{
			free(videoHeader);
			return errCode.mainError;
		}
		offsetCurrent = _ftelli64(fp);
		sizeFile = offsetCurrent - offsetBefore;
		if ( sizeFile > 0 )
		{
			videoHeader->trackdata[nRealVideos].sizetrack = (uint64)(m_pVideoData->m_entities[i]->GetFileSize());
			strcpy_s(videoHeader->trackdata[nRealVideos].title, MEDIA_TITLE_LEN, m_pVideoData->m_entities[i]->GetFileName());
			strcpy_s(videoHeader->trackdata[nRealVideos].type, TRACK_TYPE_LEN, GetFileExtPos(m_pVideoData->m_entities[i]->GetFilePath()));
			strcpy_s(videoHeader->trackdata[nRealVideos].path, TRACK_PATH_LEN, m_pVideoData->m_entities[i]->GetFilePath());

			videoHeader->trackdata[nRealVideos].offset = offsetBefore;
			nRealVideos++;
			offsetBefore = offsetCurrent;
		}
	}

	videoHeader->sizeheader = sizeof(TRACK_HEADER) + nRealVideos * sizeof(TRACK_HEADER);
	videoHeader->numtrack = nRealVideos;
	COND_RETURN( fwrite(videoHeader, 1, videoHeader->sizeheader, fp) < videoHeader->sizeheader, ERR_LOW_DISKSPACE );
	*offsetHeader = offsetBefore;

	free(videoHeader);
	return retVal;
}

int	CBackupManager::EncodeVoiceMemo(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int retVal = ERR_OK;
	int i = 0;
	uint64 sizeFile = 0;
	uint64 offsetBefore = 0;
	uint64 offsetCurrent = 0;	
	int nRealVoices = 0;

	COND_RETURN(!m_bVoiceMemoData, ERR_END);

//	COND_RETURN( retVal = pMobile->LoadVoiceMemoData(), retVal );
	SetVoiceMemo(pMobile->voicememos);

	int nVoices = m_pVoiceMemoData->m_entities.size();
	int nHeaderSize = sizeof(VOICEMEMO_HEADER) + nVoices * sizeof(VMFILE_HEADER);

	VOICEMEMO_HEADER *voiceHeader = (VOICEMEMO_HEADER*)malloc(nHeaderSize);
	memset(voiceHeader, 0, nHeaderSize);

	offsetBefore = _ftelli64(fp);

	// db file
	char subDBPath[MAX_STR];

	voiceHeader->offsetDBFiles = offsetBefore;
	voiceHeader->szDBFiles[IDORGDB] = get_filesize(m_pVoiceMemoData->GetDBPath());
	if ( voiceHeader->szDBFiles[IDORGDB] > 0 )	
		utf8_writeFiletoFP(m_pVoiceMemoData->GetDBPath(), fp);	

	sprintf(subDBPath, "%s-shm", m_pVoiceMemoData->GetDBPath());
	voiceHeader->szDBFiles[IDSHMDB] = get_filesize(subDBPath);
	if ( voiceHeader->szDBFiles[IDSHMDB] > 0 )	
		utf8_writeFiletoFP(subDBPath, fp);

	sprintf(subDBPath, "%s-wal", m_pVoiceMemoData->GetDBPath());
	voiceHeader->szDBFiles[IDWALDB] = get_filesize(subDBPath);
	if ( voiceHeader->szDBFiles[IDWALDB] > 0 )
		utf8_writeFiletoFP(subDBPath, fp);


	offsetBefore = _ftelli64(fp);

	//	wchar_t *video_name, *ext;
	char status[MAX_FNAME];
	char *filePath;
	for ( ; i < nVoices; i++ )
	{
		VoiceMemoDataEntity *vmEntity = m_pVoiceMemoData->m_entities[i];
		
		sprintf_s(status, sizeof(status), "Backing up Voice Memos... [%d/%d]", i + 1, nVoices);
		pMobile->PrintStatusString(status);
		ERROR_DEVIO errCode = pMobile->ReadToFileFromDevice(vmEntity->GetFilePath(), fp);
		if ( (errCode.mainError == ERR_DEVIO && errCode.afcError == kAMDNotConnectedError)
			|| errCode.mainError == ERR_LOW_DISKSPACE )
		{
			free(voiceHeader);
			return errCode.mainError;
		}
		offsetCurrent = _ftelli64(fp);
		sizeFile = offsetCurrent - offsetBefore;
		if ( sizeFile > 0 )
		{
			voiceHeader->trackdata[nRealVoices].sizetrack = (uint64)(vmEntity->GetFileSize());
			safe_strcpy(voiceHeader->trackdata[nRealVoices].path, vmEntity->GetFilePath());

			voiceHeader->trackdata[nRealVoices].offset = offsetBefore;
			nRealVoices++;
			offsetBefore = offsetCurrent;
		}
	}



	offsetBefore = _ftelli64(fp);

	voiceHeader->sizeheader = sizeof(VOICEMEMO_HEADER) + nRealVoices * sizeof(VMFILE_HEADER);
	voiceHeader->numtrack = nRealVoices;
	COND_RETURN( fwrite(voiceHeader, 1, voiceHeader->sizeheader, fp) < voiceHeader->sizeheader, ERR_LOW_DISKSPACE );
	*offsetHeader = offsetBefore;

	free(voiceHeader);
	return retVal;
}

int	CBackupManager::EncodeApp(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int retVal = ERR_OK;
	int i = 0;
	uint64 sizeFile = 0;
	uint64 offsetBefore = 0;
	uint64 offsetCurrent = 0;	
	int nRealApps = 0;

	COND_RETURN(!m_bAppData, ERR_END);

	COND_RETURN( retVal = pMobile->FindAppName(), retVal );
	SetApp(pMobile->apps);

	int nApps = m_pAppData->m_entities.size();
	int nHeaderSize = sizeof(APP_HEADER) + nApps * sizeof(APP_INFO);

	APP_HEADER *appHeader = (APP_HEADER*)malloc(nHeaderSize);
	memset(appHeader, 0, nHeaderSize);

	offsetBefore = _ftelli64(fp);
	//GetFileExtPos()
	//	wchar_t *video_name, *ext;
	char status[MAX_FNAME];
	char *filePath;
	for ( ; i < nApps; i++ )
	{
		AppDataEntity *appEntity = m_pAppData->m_entities[i];

		sprintf_s(status, sizeof(status), "Backing up Applications... [%d/%d]", i + 1, nApps);
		pMobile->PrintStatusString(status);
		pMobile->ExportApp(appEntity->GetCFBundleIdentifier(), NULL, fp);		
		
		offsetCurrent = _ftelli64(fp);
		sizeFile = offsetCurrent - offsetBefore;
		if ( sizeFile > 0 )
		{
			appHeader->appInfos[nRealApps].sizetrack = sizeFile;
			appHeader->appInfos[nRealApps].offset = offsetBefore;
			safe_strcpy(appHeader->appInfos[nRealApps].appName, appEntity->GetName());

			nRealApps++;
			offsetBefore = offsetCurrent;
		}
		OutPutStringToFile("Encode App : %x, %s" ,(DWORD)offsetCurrent ,appEntity->GetCFBundleIdentifier());		
	}

	offsetBefore = _ftelli64(fp);

	appHeader->sizeheader = sizeof(APP_HEADER) + nRealApps * sizeof(APP_INFO);
	appHeader->numApp = nRealApps;
	COND_RETURN( fwrite(appHeader, 1, appHeader->sizeheader, fp) < appHeader->sizeheader, ERR_LOW_DISKSPACE );
	*offsetHeader = offsetBefore;

	free(appHeader);
	return retVal;
}

int CBackupManager::EncodeCamera(FILE *fp, CMobileDeviceWrapper *pMobile, uint64 *offsetHeader)
{
	int retVal = ERR_OK;
	int i = 0;
	uint64 sizeFile = 0;
	uint64 offsetBefore = 0;
	uint64 offsetCurrent = 0;	
	int nRealFiles = 0;

	COND_RETURN(!m_bCameraData, ERR_END);

	//COND_RETURN( retVal = pMobile->FindAppName(), retVal );
	SetCamera(pMobile->cameras);

	int nCameras = m_pCameraData->getCount();
	int nHeaderSize = sizeof(CAMERA_HEADER) + nCameras * sizeof(CAMERA_FILE_HEADER);

	CAMERA_HEADER *camHeader = (CAMERA_HEADER*)malloc(nHeaderSize);
	memset(camHeader, 0, nHeaderSize);

	offsetBefore = _ftelli64(fp);
	//GetFileExtPos()
	////	wchar_t *video_name, *ext;
	char status[MAX_FNAME];
	//char *filePath;
	for ( ; i < nCameras; i++ )
	{
		CameraEntity *camEntity = m_pCameraData->m_arrEntities[i];

		sprintf_s(status, sizeof(status), "Backing up Camera Files... [%d/%d]", i + 1, nCameras);
		pMobile->PrintStatusString(status);
		
		ERROR_DEVIO errInfo = pMobile->ReadToFileFromDevice(camEntity->getFullPath(), fp);
		if ( errInfo.mainError != ERR_OK )
			continue;

		offsetCurrent = _ftelli64(fp);
		sizeFile = offsetCurrent - offsetBefore;
		if ( sizeFile > 0 )
		{
			camHeader->camfiles[nRealFiles].sizephoto = sizeFile;
			camHeader->camfiles[nRealFiles].offset = offsetBefore;
			strcpy_s(camHeader->camfiles[nRealFiles].type, MAX_TYPE_STRING, GetFileExtPos(camEntity->getFileName()));

			nRealFiles++;
			offsetBefore = offsetCurrent;
		}
		//OutPutStringToFile("Encode Camera : %x, %s" ,(DWORD)offsetCurrent ,appEntity->GetCFBundleIdentifier());		
	}

	offsetBefore = _ftelli64(fp);

	camHeader->sizeheader = sizeof(CAMERA_HEADER) + nRealFiles * sizeof(CAMERA_FILE_HEADER);
	camHeader->numfiles = nRealFiles;
	COND_RETURN( fwrite(camHeader, 1, camHeader->sizeheader, fp) < camHeader->sizeheader, ERR_LOW_DISKSPACE );
	*offsetHeader = offsetBefore;

	free(camHeader);
	return retVal;
}

int CBackupManager::Encode(CMobileDeviceWrapper *pDevice, FILE *fp)
{	
	IBD_HEADER ibdHeader;
	uint64 offsetHeader = 0;
	int nErrorCode = 0;
	memset(&ibdHeader, 0, sizeof(IBD_HEADER));

	COND_RETURN( fwrite(&ibdHeader, 1, sizeof(IBD_HEADER), fp) < sizeof(IBD_HEADER), ERR_LOW_DISKSPACE );
	pDevice->PrintStatusString("Backup started.");

	if ( m_bCameraData )
	{
		COND_RETURN ( nErrorCode = EncodeCamera(fp, pDevice, &offsetHeader), nErrorCode );
		ibdHeader.offsetCameraHeader = offsetHeader;
	}
	if ( m_bAppData )
	{
		COND_RETURN ( nErrorCode = EncodeApp(fp, pDevice, &offsetHeader), nErrorCode );
		ibdHeader.offsetAppHeader = offsetHeader;
	}

	if ( m_bMusicData )
	{
		COND_RETURN ( nErrorCode = EncodeMusic(fp, pDevice, &offsetHeader), nErrorCode );
		ibdHeader.offsetMusicHeader = offsetHeader;
	}
	if ( m_bVideoData )
	{
		COND_RETURN ( nErrorCode = EncodeVideo(fp, pDevice, &offsetHeader), nErrorCode );
		ibdHeader.offsetVideoHeader = offsetHeader;
	}

	if ( m_bPhotoData )
	{
		COND_RETURN ( nErrorCode = EncodePhoto(fp, pDevice, &offsetHeader), nErrorCode );
		ibdHeader.offsetPhotoHeader = offsetHeader;
	}

	COND_RETURN ( nErrorCode = EncodeOther(fp, pDevice, &offsetHeader), nErrorCode );
	ibdHeader.offsetOtherInfoHeader = offsetHeader;

	if ( m_bVoiceMemoData )
	{
		COND_RETURN ( nErrorCode = EncodeVoiceMemo(fp, pDevice, &offsetHeader), nErrorCode );
		ibdHeader.offsetVoiceMemoHeader = offsetHeader;
	}


	fseek(fp, 0, SEEK_SET);
	COND_RETURN ( fwrite(&ibdHeader, 1, sizeof(IBD_HEADER), fp) < sizeof(IBD_HEADER), ERR_LOW_DISKSPACE );
	return nErrorCode;
}

plist_t CBackupManager::contacts_plist()
{
	if (m_bContact)
		return m_pContactsData->GetPlist();

	return NULL;
}

plist_t CBackupManager::sms_plist()
{
	//m_pSmsData->
	return NULL;
}

plist_t CBackupManager::notes_plist()
{
	if (m_pNotesData)
		return m_pNotesData->GetPlist();

	return NULL;
}

plist_t CBackupManager::calendar_plist()
{
	if (m_pCalenData)
		return m_pCalenData->GetPlist();

	return NULL;
}

plist_t CBackupManager::callhis_plist()
{
	return NULL;
}

plist_t CBackupManager::playlist_plist()
{
	return NULL;
}

plist_t CBackupManager::xml_video()
{
	return NULL;
}

plist_t CBackupManager::xml_music()
{

	return NULL;
}

plist_t CBackupManager::photo_plist()
{
	if (m_pPhotoData)
		return m_pPhotoData->getPlist();

	return NULL;
}

int CBackupManager::getSize(CMobileDeviceWrapper *pDevice)
{
	int nSize = 0;
	//plist_t rootnode = Encode(pDevice);
	//if (rootnode != NULL)
	//	nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::contacts_size()
{
	plist_t rootnode = contacts_plist();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::sms_size()
{
	plist_t rootnode = sms_plist();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::notes_size()
{
	plist_t rootnode = notes_plist();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::calendar_size()
{
	plist_t rootnode = calendar_plist();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::callhis_size()
{
	plist_t rootnode = callhis_plist();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::playlist_size()
{
	plist_t rootnode = playlist_plist();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::video_size()
{
	plist_t rootnode = xml_video();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::music_size()
{
	plist_t rootnode = xml_music();
	int nSize = 0;
	if (rootnode != NULL)
		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::photo_size()
{
	//plist_t rootnode = xml_photo();
	int nSize = 0;
// 	if (rootnode != NULL)
// 		nSize = plist_dict_get_size(rootnode);

	return nSize;
}

int CBackupManager::Save(const char* filePath, CMobileDeviceWrapper *pDevice)
{
	WCHAR wstrBuf[MAX_STR];
	FILE *file = NULL;
	plist_t rootNode = NULL;
	int nErrCode = ERR_OK;

	char *pBuf = NULL;
	uint32_t nLen = 0;

	//const char *realPath = NULL;
	static char tempBuf[MAX_FNAME];

	if ( _strcmpi(&filePath[safe_strlen(filePath) - 4], ".ibd") )
	{
		sprintf_s(tempBuf, "%s.ibd", filePath);
		filePath = tempBuf;
	}

	FILE *fp = utf8_fopen(filePath, "wb");

	COND_RETURN ( !fp, ERR_FILEACCESS );
	nErrCode = Encode(pDevice, fp);

	SAFE_FCLOSE(fp);

	if ( nErrCode )
	{
		if ( get_Unic_from_utf8(filePath, wstrBuf) )
			DeleteFileW( wstrBuf );
	}
	return nErrCode;
}

