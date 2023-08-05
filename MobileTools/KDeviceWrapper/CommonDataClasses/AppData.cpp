#include "stdafx.h"
#include "root.h"
#include "AppData.h"
#include "CommonFunctions.h"
#include "DllsWrapper.h"
#include "MobileDeviceWrapper.h"
#include <time.h>
#include <shlobj.h>
#include <direct.h>

#pragma comment(lib, "shell32.lib")
//---------------------------------------------
//			AppData CLASS
//---------------------------------------------

int AppData::MakePlist_AppBrowse(bool bTotal, plist_t *outplist)
{
	plist_t mainDic, subDic;
	mainDic = plist_new_dict();
	subDic = plist_new_dict();

	plist_dict_insert_item(mainDic, "Command", plist_new_string("Browse"));
	plist_dict_insert_item(mainDic, "ClientOptions", subDic);

	if ( !bTotal ) 
	{
		plist_t arrayReturnAttributes = plist_new_array();

		plist_array_append_item(arrayReturnAttributes, plist_new_string("CFBundleIdentifier"));
		plist_array_append_item(arrayReturnAttributes, plist_new_string("DynamicDiskUsage"));
		plist_array_append_item(arrayReturnAttributes, plist_new_string("StaticDiskUsage"));
		//plist_array_append_item(arrayReturnAttributes, plist_new_string("CFBundleDisplayName"));
		plist_array_append_item(arrayReturnAttributes, plist_new_string("CFBundleVersion"));

		plist_dict_insert_item(subDic, "ReturnAttributes", arrayReturnAttributes);
	}

	plist_dict_insert_item(subDic, "ApplicationType", plist_new_string("User"));

	*outplist = mainDic;
	return ERR_OK;
}

int AppData::MakePlist_AppArchive(char *bundleID, plist_t *outplist)
{
	plist_t mainDic;
	mainDic = plist_new_dict();
	if ( !bundleID || !outplist )
		return ERR_INVALID_PARAM;

	plist_dict_insert_item(mainDic, "ApplicationIdentifier", plist_new_string(bundleID));
	plist_dict_insert_item(mainDic, "Command", plist_new_string("Archive"));

	{
		plist_t pClientOptions = plist_new_dict();

		plist_dict_insert_item(pClientOptions, "ArchiveType", plist_new_string("ApplicationOnly"));
		plist_dict_insert_item(pClientOptions, "SkipUninstall", plist_new_bool(true));

		plist_dict_insert_item(mainDic, "ClientOptions", pClientOptions);
	}

	*outplist = mainDic;
	return ERR_OK;
}

int AppData::MakePlist_RemoveArchive(char *bundleID, plist_t *outplist)
{
	plist_t mainDic;
	mainDic = plist_new_dict();
	if ( !bundleID || !outplist )
		return ERR_INVALID_PARAM;

	plist_dict_insert_item(mainDic, "ApplicationIdentifier", plist_new_string(bundleID));
	plist_dict_insert_item(mainDic, "Command", plist_new_string("RemoveArchive"));

	*outplist = mainDic;
	return ERR_OK;
}

int AppData::MakePlist_InstallPackage(char *pathIpa, plist_t *outplist)
{
	plist_t mainDic;
	mainDic = plist_new_dict();
	if ( !pathIpa || !outplist )
		return ERR_INVALID_PARAM;

	plist_dict_insert_item(mainDic, "Command", plist_new_string("Install"));
	plist_dict_insert_item(mainDic, "PackagePath", plist_new_string(pathIpa));

	*outplist = mainDic;
}

int AppData::MakePlist_AppUninstall(char *bundleID, plist_t *outplist)
{
	plist_t mainDic;
	mainDic = plist_new_dict();
	if ( !bundleID || !outplist )
		return ERR_INVALID_PARAM;

	plist_dict_insert_item(mainDic, "ApplicationIdentifier", plist_new_string(bundleID));
	plist_dict_insert_item(mainDic, "Command", plist_new_string("Uninstall"));

	*outplist = mainDic;
	return ERR_OK;
}


int AppData::MakePlist_formatVersion(plist_t *outplist)
{
	plist_t mainDic = NULL;
	mainDic = plist_new_dict();
	plist_dict_insert_item(mainDic, "formatVersion", plist_new_string("2"));
	plist_dict_insert_item(mainDic, "command", plist_new_string("getIconState"));
	*outplist = mainDic;
	return ERR_OK;
}

