/*
 * File name : RestoreManager.cpp
 * 
 * Description :
 * 
 * Author : KimHM
 *
 * Date : 2013.07.06
*/

#include "stdafx.h"
#include "RestoreManager.h"
#include "common_func.h"
#include "CommonFunctions.h"
#include "Bk_Rs_Def.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CRestoreManager::CRestoreManager(CMobileDeviceWrapper *pWrapper)
{
	m_pContactsData		= NULL;
	m_pSmsData			= NULL;
	m_pNotesData		= NULL;
	m_pCalenData		= NULL;
	m_pCallHisData		= NULL;
	m_pPlayListData		= NULL;
	m_pVideoData		= NULL;
	m_pMusicData		= NULL;
	m_pPhotoData		= NULL;
	m_pMusicHeader		= NULL;
	m_pVideoHeader		= NULL;
	m_pVoiceMemoHeader	= NULL;
	m_pAppHeader		= NULL;
	m_pCameraData		= NULL;

	m_pWrapper			= pWrapper;
}

CRestoreManager::~CRestoreManager()
{
	SAFE_DELETE(m_pContactsData);
	SAFE_DELETE(m_pSmsData);
	SAFE_DELETE(m_pNotesData);
	SAFE_DELETE(m_pCalenData);
	SAFE_DELETE(m_pCallHisData);
	SAFE_DELETE(m_pPlayListData);
	SAFE_DELETE(m_pVideoData);
	SAFE_DELETE(m_pMusicData);
	SAFE_DELETE(m_pPhotoData);	
	SAFE_DELETE(m_pMusicHeader);
	SAFE_DELETE(m_pVideoHeader);
	SAFE_DELETE(m_pVoiceMemoHeader);
	SAFE_DELETE(m_pAppHeader);
	SAFE_DELETE(m_pCameraData);
}

void CRestoreManager::SetAppDatas(AppData *pData)
{
	m_pAppData = pData;
}

AppData* CRestoreManager::GetAppDatas()
{
	return m_pAppData;
}

const AppData* CRestoreManager::GetAppDatas() const
{
	return m_pAppData;
}

void CRestoreManager::SetContacts(ContactsData *pData)
{
	m_pContactsData = pData;
}

ContactsData* CRestoreManager::GetContacts()
{
	return m_pContactsData;
}

const ContactsData* CRestoreManager::GetContacts() const
{
	return m_pContactsData;
}

void CRestoreManager::SetSMS(SMSData *pData)
{
	m_pSmsData = pData;
}

SMSData* CRestoreManager::GetSMS()
{
	return m_pSmsData;
}

const SMSData* CRestoreManager::GetSMS() const
{
	return m_pSmsData;
}

void CRestoreManager::SetNotes(NotesData *pData)
{
	m_pNotesData = pData;
}

NotesData* CRestoreManager::GetNotes()
{
	return m_pNotesData;
}

const NotesData* CRestoreManager::GetNotes() const
{
	return m_pNotesData;
}

void CRestoreManager::SetCalendar(CalendarData *pData)
{
	m_pCalenData = pData;
}

CalendarData* CRestoreManager::GetCalendar()
{
	return m_pCalenData;
}

const CalendarData* CRestoreManager::GetCalendar() const
{
	return m_pCalenData;
}

void CRestoreManager::SetCallHis(CallHistoryData *pData)
{
	m_pCallHisData = pData;
}

CallHistoryData* CRestoreManager::GetCallHis()
{
	return m_pCallHisData;
}

const CallHistoryData* CRestoreManager::GetCallHis() const
{
	return m_pCallHisData;
}

void CRestoreManager::SetPlayList(PlayListData *pData)
{
	m_pPlayListData = pData;
}

PlayListData* CRestoreManager::GetPlayList()
{
	return m_pPlayListData;
}

const PlayListData* CRestoreManager::GetPlayList() const
{
	return m_pPlayListData;
}

void CRestoreManager::SetVideo(VideoData *pData)
{
	m_pVideoData = pData;
}

