#pragma once

#include "MobileDeviceWrapper.h"
class CMyBackupPackage;

#include "devicetempl.h"


class CiOSDevice :
	public CDeviceTempl, public CMobileDeviceWrapper
{
private:
	char *m_szStatus;

public:
	CiOSDevice(void **ppDev);
	~CiOSDevice(void);

	CString getDeviceID();
	CString getVendor();
	CString getModel();
	CString getDisplayName();

	void getContactsCountAsync();
	void getSmsCountAsync();
	void getCallLogsCountAsync();
	void getPhotosCountAsync();
	void getMusicCountAsync();
	void getVideosCountAsync();
	void getAppsCountAsync();

	void backupContactsAsync();
	void backupSmsAsync();
	void backupCallLogsAsync();
	void backupPhotosAsync();
	void backupMusicAsync();
	void backupVideosAsync();
	void backupAppsAsync();

	void restoreContactsAsync(CMyBackupPackage *i_pPkg);
	void restoreSmsAsync(CMyBackupPackage *i_pPkg);
	void restoreCallLogsAsync(CMyBackupPackage *i_pPkg);
	void restorePhotosAsync(CMyBackupPackage *i_pPkg);
	void restoreMusicAsync(CMyBackupPackage *i_pPkg);
	void restoreVideosAsync(CMyBackupPackage *i_pPkg);
	void restoreAppsAsync(CMyBackupPackage *i_pPkg);

	void eraseDeviceAsync();

	void exitCurrentJob();
};

