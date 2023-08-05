#ifndef _MOBILEDEV_WRAPPER_HEADER_
#define _MOBILEDEV_WRAPPER_HEADER_

#include "root.h"
#include "DllsWrapper.h"
#include "plist\plist++.h"
#include "CommonDataClassList.h"

#define NOMINMAX
#include <algorithm>
#include <GdiPlus.h>
#include "itdb_mgr.h"
#include "MediaDBMgr.h"
#include "Bk_Rs_Def.h"

#include "LoadToDevice/LoadToDevice.h"

#ifdef DEV_TEST
#include <vld.h>
#endif

// Offset between real time and plist_time
#define PLIST_TIME_OFFSET				0xB6757900
// Offset between real time and modification time in device
#define MODIFICATION_TIME_OFFSET		978307200

// 1970.1.1 seconds

// 1 second = WINDOWS_TICK nano seconds

#define DEFAULT_ALBUM_ID		"00000000-0000-0000-0000-000000000064"

using namespace std;
using namespace Gdiplus;



enum INFOTYPE{
	IT_CONTACT,
	IT_NOTE,
	IT_BOOKMARK,
	IT_CALENDAR,

	IT_END
};

enum CMDVAL{
	CV_CONTACT = 106,
	CV_NOTE = 102,
	CV_BOOKMARK = 102,
	CV_CALENDAR = 110,

	CV_END
};



typedef unsigned int HSOCKET;

typedef struct tag_IOSGRAPHIC
{
	DWORD var_0;
	HDC  hdc_4;
	DWORD bitlen_8;
	DWORD width_c;
	DWORD height_10;
	DWORD blockperline_14; // 32 Bytes, ( 8 * DWORD)
	void* bitptr_18;
	DWORD blockcounts_1C;
	BITMAPINFO bmi_20;
	
	HGDIOBJ  obj_4C;
	HGDIOBJ  obj_50;
} IOS_GRAPHIC;

extern plist_t AssertList;

typedef int(__stdcall *XKCR_FindDeviceByFilename_Func)(WCHAR * filename, INT64 filesize);
typedef int(__stdcall *XKCR_DeleteFile_Func)(WCHAR * filename);
typedef int(__stdcall *XKCR_Close_Func)();
class __declspec(dllexport) CMobileDeviceWrapper
{

public:
	void		**m_Device;						// var_0;
	char		*m_Lang;						//var_0x04
	int			m_CopyFlag;						//var_0x08		0:보통  1:복사하고 있는 상태
	unsigned __int64		m_RemainCopySize;	//var_0x10
	unsigned __int64		m_TotalCopySize;	//var_0x18
	unsigned __int64		m_TotalSystemCapacity; // System Capactity
	unsigned __int64		m_TotalSystemAvaiable;
	int 		m_ActionStatus;					//var_0x24	--	percent
	bool		var_0x28;
	bool		var_0x29;
	bool		m_bCancelCopy;					//var_0x2a
	bool		var_0x2b;
	__CFString	*m_DeviceID;					//var_0x2c

	void(*m_NotifyFunc)(int, char *);			//var_0x30
	bool		m_bConnected;					//var_0x34
	bool		m_bConnectedAFC;				//var_0x35
	bool		m_bJailBroken;					//var_0x36
	bool		m_bConnectedUserMobile;			//var_0x37
	bool		var_0x38;
	bool		var_0x39;
	bool		m_bShowSyncInProgressMessage;	//var_0x3a
	bool		var_0x3b;
	bool		var_0x3c;
	bool		var_0x3d;
	bool	m_bBatteryIsCharging;
	int		m_nBatteryCurrentCapacity;	
	bool		m_bBackupRefresh;				//var_0x3e
	AFCConnectionRef m_AfcConnection;				//var_0x40
	void		*var_0x44;						//handle
	void		*m_Handle;						//var_0x48	sync와 관련됨 and NotificationProxy
	unsigned __int64	m_LockRef;				//var_0x50
	char		*m_DeviceModelDetail;			// var_0x60
	char		*m_DeviceModel;					// var_0x64
	char		*m_DeviceName;					//var_0x68

	DWORD		m_dwDeviceModelNo;
	int			m_updateWaitTime;
	