VideoData* CRestoreManager::GetVideo()
{
	return m_pVideoData;
}

const VideoData* CRestoreManager::GetVideo() const
{
	return m_pVideoData;
}

void CRestoreManager::SetMusic(MusicData *pData)
{
	m_pMusicData = pData;
}

MusicData* CRestoreManager::GetMusic()
{
	return m_pMusicData;
}

const MusicData* CRestoreManager::GetMusic() const
{
	return m_pMusicData;
}

void CRestoreManager::SetPhoto(PhotoData *pData)
{
	m_pPhotoData = pData;
}

PhotoData* CRestoreManager::GetPhoto()
{
	return m_pPhotoData;
}

const PhotoData* CRestoreManager::GetPhoto() const
{
	return m_pPhotoData;
}

// int CRestoreManager::Decode()
// {
// 
// }

int CRestoreManager::ReadBackupInfo(FILE *fp, CMobileDeviceWrapper *pWrapper, BackupInfo& outBackupInfo)
{
	int nRet = ERR_OK;
	IBD_HEADER ibdHeader;
	OTHERLIST_HEADER otherInfo;

	char *pOtherBin = NULL;
	plist_t plOther = NULL;
	if ( nRet = myfread(&ibdHeader, (uint64)sizeof(IBD_HEADER), fp, (uint64)0) )
		return nRet;

	// read other info
	if ( nRet = myfread(&otherInfo, (uint64)sizeof(OTHERLIST_HEADER), fp, ibdHeader.offsetOtherInfoHeader) )
		return nRet;

	pOtherBin = (char*)malloc(otherInfo.sizecontent + 1);
	if ( nRet = myfread(pOtherBin, otherInfo.sizecontent, fp, otherInfo.offset) )
	{
		SAFE_FREE(pOtherBin);
		return nRet;
	}

	if ( !IsBplist((BYTE*)pOtherBin) )	return ERR_INVLAID_IBD;

	plist_from_bin(pOtherBin, (uint32_t)otherInfo.sizecontent, &plOther);
	SAFE_FREE(pOtherBin);

	if ( !plOther )	return ERR_INVLAID_IBD;
	
	ReadOtherInfo(plOther, BKRST_CONTACT|BKRST_NOTES|BKRST_CALENDAR|BKRST_PLAYLIST|BKRST_PHOTO, pWrapper);
	plist_free(plOther);

	if ( ibdHeader.offsetPhotoHeader )
	{
		PHOTO_HEADER photoHeader;

		if ( nRet = myfread(&photoHeader, (uint64)sizeof(photoHeader), fp, ibdHeader.offsetPhotoHeader) )
		{
			return nRet;
		}
		outBackupInfo.photo = true;
		outBackupInfo.photo_lib_count = photoHeader.numphotos;
	}
	if ( ibdHeader.offsetMusicHeader )
	{
		MEDIA_HEADER musicHeader;
		if ( nRet = myfread(&musicHeader, (uint64)sizeof(MEDIA_HEADER), fp, ibdHeader.offsetMusicHeader) )
		{
			return nRet;
		}
		outBackupInfo.music = true;
		outBackupInfo.music_count = musicHeader.numtrack;
	}
	if ( ibdHeader.offsetVideoHeader )
	{
		MEDIA_HEADER videoHeader;
		if ( nRet = myfread(&videoHeader, (uint64)sizeof(MEDIA_HEADER), fp, ibdHeader.offsetVideoHeader) )
		{
			return nRet;
		}
		outBackupInfo.video = true;
		outBackupInfo.video_count = videoHeader.numtrack;
	}
	if ( ibdHeader.offsetVoiceMemoHeader )
	{
		VOICEMEMO_HEADER voiceHeader;
		if ( nRet = myfread(&voiceHeader, (uint64)sizeof(VOICEMEMO_HEADER), fp, ibdHeader.offsetVoiceMemoHeader) )
		{
			return nRet;
		}
		outBackupInfo.voicememo = true;
		outBackupInfo.voicememo_count = voiceHeader.numtrack;
	}
	if ( ibdHeader.offsetAppHeader )
	{
		APP_HEADER appHeader;
		if ( nRet = myfread(&appHeader, (uint64)sizeof(APP_HEADER), fp, ibdHeader.offsetAppHeader) )
		{
			return nRet;
		}
		outBackupInfo.app = true;
		outBackupInfo.app_count = appHeader.numApp;
	}
	if ( ibdHeader.offsetCameraHeader )
	{
		CAMERA_HEADER camHeader;
		if ( nRet = myfread(&camHeader, (uint64)sizeof(CAMERA_HEADER), fp, ibdHeader.offsetCameraHeader) )
		{
			return nRet;
		}
		outBackupInfo.cam = true;
		outBackupInfo.cam_count = camHeader.numfiles;
	}

	return nRet;
}

