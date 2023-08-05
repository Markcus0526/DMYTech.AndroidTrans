#pragma once

#define PACKAGE_INFO_XML					_T("packageinfo.xml")

typedef struct {
	CString szAlbum;
	CString szPath;
} STPhotoItem, STVideoItem;

typedef struct {
	int nType;
	CString szAlbum;
	CString szPath;
} STMusicItem;

typedef struct {
	CString szPath;
} STAppItem;

class CMyBackupPackage
{
protected:
	CMyBackupPackage(void);
	~CMyBackupPackage(void);

public:
	static CMyBackupPackage* parse ( LPCTSTR i_szPackageRoot );

	int getContactsCount();
	int getSmsCount();
	int getCallLogsCount();
	int getPhotosCount();
	int getMusicCount();
	int getVideosCount();
	int getAppsCount();

	CString getContactsPath();
	CString getSmsPath();
	CString getCallLogsPath();
	CString getPhotosPath();
	CString getMusicPath();
	CString getVideosPath();
	CString getAppsPath();

	CArray<STPhotoItem>& getPhotoItems();
	CArray<STMusicItem>& getMusicItems();
	CArray<STVideoItem>& getVideoItems();
	CArray<STAppItem>& getAppItems();

	CString getPackageName ();
	CTime getBuildTime();

private:
	CString m_szDevID;
	CString m_szVendor;
	CString m_szDisplayName;
	CString m_szTime;

	CString m_szContactsPath;
	int m_nContactsCount;

	CString m_szSmsPath;
	int m_nSmsCount;

	CString m_szCallLogsPath;
	int m_nCallLogsCount;

	CString m_szPhotosPath;
	int m_nPhotosCount;
	CArray<STPhotoItem> m_arrPhotoItems;

	CString m_szMusicPath;
	int m_nMusicCount;
	CArray<STMusicItem> m_arrMusicItems;

	CString m_szVideosPath;
	int m_nVideosCount;
	CArray<STVideoItem> m_arrVideoItems;

	CString m_szAppsPath;
	int m_nAppsCount;
	CArray<STAppItem> m_arrAppItems;

	// Represents which items this package contains,
	// for example; contacts, sms, calllogs, ...
	// the combination of BACKUP_ITEM_*
	UINT m_nBackupItems;

	CMap<CString, LPCTSTR, UINT, UINT> m_mapKeyToItemCode;
};

