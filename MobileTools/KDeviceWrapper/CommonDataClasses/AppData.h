#ifndef _APP_DATA_HEADER_
#define _APP_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "itdb.h"
#include <time.h>
#include <vector>
//#include "MobileDeviceWrapper.h"

#define APPFOLDERNAME	"Application"

class CMobileDeviceWrapper;
class AppDataEntity;
//---------------------------------------------
//			AppData CLASS
//---------------------------------------------
class __declspec(dllexport) AppData
{
public:
	//AppData();	
	AppData(CMobileDeviceWrapper *pMobileDevice);	
	~AppData();

	void		Init();
	void		Uninit();
	int			AddAppFromPlist(plist_t plistApp, bool bTotal = true);
	int			FindAppNameFromPlist(plist_t plist);
	void		AddEntity(AppDataEntity *vmEntity);
	int			SetAppIcon(int nIndex, plist_t pRecv);
	int			LoadData(char *);
	int			getCount()	{ return m_entities.size(); };
	char*		GetAppName(char *bundleID);

	AppDataEntity *GetEntity(int nIndex);
	AppDataEntity *GetEntity(char *filePath);

	int		ExistPathInDB(char *filePath);
	int		MakeNewFilePath(char* IN pcPath, char* OUT devicePath);



	CMobileDeviceWrapper	*m_pParentMobileDevice;
	std::vector<AppDataEntity *> m_entities;

public: //static
	static int MakePlist_AppBrowse(bool bTotal, plist_t *outplist);
	static int MakePlist_formatVersion(plist_t *outplist);
	static int MakePlist_RemoveArchive(char *bundleID, plist_t *outplist);
	static int MakePlist_AppArchive(char *bundleID, plist_t *outplist);
	static int MakePlist_InstallPackage(char *pathIpa, plist_t *outplist);
	static int MakePlist_AppUninstall(char *pathIpa, plist_t *outplist);
	static int GetPercentAppArchieve(plist_t pList);
	static BOOL GetStatusFromPlist(plist_t pList, char **strStatus);
	static BOOL GetErrorFromPlist(plist_t pList, char **strError);
	static BOOL IsPlistErrorAlreadyExist(plist_t pList);
	BOOL GetAppIconPath(char *strIcon);

	int MakePlist_getIcon(int nIndex, plist_t *outplist);

	int			m_nTotalApps;

private:
	void AllSearchAppNamesFromPlist(plist_t plist);
	void SetAppName(char *bundleID, plist_t plistApp);

private:
};

//---------------------------------------------
//			AppDataEntity CLASS
//---------------------------------------------
class __declspec(dllexport) AppDataEntity
{
public:
	AppDataEntity();
	~AppDataEntity();

	void		Init();
	void		Uninit();

	void		SetName(char*);
	char*		GetName() { return m_strName; };
	void		SetFileSize(int);
	int			GetFileSize() { return m_szDynamic; };
	void		SetAppSize(int);
	int			GetAppSize() { return m_szStatic; };
	void		SetVersion(char *version) ;
	char*		GetVersion() { return m_strVersion; };

	void		SetFilePath(char*);
	char*		GetFilePath() { return m_strDevicePath; };
	
	void		SetCFBundleIdentifier(char*);
	char*		GetCFBundleIdentifier() { return m_pCFBundleIdentifier; };

	void		SetIconFilePath(char *);
	char*		GetIconFilePath() { return m_strIconPath; };

private:
	char		*m_strDevicePath;
	int			m_tDuration;
	char		*m_pCFBundleIdentifier;
	char		*m_strIconPath;

	// for showing
	char		*m_strName;
	int			m_szStatic;
	int			m_szDynamic;
	char		*m_strVersion;
};


#endif /*_VOICEMEMO_DATA_HEADER_*/