int CRestoreManager::DecodeMain(FILE *fp, __int64 flag, CMobileDeviceWrapper *pWrapper)
{
	int nRet = ERR_OK;
	IBD_HEADER ibdHeader;
	OTHERLIST_HEADER otherInfo;


	char *pOtherBin = NULL;
	plist_t plOther = NULL;
	pWrapper->PrintStatusString("Restoring started.");
	if ( nRet = myfread(&ibdHeader, (uint64)sizeof(IBD_HEADER), fp, (uint64)0) )
		return nRet;

	// read other info
	if ( nRet = myfread(&otherInfo, (uint64)sizeof(OTHERLIST_HEADER), fp, ibdHeader.offsetOtherInfoHeader) )
		return nRet;

	pOtherBin = (char*)malloc(otherInfo.sizecontent + 1);
	if ( nRet = myfread(pOtherBin, (uint64)otherInfo.sizecontent, fp, (uint64)otherInfo.offset) )
	{
		SAFE_FREE(pOtherBin);
		return nRet;
	}

	if ( !IsBplist((BYTE*)pOtherBin) )	return ERR_INVLAID_IBD;

	plist_from_bin(pOtherBin, (uint32_t)otherInfo.sizecontent, &plOther);
	SAFE_FREE(pOtherBin);

	if ( !plOther )	return ERR_INVLAID_IBD;

	pWrapper->PrintStatusString("Reading Information...");
	ReadOtherInfo(plOther, flag, pWrapper);

	if ( (flag & BKRST_PHOTO) && ibdHeader.offsetPhotoHeader )
	{
		pWrapper->PrintStatusString("Reading Photo...");
		nRet = ReadPhotoData(pWrapper, fp, ibdHeader.offsetPhotoHeader);
	}
	if ( (flag & BKRST_MUSIC) && ibdHeader.offsetMusicHeader )
	{
		pWrapper->PrintStatusString("Reading Music...");
		nRet = ReadMusicData(pWrapper, fp, ibdHeader.offsetMusicHeader);
	}
	if ( (flag & BKRST_VIDEO) && ibdHeader.offsetVideoHeader )
	{
		pWrapper->PrintStatusString("Reading Video...");
		nRet = ReadVideoData(pWrapper, fp, ibdHeader.offsetVideoHeader);
	}
	if ( (flag & BKRST_VOICEMEMO) && ibdHeader.offsetVoiceMemoHeader )
	{
		pWrapper->PrintStatusString("Reading Voice Memos...");
		nRet = ReadVoiceMemoData(pWrapper, fp, ibdHeader.offsetVoiceMemoHeader);
	}
	if ( (flag & BKRST_APP) && ibdHeader.offsetAppHeader )
	{
		pWrapper->PrintStatusString("Reading App Files...");
		nRet = ReadAppData(pWrapper, fp, ibdHeader.offsetAppHeader);
	}
	if ( (flag & BKRST_CAMERA) && ibdHeader.offsetCameraHeader )
	{
		pWrapper->PrintStatusString("Reading Camera Files...");
		nRet = ReadCameraData(pWrapper, fp, ibdHeader.offsetCameraHeader);
	}
}