	char*	m_DeviceHardwareModel;
	char*	m_DeviceColor;
	char*	m_DeviceRegionInfo;
	char*	m_DeviceCpuArchitecture;
	char*	m_DeviceBluetoothAddress;
	char*	m_DeviceActivationState;
	bool	m_bActivationStateAcknowlegded;
	char*	m_DeviceMLBSerialNumber;
	bool	m_bPasswordProtected;
	bool	m_bProductionSOC;
	char*	m_ProtocolVersion;
	char*	m_DeviceSDIOProductInfo;
	char*	m_DeviceSimStatus;
	char*	m_DeviceSupportedDeviceFamilies;
	char*	m_DeviceTimeZone;
	char*	m_DeviceKeyBoard;
	char		*m_DeviceClass;					// var_0x6C
	char		*m_DeviceModelNumber;			// var_0x78;
	char		*m_DevicePhoneNumber; 			//var_0x7C;
	char		*m_DeviceProductType;			// var_0x80;
	char		*m_DeviceFirmwareVersion;		// var_0x84	
	char*		m_DeviceFirmwareVersion1;
	char		*m_DeviceSerial;				//var_0x88
	char		*m_DeviceWifiAddress; 			//var_0x8C;
	char		*m_DeviceUniqueDeviceId; 		//var_0x90;
	char		*var_0xa4;
	char		*m_DeviceBuildVersion; 			//var_0xA8;
	char		*var_0xac;
	char		*var_0xb0;	
	char		*m_TempFolderPath;				//var_0xb8
	char		*m_CacheFolderPath;				//var_0xbc
	char		*m_Msg;							//var_0xc0
	char		*m_ErrorMsg;					//var_0xc4;
	char		*m_StatusText;					//var_0xc8
	char		*m_SubStatusText;				//message관련
	int			m_ErrorCode;					//var_0xd0;
	int			m_DeviceMajorVersion;			// var_0xd4

	char		*m_PhoneNumber;
	char		*m_IMEI;					
	char		*m_ICCID;
	char		*m_IMSI;
	char		*m_MobileSubscriberCountryCode;
	char		*m_MobileSubscriberNetworkCode;
	char		*m_UniqueChipID;

	char		*m_BaseBandVersion;
	char		*m_BaseBandBootloaderVersion;
	char		*m_BaseBandChipID;
	char		*m_BaseBandGoldCertID;

	char		*m_WorkPath;
	char		*m_BackupFolderPath;
	char		*m_ExtractFolderPath;
	char		*m_ExtractRandomFolderPath;
	char		*m_ITunesBackupFolderPath;
	char		*m_DeviceIDChar;
	//CDllsWrapper	*g_pDllsWrapper;
	BOOL		m_bUses24HourClock;
	BOOL		m_biTunesHasConnected;
	void		(*m_ServiceNotificationCallback)(__CFString*, void*);

	char				**m_pSzStatus;
	CRITICAL_SECTION	*m_pCsStatus;

public:
	CMobileDeviceWrapper();
	~CMobileDeviceWrapper(void);

	void		InitObjects();
	bool 		connectToDevice(bool connectAFC);
	void 		disconnectFromDevice(bool sendNotification);
	bool 		connectToAFC();
	bool 		subscribeToNotifications(void(*deviceNotificationCallback)(am_device_notification_callback_info*, int));
	void		InstallationProxyService();
	bool		MakePlist_CommandBrowserOption(plist_t *pl);
	
	char 		*getDeviceClass(void);
	char 		*getDeviceModel(void);
	char 		*getDeviceModelDetail(void);
	char 		*getDeviceName(void);
	char 		*getDeviceSerial(void);
	char 		*getErrorMessage(void);
	char 		*getFirmwareVersion(void);
	char 		*getProductVersion(void);
	int	  		getProductMajorVersion(void);
	char		*getProductType(void);
	int			getErrorCode(void);
	int			getBatteryCurrentCapacity(void);	//Current Battery Capacitys
	bool		getBatteryIsCharging(void);			//Battery Charging State	
	char*		getDeviceHardwareModel(void);		//Hardware Model
	char*		getDeviceColor(void);				//Device Color
	char*		getDeviceRegionInfo(void);			//Region Infor
	char*		getDeviceCpuArchitecture(void);		//Cpu Archtecture
	char*		getDeviceBluetoothAddress(void);	//Bluetooth Address
	char*		getDeviceFirmwareVersion(void);		//Firmware Version
	char*		getDeviceActivationState(void);		//Activation State
	char*		getDeviceMLBSerialNumber(void);		//MLB Serial Number
	bool		getPasswordProtected(void);			//Password Protected
	bool		getProductionSOC(void);				//Production SOC
	char*		getDeviceTimeZone(void);			//Time Zone
	char*		getDeviceKeyBoard(void);			//Keyboard
	__int64		getTotalSystemCapacity(void);		//Total System Capacity
	__int64		getTotalSystemAvaiable(void);		//Total System Available Capacity

