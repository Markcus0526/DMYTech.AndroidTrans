#include "StdAfx.h"
#include "MyBackupPackageBuilder.h"
#include "MyBackupPackageManager.h"
#include "MyBackupPackage.h" // BACKUP_INFO_XML
#include "Global.h"


CMyBackupPackageBuilder::CMyBackupPackageBuilder(void)
{
	// Create the root directory for backup
	CString szBackupRoot = CGlobal::g_pMyBackupPackageManager->getBackupRoot();
	createMyDirectory(szBackupRoot);
}


CMyBackupPackageBuilder::~CMyBackupPackageBuilder(void)
{
}


CString CMyBackupPackageBuilder::beginPackage(LPCTSTR i_szDeviceID, LPCTSTR i_szVendor, LPCTSTR i_szDisplayName)
{
	CTime t = CTime::GetCurrentTime();

	CString szBackupRoot = CGlobal::g_pMyBackupPackageManager->getBackupRoot();
	m_szPackageDir.Format(_T("%s\\%s_%s"), szBackupRoot, i_szDisplayName, t.Format(_T("%Y%m%d_%H%M%S")));
	m_szPackageDir.Replace(_T(":"), _T("_"));
	m_szPackageDir.Replace(_T(" "), _T("_"));

	createMyDirectory(m_szPackageDir);

	// package info xml
	m_ss.str("");
	m_ss << "<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>\n";

	CString szCurTime = t.Format(_T("%Y%m%d%H%M%S"));
	m_szTmpForStream.Format(_T("<packageinfo devid=\"%s\" vendor=\"%s\" displayname=\"%s\" time=\"%s\">\n"), 
		i_szDeviceID, i_szVendor, i_szDisplayName, szCurTime);

	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	CString szPackageName;
	szPackageName.Format(_T("%s %s"), i_szDisplayName, szCurTime);

	return szPackageName;
}

void CMyBackupPackageBuilder::endPackage()
{
	m_ss << "</packageinfo>\n";
	
	// write into the file: packageinfo.xml
	CString szPackageInfoXml;
	szPackageInfoXml.Format(_T("%s\\%s"), m_szPackageDir, PACKAGE_INFO_XML);
	
	CFile fPackageInfo;
	fPackageInfo.Open(szPackageInfoXml, CFile::modeCreate|CFile::modeWrite);

	string szXmlBuf = m_ss.str();
	fPackageInfo.Write(szXmlBuf.c_str(), szXmlBuf.length());
	fPackageInfo.Flush();

	fPackageInfo.Close();
}