BOOL AppData::GetAppIconPath(char *strIcon)
{
	static char appPath[MAX_FNAME];
	static BOOL nFirst = TRUE;

	if ( nFirst )
	{
		HRESULT result = SHGetFolderPathA(NULL, CSIDL_MYDOCUMENTS, NULL, SHGFP_TYPE_CURRENT, appPath);

		if ( result == S_OK )
		{
			strcat(appPath, "\\");
			strcat(appPath, APPFOLDERNAME);
			strcat(appPath, "\\");
			DWORD dwType = GetFileAttributesA(appPath);
			if ( dwType != FILE_ATTRIBUTE_DIRECTORY )
			{				
				if ( mkdir(appPath) )
					return FALSE;
			}
			nFirst = FALSE;
			get_utf8_from_ansi(appPath, strIcon);
			return TRUE;// (char*)get_utf8_from_ansi(appPath);
		}
		//return NULL;
		get_utf8_from_ansi(appPath, strIcon);
		return FALSE;
	}
	get_utf8_from_ansi(appPath, strIcon);
	return TRUE;
	//return (char*)get_utf8_from_ansi(appPath);
}

int AppData::MakePlist_getIcon(int nIndex, plist_t *outplist)
{
	int nRet = ERR_OK;

	plist_t mainDic = NULL;
	mainDic = plist_new_dict();
	plist_dict_insert_item(mainDic, "command", plist_new_string("getIconPNGData"));
	plist_dict_insert_item(mainDic, "bundleId", plist_new_string(m_entities[nIndex]->GetCFBundleIdentifier()));
	*outplist = mainDic;

	return nRet;
}

AppData::AppData(CMobileDeviceWrapper *pMobileDevice)
{
	Init();
	m_pParentMobileDevice = pMobileDevice;
}

AppData::~AppData()
{
	Uninit();
}

void AppData::Init()
{
	m_entities.clear();

	m_nTotalApps = 0;
}

void AppData::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

// if complete message, retval is 0
// if complete message, retval is 0
int AppData::AddAppFromPlist(plist_t plistApp, bool bTotal)
{
	int nRet = 0;
	plist_t pTmp = NULL;
	uint64_t bufUint = 0;
	int nCurReadableApps = 0;
	plist_t pCurrentList = NULL;
	plist_t pApp = NULL;

	char *strVal = NULL;
	if ( !plistApp || plist_get_node_type(plistApp) != PLIST_DICT )
		return -1;

	pTmp = plist_dict_get_item(plistApp, "Status");
	COND_FAIL_GOTO ( !pTmp, -1, LOC_COMMON_END_M );
	plist_get_string_val(pTmp, &strVal);
	COND_FAIL_GOTO ( stricmp(strVal, "Complete") == 0, 0, LOC_COMMON_END_M);
	COND_FAIL_GOTO ( stricmp(strVal, "BrowsingApplications") != 0, -1, LOC_COMMON_END_M);
	
	pTmp =  plist_dict_get_item(plistApp, "Total");
	COND_FAIL_GOTO ( !pTmp, -1, LOC_COMMON_END_M );
	plist_get_uint_val(pTmp, &bufUint);

	//if ( m_nApps == 0 )
	m_nTotalApps = bufUint;

	if ( !bTotal )
		goto LOC_COMMON_END_M;

	pTmp = plist_dict_get_item(plistApp, "CurrentAmount");
	COND_FAIL_GOTO ( !pTmp, -1, LOC_COMMON_END_M );
	plist_get_uint_val(pTmp, &bufUint);
	nCurReadableApps = bufUint;

	pCurrentList = plist_dict_get_item(plistApp, "CurrentList");
	COND_FAIL_GOTO ( !pCurrentList, -1, LOC_COMMON_END_M );
	for (int i = 0; i < nCurReadableApps; i++)
	{
		pApp = plist_array_get_item(pCurrentList, i);
		if ( !pApp )	continue;

		AppDataEntity *newApp = new AppDataEntity();
		
		pTmp = plist_dict_get_item(pApp, "CFBundleVersion");		
		if ( pTmp )
		{
			SAFE_FREE(strVal);
			plist_get_string_val(pTmp, &strVal);
			if ( strVal )	newApp->SetVersion(strVal);
		}

		//pTmp = plist_dict_get_item(pApp, "CFBundleDisplayName");		
		//if ( pTmp )
		//{
		//	SAFE_FREE(strVal);
		//	plist_get_string_val(pTmp, &strVal);
		//	if ( strVal )	newApp->SetName(strVal);
		//}

		pTmp = plist_dict_get_item(pApp, "CFBundleIdentifier");		
		if ( pTmp )
		{
			SAFE_FREE(strVal);
			plist_get_string_val(pTmp, &strVal);
			if ( strVal )	newApp->SetCFBundleIdentifier(strVal);
		}

		pTmp = plist_dict_get_item(pApp, "DynamicDiskUsage");		
		if ( pTmp )
		{
			plist_get_uint_val(pTmp, &bufUint);
			if ( bufUint )	newApp->SetFileSize(bufUint);
		}

		pTmp = plist_dict_get_item(pApp, "StaticDiskUsage");		
		if ( pTmp )
		{
			plist_get_uint_val(pTmp, &bufUint);
			if ( bufUint )	newApp->SetAppSize(bufUint);
		}

		AddEntity(newApp);
		nRet++;
	}

LOC_COMMON_END_M:
	SAFE_FREE(strVal);
	return nRet;
}