	void		setServiceNotificationCallback(void	(*m_ServiceNotificationCallback)(__CFString*, void*));
	void 		setErrorMessage(char * str);
	void 		setErrorCode(int err_code);
	void 		setDeviceModel();
	void 		setDeviceProperties();
	void 		setDeviceProperty(char *key, char **value);
	void 		setDeviceProductVersion(void);
	void 		startSynchInProgress(bool force);
	void 		stopSynchInProgress(bool force);
	void 		closeSyncConn();
	
	bool 		readStringValue(char *key, char **value);
	bool 		isConnected(void);
	void 		setConnected(bool connected);
	bool 		isConnectedToAFC(void);
	void 		setConnectedToAFC(bool connected);
	void 		showMessage(char *msg);
	bool 		directoryFileList(char *path, char **list, int *length);
	bool 		isDirectory(char *path);
	int 		countItemsInDirectory(char *path);
	bool 		fileExists(char *path);
	char	    *getLastTokenFromPath(char *path, char seperator);
	char 		*getFilenameFromPath(char *path, char seperator);
	bool 		copyLocalFile(char *srcPath, char *destPath);
	bool		copyLocalFilesFromFolderRecursively(char *srcPath, char *destFolder, bool start);
	bool 		convertUTF8ToUnicode(char *src, char *dest, int nBufSz);
	bool 		convertUnicodeToUTF8(char *src, char *dest, int sizeBuffer);
	uint64		getFSTotalBytes();
	uint64		getFSFreeBytes();
	bool 		isLocalDirectory(char *path);
	uint64		getLocalSize(char *path);
	uint64		getLocalItemsSize(char **itemsPaths, int length);
	int 		getType(char *path);
	bool 		createDirectory(char *dir);
	bool 		removePath(char *path);
	bool		removePathContent(char *path);
	bool 		removePathRecursive(char *path, bool flag);
	bool 		removeItems(char **itemsPaths, int length);
	bool 		renamePath(char *oldpath, char *newpath);
	bool 		renameItems(char **itemsOldPaths, char **itemsNewPaths, int length);
	void 		setActionStatus(int percent);
	bool 		isConnectedAsUserMobile();
	bool 		hasVoiceMemos();
	bool 		hasMessages();
	bool 		isDeviceJailbroken();
	bool 		readNumberValue(char *key, char *value);
	void 		setCopyStatus();
	void 		setMessage(char * msg);
	char 		*getMessage();
	char 		*convertBytesToHumanReadable(uint64 sizeBytes, char *sizeitem, int szlen);
	char 		*readFile(char *filename, uint64 *filesize);
	bool 		localFileExists(char *path);
	void 		displaySyncInProgressMessage(bool show);
	bool 		lockDevice();
	void 		unlockDevice();
	bool 		backupDevice();
	bool 		restoreFromBackup(char *sourceDeviceID);
	bool 		runCommand(char *cmd, int timeout);
	char 		*getLastWindowsError(char *v0, int vlen);
	bool 		extractFromBackup(char *domain, char *path, char *backupPassword, __CFString *deviceID);
	bool 		connectAsMobile();
	bool 		connectAsRoot();
	bool 		isBackupRefreshed();
	bool 		restartAFC();
	bool 		connectToApp(char *bundle_identifier);
	void 		cancelCopy();
	bool 		copyFromDevice(char *remotePath, char *localPath, int level);
	signed int	DetermineSizeOnePacket(unsigned __int64 a1);
	AFCError	GetDeviceFileSize(AFCFileRef ref, CFIndex *fIndex, AFCConnectionRef refConn = NULL);

	bool		ReadyToWriteFile(AFCConnectionRef afcConnect, char *filePath);
	bool		UnconditionalOpenDirectory(AFCConnectionRef afcConnect, char *dirPath);

	bool		WriteContentToDeviceFile(AFCConnectionRef afcConnect, void *pContent, int nSize, char *destPath);
	bool		WriteToDevice(AFCConnectionRef afcConnect, const char *sourcePath, const char *destPath, char *assetID = NULL, double totalProgress = 0);
	bool		WriteFileToDevice(AFCConnectionRef afcConnect, FILE *fp, uint64 offset, uint64 size, const char *destPath, char *assetID = NULL, double totalProgress= 0);
	int			CopyDirectoryToDevice(const std::wstring &refcstrRootDirectory, const std::string &deviceDirectory);
	int			ReadDirectoryFromDevice(const std::string &pathOnPC, const std::string &pathOnDevice, AFCConnectionRef refConn);
	bool		WriteToDeviceEndOfFile(char *sourcePath, char *destPath);
	ERROR_DEVIO	ReadToFileFromDevice(char *sourcePath, FILE *fp, AFCConnectionRef refConn = NULL);
	bool		ReadToDestPathFromDevice(char *sourcePath, char *destPath, AFCConnectionRef refConn = NULL);
	ERROR_DEVIO	ReadFileContentFromDevice(char *sourcePath, void **bufContent, int *nFileSize);
	bool		ExistDeviceDirectory(char *dirPath);
	bool		CreateDeviceDirectory(char *dirPath);
	int			MovePath(char* oldpath, char* newpath);
	int			RemoveDirectory(char* removePathInDevice);


