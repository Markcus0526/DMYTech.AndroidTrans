#include "stdafx.h"
#include "root.h"
#include "VoiceMemoData.h"
#include "CommonFunctions.h"
#include "DllsWrapper.h"
#include "MobileDeviceWrapper.h"
#include <time.h>
#include "MediaInfo.h"

//---------------------------------------------
//			VideoData CLASS
//---------------------------------------------

char VoiceMemoDBPath[NUMDBFILE][MAX_STR] = {
	"/Recordings/Recordings.db",
	"/Recordings/Recordings.db-shm",
	"/Recordings/Recordings.db-wal",
};

VoiceMemoData::VoiceMemoData(CMobileDeviceWrapper *pMobileDevice)
{
	Init();
	m_pParentMobileDevice = pMobileDevice;
}

VoiceMemoData::VoiceMemoData(CMobileDeviceWrapper *pMobileDevice, char *sqlPath)
{
	Init();
	m_pParentMobileDevice = pMobileDevice;
	LoadData(sqlPath);
}

VoiceMemoData::~VoiceMemoData()
{
	Uninit();
}

void VoiceMemoData::Init()
{
	m_ZMAX = 0;
	m_dbPath[0] = 0;
	m_entities.clear();
}

void VoiceMemoData::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

void VoiceMemoData::AddEntity(VoiceMemoDataEntity *vmEntity)
{
	m_entities.push_back(vmEntity);
}

void GetTimeFromVMTime(int vmTime, tm *_tm)
{
	UINT64 dwTime = (UINT64)vmTime + 0x3A4F5800 + 0x7080;	
	_localtime64_s(_tm, (const __time64_t*)&dwTime);	

	_tm->tm_year += 1900;
	_tm->tm_mon += 1;
}

int GetCurrentVMTime()
{
	time_t t = time(0);   // get time now
	struct tm * now = localtime( & t );

	//now->tm_year -= 1900;
	//now->tm_mon -= 1;
	return (UINT64)mktime(now) - 0x3A4F5800 - 0x7080;
}


int VoiceMemoData::LoadData(char *sqlPath)
{
	sqlite3_stmt *stmt = NULL;
	int col;

	sqlite3 *myDb = NULL;
	if (g_pDllsWrapper->sqlite3_open(sqlPath, &myDb) != SQLITE_OK)
		return ERR_SQL_OPEN;

	if (g_pDllsWrapper->sqlite3_prepare(myDb, 
		"SELECT Z_MAX FROM Z_PRIMARYKEY"
		, -1, &stmt, 0) == SQLITE_OK)
	{
		if ( g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW )
		{
			m_ZMAX = g_pDllsWrapper->sqlite3_column_int(stmt, 0); // Z_PK
		}
		SAFE_sqlite_finalize(stmt);
	}	
	

	if (g_pDllsWrapper->sqlite3_prepare(myDb, 
		"SELECT Z_PK, Z_ENT, Z_OPT, ZLABELPRESET, ZDATE, ZDURATION, ZPATH, ZCUSTOMLABEL FROM ZRECORDING"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		g_pDllsWrapper->sqlite3_close(myDb);
		return ERR_SQL_PREPARE;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			VoiceMemoDataEntity *vmEntity = new VoiceMemoDataEntity;

			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // Z_PK
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // Z_ENT
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // Z_OPT
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // ZLABELPRESET

			tm tRec;
			GetTimeFromVMTime(g_pDllsWrapper->sqlite3_column_int(stmt, col++), &tRec); // ZDATE
			vmEntity->SetRecordedTime(tRec);

			vmEntity->SetDuration((int)g_pDllsWrapper->sqlite3_column_int(stmt, col++)); // ZDURATION
			vmEntity->SetFilePath((char*)g_pDllsWrapper->sqlite3_column_text(stmt, col++)); // ZPATH
			vmEntity->SetName((char*)g_pDllsWrapper->sqlite3_column_text(stmt, col++)); // ZCUSTOMLABEL	

			vmEntity->SetFileSize((int)m_pParentMobileDevice->getRemoteSize(vmEntity->GetFilePath()));

			AddEntity(vmEntity);
		}
		SAFE_sqlite_finalize(stmt);
	}
	g_pDllsWrapper->sqlite3_close(myDb);

	safe_strcpy(m_dbPath, sqlPath);
	return ERR_OK;
}

BOOL	VoiceMemoData::ExistPathInDB(char* IN pcPath)
{
	for (int i = 0; i < m_entities.size(); i++)
	{
		if ( strcmp(m_entities[i]->GetFilePath(), pcPath) == 0 )
			return TRUE;
	}
	return FALSE;
}

