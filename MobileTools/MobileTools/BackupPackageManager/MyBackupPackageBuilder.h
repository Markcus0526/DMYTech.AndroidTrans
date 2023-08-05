#pragma once

#include <iostream>
#include <sstream>

using namespace std;

class CMyBackupPackageBuilder
{
public:
	CMyBackupPackageBuilder(void);
	~CMyBackupPackageBuilder(void);

	CString beginPackage(LPCTSTR i_szDeviceID, LPCTSTR i_szVendor, LPCTSTR i_szDisplayName);
	void endPackage();

	CString beginContacts(int i_nCount);
	void endContacts();

	CString beginSms(int i_nCount);
	void endSms();

	CString beginCallLogs(int i_nCount);
	void endCallLogs();

	void beginPhotos(int i_nCount);
	void endPhotos();
	CString beginPhotoFile(LPCTSTR i_szAlbum, LPCTSTR i_szFile);
	void endPhotoFile();

	void beginMusic(int i_nCount);
	void endMusic();
	CString beginMusicFile(int i_nType, LPCTSTR i_szAlbum, LPCTSTR i_szFile);
	void endMusicFile();

	void beginVideos(int i_nCount);
	void endVideos();
	CString beginVideoFile(LPCTSTR i_szAlbum, LPCTSTR i_szFile);
	void endVideoFile();

	void beginApps(int i_nCount);
	void endApps();
	CString beginAppFile(LPCTSTR i_szFile);
	void endAppFile();

private:
	// create a directory if it does not exist or is not a directory.
	void createMyDirectory(LPCTSTR i_szDirName);

private:
	CFileFind m_fileFinder;

	CString m_szPackageDir;

	CString m_szContactsFile;
	CString m_szSmsFile;
	CString m_szCallLogsFile;

	CString m_szPhotosDir;
	CString m_szPhotoFile;

	CString m_szMusicDir;
	CString m_szMusicFile;

	CString m_szVideosDir;
	CString m_szVideoFile;

	CString m_szAppsDir;
	CString m_szAppFile;

	// variables for writing and formatting packageinfo.xml
	stringstream m_ss;
	CString m_szTmpForStream;
	int m_nTabCount;
};