	uint64		getRemoteSize(char *path);
	uint64		getRemoteFolderSize(char *path);
	__int64		getRemoteModificationTime(char *path);
	__int64		getRemoteCreationTime(char *path);
	uint64		getRemoteItemsSize(char **itemsPaths, int length);
	bool 		copyItemsFromDevice (char **itemsRemotePaths, char **itemsLocalPaths, int length);
	bool 		putData(void *data, int len, char *dest);
	bool 		copyFromDeviceRecursive(char *dirpath, char *dest, bool ignoreUserFiles, int level);
	bool 		copyItemsToDevice(char **itemsLocalPaths, char **itemsRemotePaths, int length);
	char        *getFormattedDate(__int64 time, bool displayTime, char *format, char *gettm, int tmlen);
	__int64		getLocalModificationTime(char *path);
	uint64		getLocalFolderSize(char *path);
	void 		parseCommand(char *line, char **argv );
	bool 		copyToDevice(char *localPath, char *remotePath, int level);
	bool		removeLocalPathRecursively(char *path);
	bool		copyFilesystemRecursive(AFCConnectionRef conn, char *remoteBasepath, char *dirpath, char *dest, char *basepath, bool ignoreUserFiles, long level);
	bool 		putFile(char *src, char *dest, int level);
	__CFDictionary* 	readPropertyListFromFile(char* , void**);
	char		*convertCStringToWString(char * str, char *dst, int dstlen);
	char		*convertStringToHex(char* src, char *dest, int destlen);
	char		*convertHexToString(char *src, char *dest, int destlen);
	bool		initIOSHelper();
	bool		hasEnoughSize(int64_t size);

	/*
	// Backup methods
	bool		backup(int backup_flag, const char* backup_path, _tag_backup_count*);

	int			backup_size(int backup_flag);

	plist_t		xml_encode(int backup_flag);

	plist_t		xml_contacts();
	plist_t		xml_sms();
	plist_t		xml_notes();
	plist_t		xml_calendar();
	plist_t		xml_callhis();
	plist_t		xml_playlist();
	plist_t		xml_video();
	plist_t		xml_music();
	plist_t		xml_photo();
	*/
	//////////////////////////////////////////////////////////////////////////

	// Restore methods
	bool		restore(int backup_flag, char *srcFileName);
	//////////////////////////////////////////////////////////////////////////
	bool 		getBackupList(int backup_flag, char **list, _tag_backup_count**, int *count);
	
private:
	void 		writeIntInString(int value, char *str);
	void		writeStringInInt(char *value, int *dest);
public:
	__CFDictionary* getCFValue(char* key, char* domain);
	char*	getStringFromCFString(__CFDictionary* value_str);
	char*	getNumArrayFromCFString(__CFDictionary* value_str);
	bool	getBooleanFromCFString(__CFDictionary* value_str);
	int		getIntegerFromCFString(__CFDictionary* value_str);
	__int64 getInt64FromCFString(__CFDictionary* value_str);
	char* getDeviceUniqueID(void);
	char* getDeviceModelNumber(void);
	bool	getCurrentDeviceTimePlist(plist_t *plist);

	
	void finishContactSync(uint32_t socket);
	int syncEntityContact(uint32_t socket, char* data,int len);

	bool syncPersonContact(char* xml_data, int len, uint32_t socket);

	int restoreAllContact(char* dir_path);
	int clearAllContacts(uint32_t socket);	

	int startSync(uint32_t socket);
	

	void getContactData(char* dir_path, uint32_t socket);
	
	// add by PYS 
	int getFieldIndex(char* field);	
	int getXmlTagIndex(char* tag);	
	void insertPDictData(plist_t pListData, VcfData * vcfData);
	void makePListData(VcfData * data_root, uint32_t socket);
	uint32_t getValidSocket(void);
	
	// add by CIS
	HSOCKET StartServices(const char * strServiceName, void ** pContext);
	void * Get_AMDeviceCopyValue(const char * szClass, const char * szItemName);
	int CheckStartSession(int bFlagLink);
	int StartSync4Info(INFOTYPE nTypeInfo);
	int UnlinkDevice();
	int LinkDevice();
	int m_bSessionStarted;
	