int CRestoreManager::ReadMusicData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader)
{
	int nRet = ERR_OK;
	MEDIA_HEADER musicHeader;
	if ( nRet = myfread(&musicHeader, (uint64)sizeof(MEDIA_HEADER), fp, offsetHeader) )
		return nRet;
	m_pMusicHeader = (MEDIA_HEADER*)malloc(musicHeader.sizeheader);
	if ( nRet = myfread(m_pMusicHeader, musicHeader.sizeheader, fp, offsetHeader) )
		return nRet;
	return nRet;
}

int CRestoreManager::ReadVideoData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader)
{
	int nRet = ERR_OK;
	MEDIA_HEADER videoHeader;
	if ( nRet = myfread(&videoHeader, (uint64)sizeof(MEDIA_HEADER), fp, offsetHeader) )
		return nRet;
	m_pVideoHeader = (MEDIA_HEADER*)malloc(videoHeader.sizeheader);
	if ( nRet = myfread(m_pVideoHeader, videoHeader.sizeheader, fp, offsetHeader) )
		return nRet;
	return nRet;
}

int CRestoreManager::ReadVoiceMemoData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader)
{
	int nRet = ERR_OK;
	VOICEMEMO_HEADER voiceHeader;
	if ( nRet = myfread(&voiceHeader, (uint64)sizeof(VOICEMEMO_HEADER), fp, offsetHeader) )
		return nRet;
	m_pVoiceMemoHeader = (VOICEMEMO_HEADER*)malloc(voiceHeader.sizeheader);
	if ( nRet = myfread(m_pVoiceMemoHeader, voiceHeader.sizeheader, fp, offsetHeader) )
		return nRet;
	return nRet;
}

int CRestoreManager::ReadCameraData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader)
{
	int nRet = ERR_OK;
	CAMERA_HEADER camHeader;
	if ( nRet = myfread(&camHeader, (uint64)sizeof(CAMERA_HEADER), fp, offsetHeader) )
		return nRet;
	m_pCamHeader  = (CAMERA_HEADER*)malloc(camHeader.sizeheader);
	if ( nRet = myfread(m_pCamHeader, camHeader.sizeheader, fp, offsetHeader) )
		return nRet;
	return nRet;
}

int CRestoreManager::ReadAppData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader)
{
	int nRet = ERR_OK;
	APP_HEADER appHeader;
	if ( nRet = myfread(&appHeader, (uint64)sizeof(APP_HEADER), fp, offsetHeader) )
		return nRet;
	m_pAppHeader = (APP_HEADER*)malloc(appHeader.sizeheader);
	if ( nRet = myfread(m_pAppHeader, appHeader.sizeheader, fp, offsetHeader) )
		return nRet;
	return nRet;
}

int CRestoreManager::ReadPhotoData(CMobileDeviceWrapper *pWrapper, FILE *fp, uint64 offsetHeader)
{
	int nRet = ERR_OK;
	PHOTO_HEADER photoHeader;
	if ( nRet = myfread(&photoHeader, (uint64)sizeof(photoHeader), fp, offsetHeader) )
	{		return nRet;	}

	PHOTO_HEADER *totalPhotoHeader = (PHOTO_HEADER*)malloc(photoHeader.sizeheader + 1);
	if ( nRet = myfread(totalPhotoHeader, photoHeader.sizeheader, fp, offsetHeader) )
	{		return nRet;	}
	
	if ( !m_pPhotoData )	return ERR_INVLAID_IBD;
	
	for (uint32_t i = 0; i < m_pPhotoData->m_arrPhotos.size(); i++)
	{
		for ( int j = 0; j < totalPhotoHeader->numphotos; j++ )
		{
			if ( memcmp(m_pPhotoData->m_arrPhotos[i].getUUID().getbptr(), totalPhotoHeader->photofiles[j].uuid, UUID_BYTE_SIZE) == 0 )
			{
				m_pPhotoData->m_arrPhotos[i].setFilePosAndSize(fp, totalPhotoHeader->photofiles[j].offset, totalPhotoHeader->photofiles[j].sizephoto);
				break;
			}
		}
	}
}

