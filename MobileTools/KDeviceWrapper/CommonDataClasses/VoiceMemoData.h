#ifndef _VOICEMEMO_DATA_HEADER_
#define _VOICEMEMO_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "itdb.h"
#include <time.h>
#include <vector>
//#include "MobileDeviceWrapper.h"

class CMobileDeviceWrapper;
class VoiceMemoDataEntity;
//---------------------------------------------
//			VoiceMemoData CLASS
//---------------------------------------------
class __declspec(dllexport) VoiceMemoData
{
public:
	//VoiceMemoData();	
	VoiceMemoData(CMobileDeviceWrapper *pMobileDevice);	
	//VoiceMemoData(char *sqlPath);	
	VoiceMemoData(CMobileDeviceWrapper *pMobileDevice, char *sqlPath);	
	~VoiceMemoData();

	void		Init();
	void		Uninit();
	void		AddEntity(VoiceMemoDataEntity *vmEntity);
	int			LoadData(char *);
	int			getCount()	{ return m_entities.size(); };
	VoiceMemoDataEntity *GetEntity(int nIndex);
	VoiceMemoDataEntity *GetEntity(char *filePath);
	std::vector<VoiceMemoDataEntity *> m_entities;

	int		ExistPathInDB(char *filePath);
	int		MakeNewFilePath(char* IN pcPath, char* OUT devicePath);


	int		AddToRecordingDB(std::vector<char*>& filePaths, BOOL *arrayResults);
	int		RemoveInRecordingDB(std::vector<char*>& vmPaths, BOOL *arrayResults);
	char*	GetDBPath() { return m_dbPath; };

	int			m_ZMAX;
	char		m_dbPath[MAX_FNAME];

	CMobileDeviceWrapper	*m_pParentMobileDevice;
};

//---------------------------------------------
//			VoiceMemoDataEntity CLASS
//---------------------------------------------
class __declspec(dllexport) VoiceMemoDataEntity
{
public:
	VoiceMemoDataEntity();
	~VoiceMemoDataEntity();

	void		Init();
	void		Uninit();

	void		SetName(char*);
	char*		GetName();
	void		SetFilePath(char*);
	char*		GetFilePath();
	void		SetRecordedTime(tm);
	tm			GetRecordedTime();
	void		SetDuration(int);
	int			GetDuration();
	void		SetFileSize(int);
	int			GetFileSize();

	char*		GetRecordedTimeString();

private:
	char		*m_pName;
	char		*m_pFilePath;
	tm			m_tRecordedTime;
	int			m_tDuration;

	int			m_fileSize;
};

extern char VoiceMemoDBPath[NUMDBFILE][MAX_STR];

#endif /*_VOICEMEMO_DATA_HEADER_*/