	//contacts
	int	LoadContactsData();
	int	LoadContactsData(ContactsData *pContactsData);
	int GetAllContactItems(ContactsData *pContactsData);
	int RestoringContacs(ContactsData *newData);
	int AddContactInfo(ContactsData *newData);
	int ImportContactInfo(char *filePath);
	int ImportContactInfo(ContactsData *newData);
	int SaveContactItem(ContactsData *newData, GROUP_MODE groupMode, bool bNew);
	int	DeleteAllContacts();
	int DeleteContactItem(std::vector<char *> arrNos, int count, ContactsData * pContactsChange);
	int LoadContactsDataFromUserData(bool bForce = true);

	//notes
	int LoadNotesData();
	int	LoadNotesData(NotesData *pNotesData);
	int GetLoadAllNoteItems(NotesData *pNotesData);
	int SaveNotesItemMain(NotesData *newData, NotesData * pContactsChange);
	int SaveNotesItem(NotesData *newData, NotesData * pContactsChange);
	int DeleteAllNotes();
	int DeleteNotesItem(std::vector<char *> arrNos, int count, NotesData * pContactsChange);

	//calendar
	int LoadCalendarData();
	int LoadCalendarData(CalendarData *pCalendarData);
	int GetLoadAllCalendarItems(CalendarData *pCalendarData);
	int SaveCalendarItem(CalendarData *newData, CalendarData * pContactsChange);
	int	DeleteAllCalendar();
	int RestoreEndCalendar();
	int DeleteCalendarItem(std::vector<char *> arrNos, int count, CalendarData * pContactsChange);

	bool	IsSDMDeviceReadyToChange(plist_t plist);
	bool	IsSDMRemapRecordIdentifiers(plist_t plist);
	bool	IsSDMFinishedSession(plist_t plist);

	int ReadPhotoDBtoTemDir();

	int LoadPhotoData();


	int GenerateUserDatasZip(char *userdataszipPath);
	int RunExtractCommand(char *extractUserDatasPath);

	void	TestSend();
	int		AddPhoto(const CUuid& albumID, const vector<char*>& arrPhotos, const vector<PhotoEntity*>& arrPhotoEntity, bool bDefault = true);
	int		RestorePhoto(PhotoData* pPhotoData);
	int		DeletePhotos(const vector<CUuid>& uuid_data);
	int		DeleteAllPhotosAlbums();
	int		DeleteAllPhotos();
	int		DeleteAlbums(const vector<CUuid>& uuid_data, bool even_photos);
	int		DeleteAllAlbums();
	int		ExportPhoto(BYTE* uuid, char *dstpath);
	ERROR_DEVIO		ExportPhotoFile(BYTE *uuid, FILE *fp);
	char* ExportSMS();
	bool ExportAddressBook();
	CUuid	AddAlbum(char* name);
	int		RenameAlbum(const CUuid& uuid, char* new_name);
	int		UpdateDeviceDB();

	// itunes, airtraffic unexported functions
	int		GetCigFileContent(BYTE *pSync, DWORD nlenSync, BYTE **pOutCig, DWORD *nlenCig);

	int		GetGrappaValue(BYTE **out_grappa, DWORD *out_size) ;
	int		SetGrappaValue(DWORD keyGrappa, LPVOID grappaValue, DWORD nLen);
	//media
	int		AddMusic(vector<char*>& arrayPaths, vector<Itdb_Track *> *newTracks = NULL);
// 	int		AddMusicByDefault(vector<char *>& arrMedias, vector<Itdb_Track *> *newTracks = NULL);
// 	int		AddMusicByRestore(char *strIBDFile, vector<TRACK_HEADER *>& arrMedias, vector<Itdb_Track *> *newTracks = NULL);
//	int		AddMusic(bool bDefault, vector<char*>& arrayPaths, char *strIBDPath, vector<TRACK_HEADER*> arrTrackDatas, vector<Itdb_Track *> *newTracks);
	int		AddMusicsAndPlaylists(char *strIBDPath, vector<TRACK_HEADER*> &arrTrackDatas, PlayListData *pPlayListData);
	int		UpdatePlayLists(PlayListData *playlistData);
	int		MakePlist_MusicRequestSyncData(plist_t *out_list);

	int		DeletePartMedia(int mediaType);
	int		DeleteTracks(std::vector<Itdb_Track *> tracks);
	int		DeleteTracksAndPlaylists(std::vector<Itdb_Track *> &tracks, std::vector<Itdb_Playlist *> &playlists);
	int		DeletePlaylist(Itdb_Playlist *playlist);
	int		AddPlaylist(char *playlistname);
	int		AddMainPlaylist();
	int		MoveTracksToPlaylist(std::vector<Itdb_Track *> tracks, Itdb_Playlist *playlist);
	int		DeleteTracksFromPlaylist(std::vector<Itdb_Track *> tracks, Itdb_Playlist *playlist);