int AppData::SetAppIcon(int nIndex, plist_t pRecv)
{
	char iconDirectory[MAX_STR] = {0};
	int nRet = ERR_OK;
	char *pIconBinary = NULL;
	uint64_t szIcon = 0;
	COND_FAIL_GOTO ( (!pRecv || nIndex > m_entities.size()), ERR_INVALID_PARAM, LOC_COMMON_END_M );

	COND_FAIL_GOTO ( plist_get_node_type(pRecv) != PLIST_DICT, ERR_INVALID_PACKET, LOC_COMMON_END_M );

	plist_t pIcon = plist_dict_get_item(pRecv, "pngData");
	COND_FAIL_GOTO ( !pIcon, ERR_INVALID_PACKET, LOC_COMMON_END_M );

	plist_get_data_val(pIcon, &pIconBinary, &szIcon);

	COND_FAIL_GOTO ( !pIconBinary, ERR_INVALID_PACKET, LOC_COMMON_END_M );

	
	COND_FAIL_GOTO( !GetAppIconPath(iconDirectory), ERR_INVALID_PARAM, LOC_COMMON_END_M );
	char *iconFilePath = (char*)malloc(safe_strlen(m_pParentMobileDevice->getDeviceSerial()) 
										+ safe_strlen(iconDirectory)
										+ safe_strlen(m_entities[nIndex]->GetCFBundleIdentifier())
										+ 10);
	sprintf(iconFilePath, "%s%s_%s.png", iconDirectory, m_pParentMobileDevice->getDeviceSerial(), m_entities[nIndex]->GetCFBundleIdentifier());
		
	COND_FAIL_GOTO(SetFP(iconFilePath, pIconBinary, (UINT)szIcon) != szIcon, ERR_LOW_DISKSPACE, LOC_COMMON_END_M);
	m_entities[nIndex]->SetIconFilePath(iconFilePath);
LOC_COMMON_END_M:
	return nRet;
}

int AppData::FindAppNameFromPlist(plist_t plist)
{
	if ( !plist || plist_get_node_type(plist) != PLIST_ARRAY )
		return -1;

	AllSearchAppNamesFromPlist(plist);
	return 0;
}

void AppData::AllSearchAppNamesFromPlist(plist_t plist)
{
	plist_t pSubArray = NULL;
	
	if ( !plist ) return;
	else if ( plist_get_node_type(plist) == PLIST_ARRAY )
	{
		for (int i = 0; pSubArray = plist_array_get_item(plist, i); i++)
		{
			AllSearchAppNamesFromPlist(pSubArray);
		}
	}
	else if ( plist_get_node_type(plist) == PLIST_DICT )
	{
		plist_t pBundle = plist_dict_get_item(plist, "bundleIdentifier");
		if ( pBundle )
		{
			char *strBdID = NULL;
			plist_get_string_val(pBundle, &strBdID);
			SetAppName(strBdID, plist);
			SAFE_FREE(strBdID);
		}
		else
		{
			uint32_t nSubList = plist_dict_get_size(plist);
			plist_dict_iter it = NULL;
			char *strKey = NULL;
			plist_t pSubList = NULL;

			plist_dict_new_iter(plist, &it);

			do {
				plist_dict_next_item(plist, it, &strKey, &pSubList);
				AllSearchAppNamesFromPlist(pSubList);
				SAFE_FREE(strKey);
			}while(pSubList);
		}
	}
}


void AppData::SetAppName(char *bundleID, plist_t plistApp)
{
	//OutputDebugMessage(bundleID);
	for ( int i = 0; i < m_entities.size(); i++ )
	{
		if ( m_entities[i]->GetName() )
			continue;

		if ( strcmp(bundleID, m_entities[i]->GetCFBundleIdentifier()) == 0 )
		{
			plist_t pName = plist_dict_get_item(plistApp, "displayName");
			if ( !pName )
				continue;

			char *strName = NULL;
			plist_get_string_val(pName, &strName);
			m_entities[i]->SetName(strName);
			SAFE_FREE(strName);
		}
	}
}

void AppData::AddEntity(AppDataEntity *vmEntity)
{
	m_entities.push_back(vmEntity);
}


int AppData::LoadData(char *sqlPath)
{
	int nRet = ERR_OK;
	return nRet;
}