bool CRestoreManager::ReadOtherInfo(plist_t rootNode, __int64 restore_flag, CMobileDeviceWrapper *pWrapper)
{
	bool bSuccess = true;

	plist_t childNode = plist_dict_get_item(rootNode, TIMESTAMP_KEY), grandChild = NULL, dataNode = NULL;

	if (childNode == NULL)
		bSuccess = false;
	else
	{
		//contact
		m_systime = GetTimeFromPlist(childNode);

		if (restore_flag & BKRST_CONTACT)
		{
			childNode = plist_dict_get_item(rootNode, CONTACT_INFO_KEY);
			if (childNode)
			{
				m_pContactsData = new ContactsData();
				m_pContactsData->LoadData(childNode, false);
			}
			else
				SAFE_DELETE(m_pContactsData);
		}
		else
			SAFE_DELETE(m_pContactsData);
		//notes
		if (restore_flag & BKRST_NOTES)
		{
			childNode = plist_dict_get_item(rootNode, NOTES_INFO_KEY);
			if (childNode)
			{
				m_pNotesData = new NotesData(m_pWrapper);
				m_pNotesData->m_plist = childNode;
				m_pNotesData->LoadData();
			}
			else
				SAFE_DELETE(m_pNotesData);
		}
		else
			SAFE_DELETE(m_pNotesData);

		//calendar
		if (restore_flag & BKRST_CALENDAR)
		{
			childNode = plist_dict_get_item(rootNode, CALENDAR_INFO_KEY);
			if (childNode)
			{
				m_pCalenData = new CalendarData();
				{
					m_pCalenData->m_pCalendarList = plist_dict_get_item(childNode, "calendarinfo");
					m_pCalenData->m_pEventList = plist_dict_get_item(childNode, "eventinfo");
					m_pCalenData->m_pDisplayAlarmList = plist_dict_get_item(childNode, "displayalarm");
					m_pCalenData->m_pRecurrenceList = plist_dict_get_item(childNode, "recurrence");

					m_pCalenData->LoadData();
				}
			}
			else
				SAFE_DELETE(m_pCalenData);
		}
		else
			SAFE_DELETE(m_pCalenData);

		//playlist
		if (restore_flag & BKRST_PLAYLIST)
		{
			childNode = plist_dict_get_item(rootNode, PLAYLIST_INFO_KEY);
			if (childNode)
			{
				m_pPlayListData = new PlayListData();
				{
					m_pPlayListData->LoadData(childNode);
				}
			}
			else
				SAFE_DELETE(m_pPlayListData);
		}
		else
			SAFE_DELETE(m_pPlayListData);
		//photo
		if (restore_flag & BKRST_PHOTO)
		{
			childNode = plist_dict_get_item(rootNode, PHOTO_INFO_KEY);
			if (childNode)
			{
				m_pPhotoData = new PhotoData();
				{
					m_pPhotoData->LoadData(childNode);
				}
			}
			else
				SAFE_DELETE(m_pPhotoData);
		}
		else
			SAFE_DELETE(m_pPhotoData);
	}

	return true;
}

void CRestoreManager::PushBackupInfo(BackupInfo inInfo)
{
	m_arrBackupInfo.push_back(inInfo);
}

bool CRestoreManager::InsertBackupInfo(int inIndex, BackupInfo inInfo)
{
	bool bSuccess = true;
	if (inIndex < 0 || inIndex >= (int)m_arrBackupInfo.size())
		bSuccess = false;
	else
	{
		m_arrBackupInfo.insert(m_arrBackupInfo.begin() + inIndex, inInfo);
	}

	return bSuccess;
}