	int		IsAssetManifestPlist(plist_t plist, vector<char *> &assetIDStr);
	int		MakeFileErrorPlist(char* assetIDStr, plist_t *outplist);
	int		IsSyncFinishedPlist(plist_t plist);

	//plist make functions
	int		MakePlist_PowerAsset(plist_t *out_list);
	int		MakePlist_RequestSyncData(plist_t *out_list);
	int		MakePlist_FinishSyncMetaData(plist_t *out_list);
	int		MakePlist_FileErrorData(plist_t *out_list, char *DataClass, char *pAssetID);
// 	int		MakePlist_FileErrorData(plist_t *out_list, char *pAssetID);
// 	int		MakePlist_FileErrorMedia(plist_t *out_list, char *pAssetID);
	int		MakePlist_AddMediaSync(AddTrackSynPlistInfo *pSyncBaseData, plist_t *outplist);
	int		MakePlist_AddMediaAndPlaylistsSync(AddTrackSynPlistInfo *pSyncBaseData, AddPlaylistInfo *pPlaylistData, plist_t *outplist);
	int		MakePlist_InsertTrack(Itdb_Track *track, plist_t *outplist);
	int		MakePlist_InsertArtist(Itdb_Artist *artist, plist_t *outplist);
	int		MakePlist_InsertAlbum(Itdb_Album *album, plist_t *outplist);
	int		MakePlist_SendFileProgress(plist_t *plist, char *assetID, double OverallProgress, double AssetProgress);
	int		MakePlist_SendFileComplete(plist_t *plist, char *assetID, char *assetPath);
	int		MakePlist_DeleteMediaSync(guint64 primary_playlist_id, guint64 itdb_id, std::vector<TrackIDsInfo *> delTracksIDInfo, int revision, plist_t *outplist);
	int		MakePlist_DeleteTracksAndPlaylistsSync(guint64 primary_playlist_id, guint64 itdb_id, std::vector<TrackIDsInfo *> delTracksIDInfo, std::vector<guint64> delPlaylistIDs, int revision, plist_t *outplist);
	int		MakePlist_PlaylistAddMediaSync(guint64 primary_playlist_id, guint64 itdb_id, guint64 playlist_id, gchar *playlist_name, int revision, plist_t *outplist, bool is_hidden = false);
	int		MakePlist_PlaylistDeleteMediaSync(guint64 primary_playlist_id, guint64 itdb_id, guint64 playlist_id, int revision, plist_t *outplist);
	int		MakePlist_UpdatePlaylistSync(UpdatePlaylistSyncPlistInfo *pSyncBaseData, plist_t *outplist);
	int		MakePlist_SyncFinish(plist_t *out_list);
	int		MakePlist_FinishedSync(int syncMediaID, plist_t *outplist);
	int		MakePlist_AddFileIndexCamera(int nIndex, int nCurAdd, int nTotal, plist_t *outplist);

	//plist info read functions
	int		FromPlist_GetDeviceMediaIDandGrappa(plist_t node, DWORD* OUT nIDMediaSync, VOID ** OUT pMediaGrappa, DWORD* OUT nlenGrappa);
	int		FromPlist_GetAssetID_MediaData(plist_t node, char **dataClass, char **outVal);
	//int		FromPlist_GetAssetID_Data(plist_t node, char **outVal);
	int		FromPlist_GetAssetID_Photo(plist_t node);
	int		FromPlist_GetAssetID_Media_ForDelete(plist_t node, char **outVal);
	
	int		FromPlist_IsSyncFinished(plist_t node);
	int		FromPlist_IsSigData(plist_t node, int nCount);
	bool	GetPlistCFString(__CFDictionary *strVal, char *dicTitle, char *cmpContent, int nNode = 0);
	bool	IsAbleToRead();
	bool	iCloudIsUsed(char *dicTitle);
	bool	ResetTetheredSync(char *subTitle);
	
	int		CopyDBFileToTemp(char* IN pathInDevice, char* OUT pathInTemp);

	int		ReadSqlDB(bool bFirst = true);
	int		SyncWithSqlDB();
	int		SyncPlaylistWithSqlDB();
	int		SyncTrackWithSqlDB();
	int		SyncAlbumWithSqlDB();
	int		SyncArtistWithSqlDB();

	int		LoadItdb();
	int		LoadMediaData(bool bForce = false);

	int		ApplyDBToDevice(char *sourcePath, char *devicePath);

	// app related
	int		loadUserData(void);

	// app related

	int		LoadAppData();
	int			LoadAppList();
	int			FindAppName();
	int			GetLoadIcon();