char* AppData::GetAppName(char *bundleID)
{
	if ( !bundleID )
		return NULL;

	for ( int i = 0; i < m_entities.size(); i++ )
	{
		if ( safe_strcmp(m_entities[i]->GetCFBundleIdentifier(), bundleID) == 0 )
			return m_entities[i]->GetName();
	}
}

int AppData::GetPercentAppArchieve(plist_t pList)
{
	int nRet = 0;
	if ( !pList || plist_get_node_type(pList) != PLIST_DICT )
		return -1;

	plist_t pPercent = plist_dict_get_item(pList, "PercentComplete");
	if (!pPercent || plist_get_node_type(pPercent) != PLIST_UINT)
		return -1;

	uint64_t nPercent = 0;
	plist_get_uint_val(pPercent, &nPercent);
	return (int)nPercent;
}

BOOL AppData::GetStatusFromPlist(plist_t pList, char **strStatus)
{
	BOOL nRet = FALSE;
	if ( !strStatus || !pList || plist_get_node_type(pList) != PLIST_DICT )
		return nRet;

	plist_t pStatus = plist_dict_get_item(pList, "Status");
	if (!pStatus || plist_get_node_type(pStatus) != PLIST_STRING)
		return nRet;

	*strStatus = NULL;
	plist_get_string_val(pStatus, strStatus);

	if ( *strStatus )
		nRet = TRUE;

	return nRet;
}

BOOL AppData::GetErrorFromPlist(plist_t pList, char **strError)
{
	BOOL nRet = FALSE;
	if ( !strError || !pList || plist_get_node_type(pList) != PLIST_DICT )
		return nRet;

	plist_t pStatus = plist_dict_get_item(pList, "Error");
	if (!pStatus || plist_get_node_type(pStatus) != PLIST_STRING)
		return nRet;

	*strError = NULL;
	plist_get_string_val(pStatus, strError);

	if ( *strError )
		nRet = TRUE;

	return nRet;
}

BOOL AppData::IsPlistErrorAlreadyExist(plist_t pList)
{
	BOOL nRet = FALSE;
	if ( !pList || plist_get_node_type(pList) != PLIST_DICT )
		return nRet;

	plist_t pStatus = plist_dict_get_item(pList, "Error");
	if (!pStatus || plist_get_node_type(pStatus) != PLIST_STRING)
		return nRet;

	char *strStatus = NULL;
	plist_get_string_val(pStatus, &strStatus);
	if ( safe_strcmp(strStatus, "AlreadyArchived") == 0 )
		nRet = TRUE; 

	SAFE_FREE(strStatus);
	return nRet;
}

AppDataEntity* AppData::GetEntity(int nIndex)
{
	if ( nIndex >= m_entities.size() )
		return NULL;

	return m_entities[nIndex];
}

AppDataEntity* AppData::GetEntity(char *filePath)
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
//			AppDataEntity CLASS
//---------------------------------------------
AppDataEntity::AppDataEntity()
{
	Init();
}

AppDataEntity::~AppDataEntity()
{
	Uninit();
}

void AppDataEntity::Init()
{
	m_strDevicePath = NULL;
	//m_tDuration;
	m_pCFBundleIdentifier = NULL;

	// for showing
	m_strName = NULL;
	m_szStatic = 0;
	m_szDynamic = 0;
	m_strVersion = 0;
	m_strIconPath = NULL;
}

void AppDataEntity::Uninit()
{
	SAFE_FREE(m_strDevicePath);
	//m_tDuration;
	SAFE_FREE(m_pCFBundleIdentifier);
	SAFE_FREE(m_strIconPath);
	SAFE_FREE(m_strName);
	SAFE_FREE(m_strVersion);
}

void  AppDataEntity::SetName(char* name)
{
	SAFE_FREE(m_strName);
	if ( name )
		m_strName = strdup(name);
}

void  AppDataEntity::SetVersion(char *version)
{ 
	SAFE_FREE(m_strVersion);
	if ( version)
		m_strVersion = strdup(version);
}

void AppDataEntity::SetFilePath(char* filePath)
{
	SAFE_FREE(m_strVersion);
	if ( filePath)
		m_strDevicePath = strdup(filePath);
}

void AppDataEntity::SetIconFilePath(char *filePath)
{
	SAFE_FREE(m_strIconPath);
	if ( filePath )
		m_strIconPath = strdup(filePath);
}

void AppDataEntity::SetFileSize(int filesize)
{
	m_szDynamic = filesize;
}

void AppDataEntity::SetAppSize(int appSize)
{
	m_szStatic = appSize;
}

void AppDataEntity::SetCFBundleIdentifier(char* cfBundleID)
{
	SAFE_FREE(m_pCFBundleIdentifier);
	if ( cfBundleID )
		m_pCFBundleIdentifier = strdup(cfBundleID);
}
