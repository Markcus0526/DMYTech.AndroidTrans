#pragma once

#include "MyBackupPackage.h"

class CGetCountsInfoTask;
class CBackupTask;
class CRestoreTask;
class CEraseTask;

typedef enum {
	DEVICE_UNKNOWN,
	DEVICE_ANDROID,
	DEVICE_IOS,

	DEVICE_TYPE_COUNT
}ENDeviceType;

class CDeviceTempl
{
public:
	ENDeviceType m_deviceType;

	int m_nContactsCount;
	int m_nSmsCount;
	int m_nCallLogsCount;
	int m_nPhotosCount;
	int m_nMusicsCount;
	int m_nVideosCount;
	int m_nAppsCount;

public:
	CGetCountsInfoTask *m_pGetCountsInfoTask;
	CBackupTask *m_pBackupTask;
	CRestoreTask *m_pRestoreTask;
	CEraseTask *m_pEraseTask;

public:
	CDeviceTempl(void);
	~CDeviceTempl(void);

	ENDeviceType getDeviceType() { return m_deviceType; }
	virtual CString getDeviceID() = 0;
	virtual CString getVendor() = 0;
	virtual CString getModel() = 0;
	virtual CString getDisplayName() = 0;

	int getOldContactsCount();
	int getOldSmsCount();
	int getOldCallLogsCount();
	int getOldPhotosCount();
	int getOldMusicCount();
	int getOldVideosCount();
	int getOldAppsCount();

	virtual void getContactsCountAsync() = 0;
	virtual void getSmsCountAsync() = 0;
	virtual void getCallLogsCountAsync() = 0;
	virtual void getPhotosCountAsync() = 0;
	virtual void getMusicCountAsync() = 0;
	virtual void getVideosCountAsync() = 0;
	virtual void getAppsCountAsync() = 0;

	virtual void backupContactsAsync() = 0;
	virtual void backupSmsAsync() = 0;
	virtual void backupCallLogsAsync() = 0;
	virtual void backupPhotosAsync() = 0;
	virtual void backupMusicAsync() = 0;
	virtual void backupVideosAsync() = 0;
	virtual void backupAppsAsync() = 0;

	virtual void restoreContactsAsync(CMyBackupPackage *i_pPkg) = 0;
	virtual void restoreSmsAsync(CMyBackupPackage *i_pPkg) = 0;
	virtual void restoreCallLogsAsync(CMyBackupPackage *i_pPkg) = 0;
	virtual void restorePhotosAsync(CMyBackupPackage *i_pPkg) = 0;
	virtual void restoreMusicAsync(CMyBackupPackage *i_pPkg) = 0;
	virtual void restoreVideosAsync(CMyBackupPackage *i_pPkg) = 0;
	virtual void restoreAppsAsync(CMyBackupPackage *i_pPkg) = 0;

	virtual void eraseDeviceAsync() = 0;

	virtual void exitCurrentJob() = 0;

	UINT getDeviceImageResID();

};