int		VoiceMemoData::MakeNewFilePath(char* IN pcPath, char* OUT devicePath)
{
	sprintf(devicePath, "/Recordings/%s", GetFileNamePos(pcPath));

	int i = 0;
	while ( ExistPathInDB(devicePath) )
	{
		sprintf(devicePath, "/Recordings/%s", GetFileNamePos(pcPath));
		char *pExt = (char*)GetFileExtPos(devicePath);
		*(pExt - 1) = 0;

		sprintf(devicePath, "%s%d%s", devicePath, i, GetFileExtPos(pcPath) - 1);
		i++;
	}
	return ERR_OK;
}

int GetMediaDuration(const wchar_t *filePath)
{
	OutPutStringToFile("VoiceMemo 2 - 1");
	if ( !MediaInfo_New && !GetMediaFuncAddress() )
		return 0;

	int nRet = 0;
	HANDLE handle = MediaInfo_New();
	int nSize = MediaInfo_Open(handle, filePath);

	const wchar_t *msg = NULL;

	OutPutStringToFile("VoiceMemo 2 - 1");
	msg = MediaInfo_Get(handle, MediaInfo_Stream_General, 0, L"Duration", MediaInfo_Info_Text, MediaInfo_Info_Name);
	nRet = _wtoi(msg) / 1000;
	OutPutStringToFile("VoiceMemo 2 - 2");

 	msg = MediaInfo_Get(handle, MediaInfo_Stream_General, 0, L"Album", MediaInfo_Info_Text, MediaInfo_Info_Name);
 	//OutPutStringToFile("-----MediaInfo_Stream_General");
 	//const char *test1 = get_utf8_from_unic(msg);
 	//test1 = g_safe_strdup(test1);

 	 	FILE *fp = fopen("C:\\iostemp\\tt.bin", "wb");
 	 	fwrite(msg, wcslen(msg) * 2, 1, fp);
 	 	fclose(fp);

	MediaInfo_Close(handle);
	if ( handle )
	MediaInfo_Delete(handle);
	return nRet;
}

int	VoiceMemoData::AddToRecordingDB(std::vector<char*>& filePaths, BOOL *arrayResults)
{
	WCHAR wstr[MAX_STR];
	int nRet = ERR_OK;
	sqlite3_stmt *stmt = NULL;
	int nSucceded = 0;

	sqlite3 *myDb = NULL;

	char sqlCommand[MAX_STR];
	char devicePathInDB[MAX_STR];
	char *zErrMsg = 0;

	if (g_pDllsWrapper->sqlite3_open(m_dbPath, &myDb) != SQLITE_OK)
		return ERR_SQL_OPEN;
	
	OutPutStringToFile("VoiceMemo 1");
 	for ( int i = 0; i < filePaths.size(); i++ )
 	{		
		char devicePath[MAX_STR], customLabel[MAX_FNAME];
		MakeNewFilePath(filePaths[i], devicePath);
		sprintf(devicePathInDB, "/var/mobile/Media%s", devicePath);

		safe_strcpy(customLabel, GetFileNamePos(filePaths[i]));
		char *pExt = (char*)GetFileExtPos(customLabel);
		if ( pExt )	
			*(pExt - 1) = 0;

		OutPutStringToFile("VoiceMemo 2");
 		sprintf(sqlCommand, "INSERT INTO ZRECORDING(Z_PK, Z_ENT, Z_OPT, ZLABELPRESET, ZDATE, ZDURATION, ZPATH, ZCUSTOMLABEL) \
 							VALUES(%d, 1, 2, 0, %d, %d, \'%s\', \'%s\')"
 							, ++m_ZMAX
 							, GetCurrentVMTime()
							, GetMediaDuration(get_Unic_from_utf8(filePaths[i], wstr) ? wstr : NULL)
 							, devicePathInDB
							, customLabel);
		
		OutPutStringToFile("VoiceMemo 3");

		if (g_pDllsWrapper->sqlite3_prepare(myDb, 
			sqlCommand
			, -1, &stmt, 0) != SQLITE_OK)
		{
			g_pDllsWrapper->sqlite3_close(myDb);
			return ERR_SQL_PREPARE;
		}

		//OutputDebugMessage(sqlCommand);
		if ( (nRet = g_pDllsWrapper->sqlite3_step(stmt)) != SQLITE_DONE )
		{
			SAFE_sqlite_finalize(stmt);
			g_pDllsWrapper->sqlite3_close(myDb);
			return nRet;
		}
		OutPutStringToFile("VoiceMemo 4");

		SAFE_sqlite_finalize(stmt);

		// Write real audio file
		COND_FAIL_GOTO ( !m_pParentMobileDevice->WriteToDevice(NULL, filePaths[i], devicePath), ERR_FILEACCESS, LOC_COMMON_END );

		OutPutStringToFile("VoiceMemo 5");
 
		// for next find same file
		VoiceMemoDataEntity *addVoiceMemo = new VoiceMemoDataEntity;
		addVoiceMemo->SetFilePath(devicePath);
		AddEntity(addVoiceMemo);
 	}

	sprintf(sqlCommand, "UPDATE Z_PRIMARYKEY set Z_MAX = %d", m_ZMAX);

	if ( (nRet = g_pDllsWrapper->sqlite3_exec(myDb, sqlCommand, NULL, NULL, &zErrMsg)) != SQLITE_OK )
	{
		g_pDllsWrapper->sqlite3_close(myDb);
		return nRet;
	}
LOC_COMMON_END:
	g_pDllsWrapper->sqlite3_close(myDb);
	return nRet;
}