bool CRestoreManager::RemoveBackupInfo(int inIndex)
{
	bool bSuccess = true;
	if (inIndex < 0 || inIndex >= (int)m_arrBackupInfo.size())
		bSuccess = false;
	else
	{
		m_arrBackupInfo.erase(m_arrBackupInfo.begin() + inIndex);
	}

	return bSuccess;
}

void CRestoreManager::RemoveAllInfos()
{
	m_arrBackupInfo.clear();
}

BackupInfo& CRestoreManager::GetInfoAtIndex(int inIndex)
{
	return m_arrBackupInfo[inIndex];
}

const BackupInfo& CRestoreManager::GetInfoAtIndex(int inIndex) const
{
	return m_arrBackupInfo[inIndex];
}

int CRestoreManager::GetCount() const
{
	return (int)m_arrBackupInfo.size();
}

bool CRestoreManager::IsEmpty() const
{
	return m_arrBackupInfo.empty();
}

int CRestoreManager::Plist2BackupInfo(FILE *fp, BackupInfo& outBackupInfo, CMobileDeviceWrapper *pWrapper)
{
	int nRet = ERR_OK;
	
	//CRestoreManager *rstMng = new CRestoreManager();
	//nRet = rstMng->ReadBackupInfo(fp, pWrapper);
	nRet = ReadBackupInfo(fp, pWrapper, outBackupInfo);
	//if (!rstMng->Decode(fp, BKRST_ALL, pWrapper))
	//	return false;

	outBackupInfo.timestamp = GetTime();

	if (GetContacts())
	{
		outBackupInfo.contact_count = GetContacts()->getCount();
		outBackupInfo.contact = true;
	}
	else
	{
		outBackupInfo.contact_count = 0;
		outBackupInfo.contact = false;
	}

	if (GetNotes())
	{
		outBackupInfo.note = true;
		outBackupInfo.note_count = GetNotes()->getCount();
	}
	else
	{
		outBackupInfo.note = false;
		outBackupInfo.note_count = 0;
	}
	
	if (GetCalendar())
	{
		outBackupInfo.calendar = true;
		outBackupInfo.calendar_count = GetCalendar()->getCount();
	}
	else
	{
		outBackupInfo.calendar = false;
		outBackupInfo.calendar_count = 0;
	}


	if (GetPlayList())
	{
		outBackupInfo.playlist = true;
		outBackupInfo.playlist_count = GetPlayList()->getCount();
	}
	else
	{
		outBackupInfo.playlist_count = 0;
		outBackupInfo.playlist = false;
	}


	SAFE_DELETE(m_pContactsData);
	SAFE_DELETE(m_pSmsData);
	SAFE_DELETE(m_pNotesData);
	SAFE_DELETE(m_pCalenData);
	SAFE_DELETE(m_pCallHisData);
	SAFE_DELETE(m_pPlayListData);
	SAFE_DELETE(m_pVideoData);
	SAFE_DELETE(m_pMusicData);
	SAFE_DELETE(m_pPhotoData);
	SAFE_DELETE(m_pCameraData);

	return nRet;
}

void CRestoreManager::SetTime(const SYSTEMTIME& inTime)
{
	m_systime = inTime;
}

SYSTEMTIME& CRestoreManager::GetTime()
{
	return m_systime;
}

const SYSTEMTIME& CRestoreManager::GetTime() const
{
	return m_systime;
}

int CRestoreManager::AddBackupInfo(char *filePath, CMobileDeviceWrapper *pWrapper)
{	
	int nRet = ERR_OK;
	plist_t rootNode = NULL;
	int strLen = 0;	

	FILE *fp = utf8_fopen(filePath, "rb");
	if ( !fp )
		return ERR_FILE_OPEN;

	BackupInfo backupInfo;
	memset(&backupInfo, 0, sizeof(BackupInfo));
	if ( nRet = Plist2BackupInfo(fp, backupInfo, pWrapper) )
	{
		SAFE_FCLOSE(fp);
		return nRet;
	}
	SAFE_FCLOSE(fp);
	if (filePath != NULL)
	{
		strLen = safe_strlen(filePath);
		backupInfo.filepath = strdup(filePath);
	}

	PushBackupInfo(backupInfo);
	return nRet;
}