CString CMyBackupPackageBuilder::beginContacts(int i_nCount)
{
	m_szContactsFile.Format(_T("%s\\Contacts.vcf"), m_szPackageDir);
	
	// package info xml
	m_szTmpForStream.Format(_T("<contacts path=\"%s\" count=\"%d\">\n"), 
		m_szContactsFile, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szContactsFile;
}

void CMyBackupPackageBuilder::endContacts()
{
	m_ss << "</contacts>\n";
}


CString CMyBackupPackageBuilder::beginSms(int i_nCount)
{
	m_szSmsFile.Format(_T("%s\\Sms.xml"), m_szPackageDir);
	// package info xml
	m_szTmpForStream.Format(_T("<sms path=\"%s\" count=\"%d\">\n"), 
		m_szSmsFile, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szSmsFile;
}

void CMyBackupPackageBuilder::endSms()
{
	m_ss << "</sms>\n";
}

CString CMyBackupPackageBuilder::beginCallLogs(int i_nCount)
{
	m_szCallLogsFile.Format(_T("%s\\CallLogs.xml"), m_szPackageDir);

	// package info xml
	m_szTmpForStream.Format(_T("<calllogs path=\"%s\" count=\"%d\">\n"), 
		m_szCallLogsFile, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szCallLogsFile;
}

void CMyBackupPackageBuilder::endCallLogs()
{
	m_ss << "</calllogs>\n";
}

void CMyBackupPackageBuilder::beginPhotos(int i_nCount)
{
	m_szPhotosDir.Format(_T("%s\\Photos"), m_szPackageDir);

	createMyDirectory(m_szPhotosDir);

	// package info xml
	m_szTmpForStream.Format(_T("<photos path=\"%s\" count=\"%d\">\n"), 
		m_szPhotosDir, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;
}

void CMyBackupPackageBuilder::endPhotos()
{
	m_ss << "</photos>\n";
}

CString CMyBackupPackageBuilder::beginPhotoFile(LPCTSTR i_szAlbum, LPCTSTR i_szFile)
{
	CString szAlbumDir;
	szAlbumDir.Format(_T("%s\\%s"), m_szPhotosDir, i_szAlbum);
	createMyDirectory(szAlbumDir);

	m_szPhotoFile.Format(_T("%s\\%s"), szAlbumDir, i_szFile);

	// package info xml
	m_szTmpForStream.Format(_T("<item album=\"%s\" path=\"%s\">"), 
		i_szAlbum, m_szPhotoFile);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szPhotoFile;
}

void CMyBackupPackageBuilder::endPhotoFile()
{
	m_ss << "</item>\n";
}

void CMyBackupPackageBuilder::beginMusic(int i_nCount)
{
	m_szMusicDir.Format(_T("%s\\Music"), m_szPackageDir);

	createMyDirectory(m_szMusicDir);

	// package info xml
	m_szTmpForStream.Format(_T("<music path=\"%s\" count=\"%d\">\n"), 
		m_szMusicDir, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;
}

void CMyBackupPackageBuilder::endMusic()
{
	m_ss << "</music>\n";
}

CString CMyBackupPackageBuilder::beginMusicFile(int i_nType, LPCTSTR i_szAlbum, LPCTSTR i_szFile)
{
	CString szAlbumDir;
	szAlbumDir.Format(_T("%s\\%s"), m_szMusicDir, i_szAlbum);
	createMyDirectory(szAlbumDir);

	m_szMusicFile.Format(_T("%s\\%s"), szAlbumDir, i_szFile);

	// package info xml
	m_szTmpForStream.Format(_T("<item type=\"%d\" album=\"%s\" path=\"%s\">"), 
		i_nType, i_szAlbum, m_szMusicFile);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szMusicFile;
}

void CMyBackupPackageBuilder::endMusicFile()
{
	m_ss << "</item>\n";
}


void CMyBackupPackageBuilder::beginVideos(int i_nCount)
{
	m_szVideosDir.Format(_T("%s\\Videos"), m_szPackageDir);

	createMyDirectory(m_szVideosDir);

	// package info xml
	m_szTmpForStream.Format(_T("<videos path=\"%s\" count=\"%d\">\n"), 
		m_szVideosDir, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;
}

void CMyBackupPackageBuilder::endVideos()
{
	m_ss << "</videos>\n";
}

CString CMyBackupPackageBuilder::beginVideoFile(LPCTSTR i_szAlbum, LPCTSTR i_szFile)
{
	CString szAlbumDir;
	szAlbumDir.Format(_T("%s\\%s"), m_szVideosDir, i_szAlbum);
	createMyDirectory(szAlbumDir);

	m_szVideoFile.Format(_T("%s\\%s"), szAlbumDir, i_szFile);

	// package info xml
	m_szTmpForStream.Format(_T("<item album=\"%s\" path=\"%s\">"), 
		i_szAlbum, m_szVideoFile);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szVideoFile;
}

void CMyBackupPackageBuilder::endVideoFile()
{
	m_ss << "</item>\n";
}


void CMyBackupPackageBuilder::beginApps(int i_nCount)
{
	m_szAppsDir.Format(_T("%s\\Apps"), m_szPackageDir);

	createMyDirectory(m_szAppsDir);

	// package info xml
	m_szTmpForStream.Format(_T("<apps path=\"%s\" count=\"%d\">\n"), 
		m_szAppsDir, i_nCount);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;
}

void CMyBackupPackageBuilder::endApps()
{
	m_ss << "</apps>\n";
}

CString CMyBackupPackageBuilder::beginAppFile(LPCTSTR i_szFile)
{
	m_szAppFile.Format(_T("%s\\%s"), m_szAppsDir, i_szFile);

	// package info xml
	m_szTmpForStream.Format(_T("<item path=\"%s\">"), m_szAppFile);
	CT2A utf8Str(m_szTmpForStream, CP_UTF8);
	m_ss << utf8Str.m_psz;

	return m_szAppFile;
}

void CMyBackupPackageBuilder::endAppFile()
{
	m_ss << "</item>\n";
}


// http://computer-programming-forum.com/82-mfc/539b4f6a8880df5b.htm
void CMyBackupPackageBuilder::createMyDirectory(LPCTSTR i_szDirName)
{
	if ( m_fileFinder.FindFile(i_szDirName) ) {
		m_fileFinder.FindNextFile();
		if ( !m_fileFinder.IsDirectory() ) {
			CFile::Remove(m_fileFinder.GetFilePath(), NULL);
			::CreateDirectory(i_szDirName, 0);
		}
	} else {
		::CreateDirectory(CString(i_szDirName), 0);
	}
}