int	VoiceMemoData::RemoveInRecordingDB(vector<char*>& vmPaths, BOOL *arrayResults)
{
	sqlite3_stmt *stmt = NULL;
	int nSucceded = 0;

	sqlite3 *myDb = NULL;
	if (g_pDllsWrapper->sqlite3_open(m_dbPath, &myDb) != SQLITE_OK)
		return ERR_SQL_OPEN;

	char sqlCommand[MAX_STR];

	for ( int i = 0; i < vmPaths.size(); i++ )
	{
		sprintf(sqlCommand, "DELETE FROM ZRECORDING WHERE ZPATH like \'%%%s\'", vmPaths[i]);
		if (g_pDllsWrapper->sqlite3_exec(myDb, sqlCommand, NULL, 0, 0) != SQLITE_OK)
		{
			if ( arrayResults )
				arrayResults[i] = FALSE;
		}
		else
		{
			if ( arrayResults )
				arrayResults[i] = TRUE;
			nSucceded++;
		}
	}
	g_pDllsWrapper->sqlite3_close(myDb);
	return nSucceded;
}


VoiceMemoDataEntity* VoiceMemoData::GetEntity(int nIndex)
{
	if ( nIndex >= m_entities.size() )
		return NULL;

	return m_entities[nIndex];
}

VoiceMemoDataEntity* VoiceMemoData::GetEntity(char *filePath)
{
	for(int i = 0; i < m_entities.size(); i++)
	{
		if ( stricmp(m_entities[i]->GetFilePath(), filePath) == 0 )
		{
			return m_entities[i];
		}
	}
	return NULL;
}


//---------------------------------------------
//			VoiceMemoDataEntity CLASS
//---------------------------------------------
VoiceMemoDataEntity::VoiceMemoDataEntity()
{
	Init();
}

VoiceMemoDataEntity::~VoiceMemoDataEntity()
{
	Uninit();
}

void VoiceMemoDataEntity::Init()
{
	m_pName = NULL;
	m_pFilePath = NULL;
	memset(&m_tRecordedTime, 0, sizeof(m_tRecordedTime));
	m_tDuration = 0;

	m_fileSize = 0;
}

void VoiceMemoDataEntity::Uninit()
{
	SAFE_FREE(m_pFilePath);
	SAFE_FREE(m_pName);
}

void  VoiceMemoDataEntity::SetName(char* name)
{
	SAFE_FREE(m_pName);
	m_pName = strdup(name);
}

char*  VoiceMemoDataEntity::GetName()
{
	return m_pName;
}

void VoiceMemoDataEntity::SetFilePath(char* filePath)
{
	if (!filePath)
		return;

	SAFE_FREE(m_pFilePath);	

	//char *realPath = safe_strstr(filePath, "/Recordings/");
	char *realPath = strstr(filePath, "/Recordings/");
	
	if ( realPath )
	{
		m_pFilePath = strdup(realPath);
	}
}

char* VoiceMemoDataEntity::GetFilePath()
{
	return m_pFilePath;
}

void VoiceMemoDataEntity::SetRecordedTime(tm tRecorded)
{
	m_tRecordedTime = tRecorded;
}

tm	VoiceMemoDataEntity::GetRecordedTime()
{
	return m_tRecordedTime;
}

char* VoiceMemoDataEntity::GetRecordedTimeString()
{
	static char strTime[MAX_TIMELEN];
	sprintf(strTime, "%04ld-%02ld-%02ld %02ld:%02ld:%02ld"
		, m_tRecordedTime.tm_year
		, m_tRecordedTime.tm_mon
		, m_tRecordedTime.tm_mday
		, m_tRecordedTime.tm_hour
		, m_tRecordedTime.tm_min
		, m_tRecordedTime.tm_sec);
	return strTime;
}

void VoiceMemoDataEntity::SetDuration(int tDuration)
{
	m_tDuration = tDuration;
}

int VoiceMemoDataEntity::GetDuration()
{
	return m_tDuration;
}

void VoiceMemoDataEntity::SetFileSize(int filesize)
{
	m_fileSize = filesize;
}

int	VoiceMemoDataEntity::GetFileSize()
{
	return m_fileSize;
}