FILE* CRestoreManager::Decode(int inIndex, __int64 restore_flag, CMobileDeviceWrapper *pWrapper)
{
	if (inIndex < 0 || inIndex >= GetCount())
		return NULL;

	FILE *file = NULL;
	bool bSuccess = true;
	plist_t rootNode = NULL;
	BackupInfo bkinfo = GetInfoAtIndex(inIndex);

	if (bkinfo.filepath == NULL)
		bSuccess = false;
	else
	{		
		file = utf8_fopen(bkinfo.filepath, "rb");
		if (file == NULL)
		{
			bSuccess = false;
		}
		else
		{
			bSuccess = DecodeMain(file, restore_flag, pWrapper);
			//SAFE_FCLOSE(file);
		}
	}

	return file;
}

int CRestoreManager::RestoreVoiceMemo(CMobileDeviceWrapper *pDevice, int nSelectedIndex)
{
	int nRet = ERR_OK;

	FILE *fpIBD = utf8_fopen(m_arrBackupInfo[nSelectedIndex].filepath, "rb");

	if ( !fpIBD )
		return ERR_FILE_OPEN;

	char devicePath[MAX_STR];
	char sourcePathBuf[MAX_FNAME], destPathBuf[MAX_FNAME];

	pDevice->PrintStatusString("Restoring Voice Memos DB...");
	{
		__int64 offsetDB = m_pVoiceMemoHeader->offsetDBFiles;
		COND_FAIL_GOTO ( !pDevice->WriteFileToDevice(NULL, fpIBD, offsetDB, m_pVoiceMemoHeader->szDBFiles[IDORGDB], VoiceMemoDBPath[IDORGDB]), ERR_DEVIO, COMMON_LOC )
		offsetDB += m_pVoiceMemoHeader->szDBFiles[IDORGDB];

		if ( m_pVoiceMemoHeader->szDBFiles[IDSHMDB] > 0 )
		{
			COND_FAIL_GOTO ( !pDevice->WriteFileToDevice(NULL, fpIBD, offsetDB, m_pVoiceMemoHeader->szDBFiles[IDSHMDB], VoiceMemoDBPath[IDSHMDB]), ERR_DEVIO, COMMON_LOC )
			offsetDB += m_pVoiceMemoHeader->szDBFiles[IDSHMDB];
		}
		else
		{
			COND_FAIL_GOTO ( !pDevice->removePathRecursive(VoiceMemoDBPath[IDSHMDB], 1), ERR_DEVIO, COMMON_LOC )
		}

		if ( m_pVoiceMemoHeader->szDBFiles[IDWALDB] > 0 )
		{
			COND_FAIL_GOTO ( !pDevice->WriteFileToDevice(NULL, fpIBD, offsetDB, m_pVoiceMemoHeader->szDBFiles[IDWALDB], VoiceMemoDBPath[IDWALDB]), ERR_DEVIO, COMMON_LOC )
			offsetDB += m_pVoiceMemoHeader->szDBFiles[IDWALDB];
		}
		else
		{
			COND_FAIL_GOTO ( !pDevice->removePathRecursive(VoiceMemoDBPath[IDWALDB], 1), ERR_DEVIO, COMMON_LOC )
		}
	}

	for ( int i = 0; i < m_pVoiceMemoHeader->numtrack; i++ )
	{
		VMFILE_HEADER *vmFile = &m_pVoiceMemoHeader->trackdata[i];

		char szStatus[MAX_FNAME];
		sprintf_s(szStatus, sizeof(szStatus), "Restoring Voice Memos Files... [%d/%d]", i + 1, m_pVoiceMemoHeader->numtrack);
		pDevice->PrintStatusString(szStatus);

		pDevice->WriteFileToDevice(NULL, fpIBD, vmFile->offset, vmFile->sizetrack, vmFile->path);
	}

	Sleep(10);
	pDevice->removePathRecursive("/Recordings/CustomLabels.plist", true);
	Sleep(0x9C4);

COMMON_LOC:
	fclose(fpIBD);
	return nRet;
}