	int		ExportApp(char *bundleID, char *dstPCPath, FILE *fp = NULL);
	int			ArchiveApp(char *bundleID, int *status);
	int			RemoveArchive(char *bundleID);

	int		InstallApp(char* appPath, FILE *fp = NULL, __int64 offset = 0, __int64 sizeApp = 0);
	int			InstallPackage(char* pathIpa);

	int		UninstallApp(char* bundleID);

	int		UninstallAllApps();

	int		LoadVoiceMemoData();
	int		ExportVoiceMemo(char *devicePath, char *pcPath);
	int		DeleteVoiceMemo(vector<char*>& vmPaths, BOOL *);
	int		AddVoiceMemo(vector<char*>& audioFiles, BOOL *arrayResults);
	int		RestoreVoiceMemos(char *restoreFile, VOICEMEMO_HEADER* pVoiceMemoHeader);

	char*	getPhotoLibUUID();
	char*	getLibraryID();

	plist_t GetPhotoLibrary(const vector<PhotoEntity>& arrPhotos, const vector<AlbumEntity>& arrAlbums, char *photoLibID);
	int		Thumbnail(const CUuid& uuid, plist_t *out_list);
	plist_t GetAlbumPlist(const AlbumEntity& albumInfo, uint32_t subclass);

	CUuid	new_photo_uuid() const;
	CUuid	new_album_uuid() const;
	bool	is_new_uuid(const CUuid& uuid) const;

	plist_t browseData();
	int		hostInfo(plist_t *out_list);
	

	//CIS
	int		MakePhotoMultiThumbfile(const WCHAR * photofile, CUuid & uuid, string *muiltthumbfile);

	int		MakeThumbImage(Bitmap * orgfile, DWORD thumbtype, string & retarray);
	WORD	RGB24to16(Color clr);
	bool	IsReadyForSync(plist_t node);
	bool	IsSyncAllowed(plist_t node);
	bool	IsIdleExit(plist_t node);

	int		IsExistMobileApp(BOOL* bExistApp, HSOCKET *hSockApp, char *bundleID);

	int		SendVendDocToMA(HSOCKET hSock, BOOL* bStatusRunning);

	int		LoadCameraData();
	int		AddCameraRollItems(std::vector<char *>& itemNames, CAMERA_HEADER *camHeader = NULL, FILE *fp = NULL);
	//int		AddCameraRollItems(int nPhotos, char **itemNames, CAMERA_HEADER *camHeader = NULL, FILE *fp = NULL);
	bool	DeleteCameraRollItems(std::vector<wchar_t *>& itemNames);
	bool	ExportCameraRollItems(std::vector<char *> itemNames, char *savePath);
	
	bool	BackupCameraRollItems(char *savePath);
	
	//status print
	void	PrintStatusString(char *sz);
	
	bool	m_bDeleteCamera;

public:
	AppData			*apps;
	ContactsData	*contacts;
	NotesData		*notes;
	CalendarData	*calendar;
	SMSData			*sms;
	CallHistoryData	*callhis;
	MusicData		*musics;
	VideoData		*videos;
	PhotoData		*photos;
	CameraData		*cameras;
	PlayListData	*playlists;
	VoiceMemoData	*voicememos;	

	bool			m_bExistVoiceMemo;
		
	MediaDBMgr		*m_pMediaDBMgr;
	ItdbManager		*m_pItdbManagerByML;
	ItdbManager		*m_pRItdbManager;


	ULONG_PTR		m_gdiplusToken;//CIS for GDI+ 
	DWORD			m_GrappaCKey;
	unsigned __int64		m_LibraryID;

	// media, photo
	HSOCKET		m_sk_atc;
	bool			StartServiceAtc();
	bool			FinishServiceAtc();

	int				SendPlistMsgAtc(plist_t plistSnd);
	int				RecvPlistMsgAtc(plist_t *plistRcv);
	int				RecvPlistMsgAtcWithCheckSyncFinishPlist(plist_t *plistRcv);

	// data (contact, note...)
	HSOCKET		m_sk_mobile;
	bool			StartServiceMobileSync();
	bool			FinishServiceMobileSync();
	int				MobileSyncThreadFunc();
	
	int				SendPlistMsgMS(plist_t plistSnd);
	int				RecvPlistMsgMS(plist_t *plistRcv);

	// App installation
	HSOCKET		m_sk_installation;
	bool			StartServiceInstallation();
	bool			FinishServiceInstallation();
	int				InstallationThreadFunc();

	int				SendPlistMsgInstall(plist_t plistSnd);
	int				RecvPlistMsgInstall(plist_t *plistRcv);

