#pragma once

class CMyBackupPackage;

class CMyBackupPackageManager
{
public:
	CMyBackupPackageManager(void);
	~CMyBackupPackageManager(void);

	CString getBackupRoot();
	
	CStringArray& getBackupPackageNames();

	// 본 제품의 Backup등록부에 있는 Backup자료들을 m_mapBackupPackages에 넣는다.
	void rescanBackupRoot();

	CMyBackupPackage* getBackupPackageByName ( LPCTSTR i_szPackageName );
	CMyBackupPackage* getLatestPackage();

private:
	// Backup파일이름의 형식이 맞는지 검사한다.
	// 형식은 "장치이름_%Y%m%d_%H%M%S"
	BOOL checkBackupFileName(LPCTSTR i_szFileName);

private:
	CString m_szBackupRoot;
	CMap<CString, LPCTSTR, CMyBackupPackage*, CMyBackupPackage*> m_mapBackupPackages;
	CStringArray m_arrPackageNames;
};

