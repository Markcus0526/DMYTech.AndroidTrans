#include "StdAfx.h"
#include "MyBackupPackageManager.h"

#include "MyBackupPackage.h"



CMyBackupPackageManager::CMyBackupPackageManager(void)
{
	m_szBackupRoot = _T("Backup");
}


CMyBackupPackageManager::~CMyBackupPackageManager(void)
{
}

CString CMyBackupPackageManager::getBackupRoot()
{
	return m_szBackupRoot;
}

// http://stackoverflow.com/questions/11833496/return-a-cstringarray-gives-errors
CStringArray& CMyBackupPackageManager::getBackupPackageNames()
{
	POSITION pos;

	m_arrPackageNames.RemoveAll();

	pos = m_mapBackupPackages.GetStartPosition();
	while ( pos != NULL ) {
		CMyBackupPackage *pkg = NULL;
		CString szPackageName;

		m_mapBackupPackages.GetNextAssoc(pos, szPackageName, pkg);
		m_arrPackageNames.Add(szPackageName);
	}

	return m_arrPackageNames;
}

// http://stackoverflow.com/questions/916973/recursive-file-search-using-c-mfc
void CMyBackupPackageManager::rescanBackupRoot()
{
	CFileFind finder;

	// build a string with wildcards
	CString strWildcard(m_szBackupRoot);
	strWildcard += _T("\\*.*");

	// start working for files
	BOOL bWorking = finder.FindFile(strWildcard);

	m_mapBackupPackages.RemoveAll();

	while (bWorking)
	{
		bWorking = finder.FindNextFile();

		// skip . and .. files; otherwise, we'd
		// recur infinitely!

		if (finder.IsDots())
			continue;

		// if it's a directory, recursively search it

		if (finder.IsDirectory())
		{
			CString str = finder.GetFilePath();
			
			BOOL bIsBackupFile = checkBackupFileName(str);
			if ( bIsBackupFile ) {
				CMyBackupPackage *pNewBackupPackage = CMyBackupPackage::parse(str);
				if ( pNewBackupPackage != NULL ) {
					m_mapBackupPackages[pNewBackupPackage->getPackageName()] = pNewBackupPackage;
				}
			} else {
				continue;
			}
		}
	}

	finder.Close();
}

CMyBackupPackage* CMyBackupPackageManager::getBackupPackageByName ( LPCTSTR i_szPackageName )
{
	return m_mapBackupPackages[i_szPackageName];
}

CMyBackupPackage* CMyBackupPackageManager::getLatestPackage()
{
	CMyBackupPackage *pkg = NULL;
	POSITION pos;

	m_arrPackageNames.RemoveAll();

	pos = m_mapBackupPackages.GetStartPosition();
	while ( pos != NULL ) {
		CString szPackageName;

		m_mapBackupPackages.GetNextAssoc(pos, szPackageName, pkg);
		CTime tmBuild = pkg->getBuildTime();
		
	}

	return pkg;
}

#define BACKUP_FILENAME_POSTFIX_LEN				16
BOOL CMyBackupPackageManager::checkBackupFileName(LPCTSTR i_szFileName)
{
	CString szFileName(i_szFileName);

	// 이름길이검사
	if ( szFileName.GetLength() <= 16 ) {
		return FALSE;
	}

	// 날자값검사; 일검사에서 29, 30일까지 있는 달에 대한 처리는 없음.
	CString szPostfix = szFileName.Right(BACKUP_FILENAME_POSTFIX_LEN);
	int nYear = _ttoi(szPostfix.Mid(1, 4));
	if ( nYear<1970 || nYear>3000 ) {
		return FALSE;
	}

	int nMonth = _ttoi(szPostfix.Mid(5, 2));
	if ( nMonth<1 || nMonth>12 ) {
		return FALSE;
	}

	int nDay = _ttoi(szPostfix.Mid(7, 2));
	if ( nDay<1 || nDay>31 ) {
		return FALSE;
	}

	int nHour = _ttoi(szPostfix.Mid(10, 2));
	if ( nHour<0 || nHour>23 ) {
		return FALSE;
	}

	int nMinute = _ttoi(szPostfix.Mid(12, 2));
	if ( nMinute<0 || nMinute>59 ) {
		return FALSE;
	}

	int nSecond = _ttoi(szPostfix.Mid(14, 4));
	if ( nSecond<0 || nSecond>59 ) {
		return FALSE;
	}

	return TRUE;
}