	HSOCKET		m_sk_springboard;
	bool			StartServiceSpringBoard();
	bool			FinishServiceSpringBoard();
	int				SpringBoardThreadFunc();

	int				SendPlistMsgSpringBoard(plist_t plistSnd);
	int				RecvPlistMsgSpringBoard(plist_t *plistRcv);


	// thread for socket
	
	HANDLE			m_hThread;
	std::vector<plist_t>	*m_arrayPlistRecv;
	int				m_stateRecv;
	CRITICAL_SECTION	m_csSock;

	int				SockThreadFunc(HSOCKET hSock, bool bigEndian);
	int				GetFirstRecvMsg(plist_t *plist);
	void			ClearRecvPlist();

	int				KillSockThread();


	int				exchangeInt(int a);
	int				SendMsgMobile(uint32_t socket, plist_t _node, bool bigEndian = false);
	int				RecvMsgMobile(uint32_t socket, plist_t * _node, bool bigEndian = false);






	int				SendPlistMsgLE(HSOCKET hSock, plist_t plistSend);
	int				RecvPlistMsgLE(HSOCKET hSock, plist_t *plistRecv);

	int	m_rjwTest;

	bool GetAllList(__CFDictionary *strVal, int nNode = 0);
	void AllFindService();
	void FindAllDict(char *strService);

public: // ...
	void GetLoadStatus(WORKINGINFO *status);

	int LoadToDevice(WCHAR *sqlDBPath);
	int LoadToDevice_Notes(sqlite3 *sqlDB);
	int LoadToDevice_Musics(sqlite3 *sqlDB);
	int LoadToDevice_Videos(sqlite3 *sqlDB);
	int LoadToDevice_Photos(sqlite3 *sqlDB);
	int LoadToDevice_Apps(sqlite3 *sqlDB);

	int LoadToDevice_Contacts(sqlite3 *sqlDB);
	int AddEmailEntityToContact(sqlite3 *sqlDB, int contactID, char *keyContact, ContactsData *contactData);
	int AddPhoneNumEntityToContact(sqlite3 *sqlDB, int contactID, char *keyContact, ContactsData *contactData);

	int ReadFromDevice(WCHAR *sqlDBPath, WCHAR *dataPath);

	bool CheckTableContacts(sqlite3 *sqlDB);
	int ReadFromDevice_Contacts(sqlite3 *sqlDB);
	bool CheckTableEmailAddress(sqlite3 *sqlDB);
	int ReadEmailEntityToDB(sqlite3 *sqlDB, ContactsData *contactData);
	bool CheckTablePhoneno(sqlite3 *sqlDB);
	int ReadPhoneNumEntityToDB(sqlite3 *sqlDB, ContactsData *contactData);

	bool CheckTableNote(sqlite3 *sqlDB);
	int ReadFromDevice_Notes(sqlite3 *sqlDB);

	bool CheckTableMusicTrack(sqlite3 *sqlDB);
	int ReadFromDevice_Musics(sqlite3 *sqlDB, WCHAR *dataPath);

	bool CheckTableMovie(sqlite3 *sqlDB);
	int ReadFromDevice_Movie(sqlite3 *sqlDB, WCHAR *dataPath);

	bool CheckTableImage(sqlite3 *sqlDB);
	int ReadFromDevice_Image(sqlite3 *sqlDB, WCHAR *dataPath);

	bool CheckTableSMS(sqlite3 *sqlDB);
	int ReadFromDevice_SMS(sqlite3 *sqlDB);
	int MainAddSMStoDB(sqlite3 *sqlDB, int n_id);

	int AddOneItemSMS(sqlite3 *sqlDB, int _id, char *FromMSISDN, char *ToMSISDN, char *SMSCopy, double DateSent, double DateReceived, double DateRead, int isSent);

	bool CheckTableApp(sqlite3 *sqlDB);
	int ReadFromDevice_App(sqlite3 *sqlDB, WCHAR *dataPath);

	WORKINGINFO	m_StatusWorking;

	FLAGS_SELECTEDTOREAD m_flagsRead;

public:
	wchar_t *m_loadSqlPath;
	wchar_t *m_dataPath;

public:
	int		ReadCountsFromDevice(TOTALCOUNTSINFO *countsInfo);
	int		GetCountContact(int *nCount);
	int			GetQuickRecieveContact(int *nContacts);

	int		GetCountApps(int *nApps);
	int		GetCountMedia(int *nMusics, int *nVideos);
	int		GetCountCamera(int *nVideos, int *nPhotos);
	int		GetCountPhoto(int *nPhotos);
	int		GetCountNotes(int *nCount);
	int		GetCountSms(int *nSms);
};

#endif /*_MOBILEDEV_WRAPPER_HEADER_*/