int CRestoreManager::RestoreApps(CMobileDeviceWrapper *pDevice, int nSelectedIndex)
{
	int nRet = ERR_OK;

	pDevice->PrintStatusString("Initializing all user apps...");
	pDevice->UninstallAllApps();


	FILE *fpIBD = utf8_fopen(m_arrBackupInfo[nSelectedIndex].filepath, "rb");

	if ( !fpIBD )
		return ERR_FILE_OPEN;

	char devicePath[MAX_STR];
	char sourcePathBuf[MAX_FNAME], destPathBuf[MAX_FNAME];
	//OutPutStringToFile("App restore start : %d", m_pAppHeader->numApp);

	for ( int i = 0; i < m_pAppHeader->numApp; i++ )
	{
		APP_INFO *appFile = &m_pAppHeader->appInfos[i];

		char szStatus[MAX_FNAME];
		sprintf_s(szStatus, sizeof(szStatus), "Restoring App Files... [%d/%d]", i + 1, m_pAppHeader->numApp);
		pDevice->PrintStatusString(szStatus);

		//OutPutStringToFile("App restore : %d", i);
		pDevice->InstallApp(NULL, fpIBD, appFile->offset, appFile->sizetrack);
	}

	Sleep(0x9C4);

COMMON_LOC:
	fclose(fpIBD);
	return nRet;
}

int CRestoreManager::RestoreCameraFiles(CMobileDeviceWrapper *pDevice, int nSelectedIndex)
{
	WCHAR wstr[MAX_STR];
	int nRet = ERR_OK;
	int i;
	FILE *fpIBD = NULL;

	char devicePath[MAX_STR];
	char sourcePathBuf[MAX_FNAME], destPathBuf[MAX_FNAME];


	//char** unneedData = NULL;
	std::vector<char*> unneedData;

	std::vector<wchar_t*> delItems;
	CameraData *curCamDatas = NULL;

	pDevice->PrintStatusString("Initializing camera folders...");

	COND_FAIL_GOTO_( pDevice->LoadCameraData(), COMMON_LOC);

	curCamDatas = pDevice->cameras;
	if ( curCamDatas->getCount() > 0 )
	{
		for ( i = 0; i < curCamDatas->getCount(); i++ )
			delItems.push_back( _wcsdup(get_Unic_from_utf8(curCamDatas->m_arrEntities[i]->getFileName(), wstr) ? wstr : NULL) );
		if ( !pDevice->DeleteCameraRollItems(delItems) )
		{
			nRet = ERR_DELETE_CAMERA;
			goto COMMON_LOC;
		}
		for ( i = 0; i < delItems.size(); i++ )
			SAFE_FREE(delItems[i]);
	}



	pDevice->PrintStatusString("Restoring camera files...");

	fpIBD = utf8_fopen(m_arrBackupInfo[nSelectedIndex].filepath, "rb");

	if ( !fpIBD )
		return ERR_FILE_OPEN;

	pDevice->AddCameraRollItems(unneedData, m_pCamHeader, fpIBD);

// 	for ( int i = 0; i < m_pCamHeader->numfiles; i++ )
// 	{
// 		CAMERA_FILE_HEADER *camFile = &m_pCamHeader->camfiles[i];
// 
// 		char szStatus[MAX_FNAME];
// 		sprintf_s(szStatus, sizeof(szStatus), "Now restoring %s file size [%d]", camFile->type, camFile->sizephoto);
// 		pDevice->PrintStatusString(szStatus);
// 
// 		//pDevice->InstallApp(NULL, fpIBD, appFile->offset, appFile->sizetrack);
// 	}

	Sleep(0x9C4);

COMMON_LOC:
	SAFE_FCLOSE(fpIBD);
	return nRet;
}