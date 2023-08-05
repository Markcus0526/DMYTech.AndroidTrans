#include "StdAfx.h"
#include "iOSDevice.h"

#include "MiscUtils.h"
#include "GetCountsInfoTask.h"
#include "BackupTask.h"
CiOSDevice::CiOSDevice(void **ppDev)
{
	m_deviceType = DEVICE_IOS;

	m_szStatus = NULL;
	m_pSzStatus = &m_szStatus;

	m_Device = ppDev;
	//connectToApp()
	//backupDevice();
}


CiOSDevice::~CiOSDevice(void)
{
}

// Device Model Detail: "iPhone4,1"
// Device Model: "iPhone 4S"
// Device Name: "RyuCJ"
// Hardware Model: "N94AP"
// Device Color: "black"
// Region Info: "LL/A"
// CPU Architecture: "armv7f"
// Bluetooth Address: "60:c5:47:2b:1c:f9"
// Activation State: "Activated"
// MLB Serial No: "C07138103XYDJP1A"
// SIM Status: "kCTSIMSupportSIMStatusNotInserted"
// Device Class: "iPhone"
// Device Model Number: "MD276"
// Device Product Type: "iPhone4,1"
// Device Firmware Version: "7.1.2"
// Device Firmware Version 1: "iBoot-1940.10.58"
// Device Serial: "C39GFL0GDTF9"
// Device WIFI Address: "60:c5:47:2b:1c:f8"
// Device Unique Device ID: "011d2e414870cc7756be4b497afcab7c2f8b0ed9"
// Device Build Version: "11D257"
// IMEI: "990000870069178"
// Mobile Subscriber NetworkCode: "VZW"
// Unique Chip ID: "3132105751855"
// Base Band Version: "5.2.00"
// Device ID Char: "011d2e414870cc7756be4b497afcab7c2f8b0ed9"
CString CiOSDevice::getDeviceID()
{
	return CString(getDeviceUniqueID());
}

CString CiOSDevice::getVendor()
{
	return _T("apple");
}

CString CiOSDevice::getModel()
{
	char *cszDeviceModel = getDeviceModel();

	CStringW szDeviceModelW = CA2W((char*)cszDeviceModel, CP_UTF8);
	CString szDeviceModel = CW2T(szDeviceModelW);

	return szDeviceModel;
}

CString CiOSDevice::getDisplayName()
{
	CString szDisplayName;

	char *cszDeviceName = getDeviceName();
	char *cszDeviceModel = getDeviceModel();

	CStringW szDeviceNameW = CA2W((char*)cszDeviceName, CP_UTF8);
	CString szDeviceName = CW2T(szDeviceNameW);

	CStringW szDeviceModelW = CA2W((char*)cszDeviceModel, CP_UTF8);
	CString szDeviceModel = CW2T(szDeviceModelW);

	szDisplayName.Format(_T("%s: %s"), szDeviceName, szDeviceModel);

	return szDisplayName;
}

void CiOSDevice::getContactsCountAsync()
{

}

void CiOSDevice::getSmsCountAsync()
{
	TOTALCOUNTSINFO totalCountInfo;
	ReadCountsFromDevice(&totalCountInfo);
	m_nSmsCount=totalCountInfo.nSms;
	m_nMusicsCount=totalCountInfo.nMusics;
	m_nPhotosCount=totalCountInfo.nPhotos;
	m_nVideosCount=totalCountInfo.nVideos;
	m_nAppsCount=totalCountInfo.nApps;
	m_pGetCountsInfoTask->PostThreadMessage(MSG_PHOTO_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nPhotos);
	m_pGetCountsInfoTask->PostThreadMessage(MSG_SMS_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nSms);
	m_pGetCountsInfoTask->PostThreadMessage(MSG_CONTACT_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nContacts);
	m_pGetCountsInfoTask->PostThreadMessage(MSG_VIDEO_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nVideos);
	m_pGetCountsInfoTask->PostThreadMessage(MSG_MUSIC_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nMusics);
	m_pGetCountsInfoTask->PostThreadMessage(MSG_APP_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nApps);

	// added by RyuCJ. 2014.12.15
	m_pGetCountsInfoTask->PostThreadMessage(MSG_CALLLOG_COUNT_DEV, (WPARAM)0, (LPARAM)0);

	//m_pGetCountsInfoTask->PostThreadMessage(MSG_PHOTO_COUNT_DEV, (WPARAM)0, (LPARAM)totalCountInfo.nPhotos);
	return;
}

void CiOSDevice::getCallLogsCountAsync()
{
	
}

void CiOSDevice::getPhotosCountAsync()
{

}

void CiOSDevice::getMusicCountAsync()
{
	//int a,b;
	//GetCountMedia(&a,&b);
}

void CiOSDevice::getVideosCountAsync()
{

}

void CiOSDevice::getAppsCountAsync()
{

}

void CiOSDevice::backupContactsAsync()
{
	ExportAddressBook();
}

void CiOSDevice::backupSmsAsync()
{
	//UCHAR
	char* smsdata=ExportSMS();
	STBackupSmsData *pData = new STBackupSmsData;
	pData->nRetCode = 0;
	pData->nDataType = 0;
	pData->nCurPacketNo = 1;
	pData->nTotalPacketCount = 1;
	pData->nDataLen = strlen(smsdata);//pSgdtPacket->getRspDataLen();
	pData->pData = (UCHAR*)smsdata;//malloc(pData->nDataLen);
	m_pBackupTask->PostThreadMessage(MSG_BACKUP_SMS_PROGRESS, (WPARAM)pData, (LPARAM)0);
	m_pBackupTask->PumpMessage();
	while(pData->bBusy)
		Sleep(1);
	//memcpy ( pData->pData, pSgdtPacket->getRspDataBuf(), pData->nDataLen);
	return;
}

void CiOSDevice::backupCallLogsAsync()
{

}

void CiOSDevice::backupPhotosAsync()
{
	int n=photos->getCount();
	char* filename;
	char* albumname;
	char* directory;
	std::string path;
	CDllsWrapper* dllwrapper=CDllsWrapper::getDllsWrapper();
	STBackupPhotosData *pData = new STBackupPhotosData;
	for (int i = 0; i < n; i ++)
	{
		filename=photos->m_arrPhotos[i].getFileName();
		
		albumname="All photos";
		directory=photos->m_arrPhotos[i].getDirectory();
		path=directory;
		path+="/";
		path+=filename;
		
		//FILE *fp = utf8_fopen("d:\\call_history.db", "wb");
		//COND_RETURN ( !fp, false );
		ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};
		AFCFileRef ref = 0;
		//COND_RETURN_ERRCODE(!fp, ERR_INVALID_PARAM);

		AFCConnectionRef refConn=NULL;
		if ( !refConn )
			refConn = m_AfcConnection;
		
		if ( dllwrapper->AFCFileRefOpen( refConn, (char*)path.c_str(), 1, &ref) )
		{
			goto aa;
		}

		CFIndex fIndex = 0;
		if ( retCode.afcError = GetDeviceFileSize(ref, &fIndex, refConn) )
		{
			retCode.mainError = ERR_DEVIO;
			dllwrapper->AFCFileRefClose(refConn, ref);
			goto aa;
		}

		UInt32 nCount = DetermineSizeOnePacket(fIndex);
		char *aContent = NULL;
		aContent = (char*)malloc((size_t)(nCount + 1));

		CFIndex nReadSize = 0;
		int nCurFileNo=0;
		int nTotalPacketCount=0;
		if (fIndex==0)
			nTotalPacketCount=1;
		else if (fIndex % (CFIndex)nCount==0)
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount);
		else
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount+1);
		while(nReadSize < fIndex)
		{
			if ( retCode.afcError = dllwrapper->AFCFileRefRead(refConn, ref, aContent, &nCount) )
				break;
			nCurFileNo++;
			pData->nRetCode = 0;
			pData->nCurFileNo=i+1;
			pData->nCurPacketNo=nCurFileNo;
			pData->nTotalFileCount=n;
			pData->nTotalPacketCount=nTotalPacketCount;
			pData->szAlbum=albumname;
			pData->szFileName=filename;
			pData->nDataLen=nCount;
			pData->bBusy=true;
			
			pData->pData = (UCHAR*)aContent;//malloc(pData->nDataLen);
			
			m_pBackupTask->PostThreadMessage(MSG_BACKUP_PHOTOS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			m_pBackupTask->PumpMessage();
			while(pData->bBusy)
				Sleep(1);
			
			nReadSize += (CFIndex)nCount;	

			if ( !nCount )	break;
		}

		SAFE_FREE(aContent);

		if ( nReadSize != fIndex )
		{
			goto aa;
		}
		
		retCode.afcError = dllwrapper->AFCFileRefClose(refConn, ref);
		
aa:
		continue;
	}
	return;
	//musics->m_entities.
}

void CiOSDevice::backupMusicAsync()
{
	
	int n=musics->getCount();
	char* filename;
	char* albumname;
	char* path;
	CDllsWrapper* dllwrapper=CDllsWrapper::getDllsWrapper();
	STBackupMusicData *pData = new STBackupMusicData;
	for (int i = 0; i < n; i ++)
	{
		filename=musics->m_entities[i]->GetFileName();
		albumname=musics->m_entities[i]->GetAlbumName();
		path=musics->m_entities[i]->GetFilePath();
		//FILE *fp = utf8_fopen("d:\\call_history.db", "wb");
		//COND_RETURN ( !fp, false );
		ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};
		AFCFileRef ref = 0;
		//COND_RETURN_ERRCODE(!fp, ERR_INVALID_PARAM);

		AFCConnectionRef refConn=NULL;
		if ( !refConn )
			refConn = m_AfcConnection;
		
		if ( dllwrapper->AFCFileRefOpen( refConn, path, 1, &ref) )
		{
			goto aa;
		}

		CFIndex fIndex = 0;
		if ( retCode.afcError = GetDeviceFileSize(ref, &fIndex, refConn) )
		{
			retCode.mainError = ERR_DEVIO;
			dllwrapper->AFCFileRefClose(refConn, ref);
			goto aa;
		}

		UInt32 nCount = DetermineSizeOnePacket(fIndex);
		char *aContent = NULL;
		aContent = (char*)malloc((size_t)(nCount + 1));

		CFIndex nReadSize = 0;
		int nCurFileNo=0;
		int nTotalPacketCount=0;
		if (fIndex==0)
			nTotalPacketCount=1;
		else if (fIndex % (CFIndex)nCount==0)
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount);
		else
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount+1);
		while(nReadSize < fIndex)
		{
			if ( retCode.afcError = dllwrapper->AFCFileRefRead(refConn, ref, aContent, &nCount) )
				break;
			nCurFileNo++;
			pData->nRetCode = 0;
			pData->nCurFileNo=i+1;
			pData->nCurPacketNo=nCurFileNo;
			pData->nTotalFileCount=n;
			pData->nTotalPacketCount=nTotalPacketCount;
			pData->nType = 0;
			pData->szAlbum=albumname;
			pData->szFileName=filename;
			pData->nDataLen=nCount;
			pData->bBusy=true;
			
			pData->pData = (UCHAR*)aContent;//malloc(pData->nDataLen);
			
			m_pBackupTask->PostThreadMessage(MSG_BACKUP_MUSIC_PROGRESS, (WPARAM)pData, (LPARAM)0);
			m_pBackupTask->PumpMessage();
			while(pData->bBusy)
				Sleep(1);
			/*
			if ( fwrite(aContent, 1, nCount, fp) < nCount )
			{
				retCode.mainError = ERR_LOW_DISKSPACE;
				g_pDllsWrapper->AFCFileRefClose(refConn, ref);
				SAFE_FREE(aContent);
				goto aa;
			}*/
			nReadSize += (CFIndex)nCount;	

			if ( !nCount )	break;
		}

		SAFE_FREE(aContent);

		if ( nReadSize != fIndex )
		{
			goto aa;
		}

		retCode.afcError = dllwrapper->AFCFileRefClose(refConn, ref);
aa:
		continue;
	}
	return;
	//musics->m_entities.
}

void CiOSDevice::backupVideosAsync()
{
	
	int n=videos->getCount();
	char* filename;
	char* albumname;
	char* path;
	CDllsWrapper* dllwrapper=CDllsWrapper::getDllsWrapper();
	STBackupVideosData *pData = new STBackupVideosData;
	for (int i = 0; i < n; i ++)
	{
		filename=videos->m_entities[i]->GetFileName();
		albumname=videos->m_entities[i]->GetAlbumName();
		path=videos->m_entities[i]->GetFilePath();
		//FILE *fp = utf8_fopen("d:\\call_history.db", "wb");
		//COND_RETURN ( !fp, false );
		ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};
		AFCFileRef ref = 0;
		//COND_RETURN_ERRCODE(!fp, ERR_INVALID_PARAM);

		AFCConnectionRef refConn=NULL;
		if ( !refConn )
			refConn = m_AfcConnection;
		
		if ( dllwrapper->AFCFileRefOpen( refConn, path, 1, &ref) )
		{
			goto aa;
		}

		CFIndex fIndex = 0;
		if ( retCode.afcError = GetDeviceFileSize(ref, &fIndex, refConn) )
		{
			retCode.mainError = ERR_DEVIO;
			dllwrapper->AFCFileRefClose(refConn, ref);
			goto aa;
		}

		UInt32 nCount = DetermineSizeOnePacket(fIndex);
		char *aContent = NULL;
		aContent = (char*)malloc((size_t)(nCount + 1));

		CFIndex nReadSize = 0;
		int nCurFileNo=0;
		int nTotalPacketCount=0;
		if (fIndex==0)
			nTotalPacketCount=1;
		else if (fIndex % (CFIndex)nCount==0)
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount);
		else
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount+1);
		while(nReadSize < fIndex)
		{
			if ( retCode.afcError = dllwrapper->AFCFileRefRead(refConn, ref, aContent, &nCount) )
				break;
			nCurFileNo++;
			pData->nRetCode = 0;
			pData->nCurFileNo=i+1;
			pData->nCurPacketNo=nCurFileNo;
			pData->nTotalFileCount=n;
			pData->nTotalPacketCount=nTotalPacketCount;
			pData->szAlbum=albumname;
			pData->szFileName=filename;
			pData->nDataLen=nCount;
			pData->bBusy=true;
			
			pData->pData = (UCHAR*)aContent;//malloc(pData->nDataLen);
			
			m_pBackupTask->PostThreadMessage(MSG_BACKUP_VIDEOS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			m_pBackupTask->PumpMessage();
			while(pData->bBusy)
				Sleep(1);
			
			nReadSize += (CFIndex)nCount;	

			if ( !nCount )	break;
		}

		SAFE_FREE(aContent);

		if ( nReadSize != fIndex )
		{
			goto aa;
		}

		retCode.afcError = dllwrapper->AFCFileRefClose(refConn, ref);
aa:
		continue;
	}
	return;
	//musics->m_entities.
}
#define COMPLETE_ARCHIVE	1
#define ALREADY_ARCHIVE	    2

void CiOSDevice::backupAppsAsync()
{
	int n=apps->getCount();
	char filename[MAX_FNAME];
	char path[4096];
	char* bundleID;
	CDllsWrapper* dllwrapper=CDllsWrapper::getDllsWrapper();
	STBackupAppsData *pData = new STBackupAppsData;
	if ( !StartServiceInstallation() )	return;
	
	for (int i = 0; i < n; i ++)
	{
		//filename="1.ipa";
		///////================================== Archive App =========================================//////////
		//filename=apps->m_entities[i]->GetName();
		//path=apps->m_entities[i]->GetFilePath();
		bundleID=apps->m_entities[i]->GetCFBundleIdentifier();
		sprintf(filename, "%s.ipa", bundleID);
		//goto aa;
		int statusArchive = 0;
		ArchiveApp(bundleID, &statusArchive);

		if ( statusArchive == ALREADY_ARCHIVE )
		{
			RemoveArchive(bundleID);
			ArchiveApp(bundleID, &statusArchive);
		}

		if (statusArchive != COMPLETE_ARCHIVE)
			continue;
		//=========================================== read archive file =============================================//
		/*
		char srcPath[MAX_FNAME];
		sprintf(srcPath, "/ApplicationArchives/%s.zip", bundleID);
		char dstPath[MAX_FNAME];
		sprintf(dstPath, "d:\\1.ipa");
		if ( !ReadToDestPathFromDevice(srcPath, dstPath) )
		{
			continue;
		}
		*/
		sprintf(path, "/ApplicationArchives/%s.zip", bundleID);	
		ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};
		AFCFileRef ref = 0;
		AFCConnectionRef refConn=NULL;
		if ( !refConn )
			refConn = m_AfcConnection;

		if ( dllwrapper->AFCFileRefOpen( refConn, path, 1, &ref) )
		{
			goto aa;
		}

		CFIndex fIndex = 0;
		if ( retCode.afcError = GetDeviceFileSize(ref, &fIndex, refConn) )
		{
			retCode.mainError = ERR_DEVIO;
			dllwrapper->AFCFileRefClose(refConn, ref);
			goto aa;
		}

		UInt32 nCount = DetermineSizeOnePacket(fIndex);
		char *aContent = NULL;
		aContent = (char*)malloc((size_t)(nCount + 1));

		CFIndex nReadSize = 0;
		int nCurFileNo=0;
		int nTotalPacketCount=0;
		if (fIndex==0)
			nTotalPacketCount=1;
		else if (fIndex % (CFIndex)nCount==0)
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount);
		else
			nTotalPacketCount=(int)(fIndex /(CFIndex)nCount+1);
		while(nReadSize < fIndex)
		{
			if ( retCode.afcError = dllwrapper->AFCFileRefRead(refConn, ref, aContent, &nCount) )
				break;
			nCurFileNo++;
			pData->nRetCode = 0;
			pData->nCurFileNo=i+1;
			pData->nCurPacketNo=nCurFileNo;
			pData->nTotalFileCount=n;
			pData->nTotalPacketCount=nTotalPacketCount;
			pData->szFileName=filename;
			pData->nDataLen=nCount;
			pData->bBusy=true;

			pData->pData = (UCHAR*)aContent;//malloc(pData->nDataLen);

			m_pBackupTask->PostThreadMessage(MSG_BACKUP_APPS_PROGRESS, (WPARAM)pData, (LPARAM)0);
			m_pBackupTask->PumpMessage();
			while(pData->bBusy)
				Sleep(1);

			nReadSize += (CFIndex)nCount;	

			if ( !nCount )	break;
		}
		SAFE_FREE(aContent);
		if ( nReadSize != fIndex )
		{
			goto aa;
		}
		retCode.afcError = dllwrapper->AFCFileRefClose(refConn, ref);
		RemoveArchive(bundleID);
aa:
		continue;
			
	}
	return;
}

void CiOSDevice::exitCurrentJob()
{

}

void CiOSDevice::restoreContactsAsync(CMyBackupPackage *i_pPkg)
{

}

void CiOSDevice::restoreSmsAsync(CMyBackupPackage *i_pPkg)
{

}

void CiOSDevice::restoreCallLogsAsync(CMyBackupPackage *i_pPkg)
{

}

void CiOSDevice::restorePhotosAsync(CMyBackupPackage *i_pPkg)
{
	/*
	BOOL bRet = TRUE;
	vector<char*> arrPhotos;
	CUuid uuid;

	int nPhotosCount = p->m_nPhotosCount;
	CArray<STPhotoItem> *arrPhotoItems = pAndroidDevice->m_arrPhotoItems;

	if (nPhotosCount > 0)
	{
		uuid = findUuid(AlbumUuid);
		int nRet = ERR_OK;
		if (uuid.isValid())
			AGAIN_RUN_INVALID_SOCKET(AddPhoto(uuid, arrPhotos, tempArray))
	}

	m_nPhotosCount = i_pPkg->getPhotosCount();
	m_arrPhotoItems = new CArray<STPhotoItem>;
	m_arrPhotoItems->Append(i_pPkg->getPhotoItems());

	CAndroidDevice *pAndroidDevice = (CAndroidDevice *)lParam;

	int nPhotosCount = pAndroidDevice->m_nPhotosCount;
	CArray<STPhotoItem> *arrPhotoItems = pAndroidDevice->m_arrPhotoItems;

	for ( int i=0; i<nPhotosCount; i++ ) {
		STPhotoItem photoItem = arrPhotoItems->GetAt(i);

		CFile filePhoto;

		BOOL bRet = filePhoto.Open(photoItem.szPath, CFile::modeRead|CFile::typeBinary);
		if ( bRet == FALSE ) {
			return 0;
		}

		int nDataSegSize = CPpdtPacket::getDataSegSize(PACKET_TYPE_REQ);
		int nCurPacketNo = 1;
		UINT64 llLeftLen = filePhoto.GetLength();
		int nTotalPacketCount = (int)ceil((double)llLeftLen/nDataSegSize);
		UCHAR *bufRead = (UCHAR*) malloc(nDataSegSize);

		while ( nCurPacketNo <= nTotalPacketCount ) {
			// calculate the data size to be sent
			int nToBeSent = (llLeftLen>nDataSegSize) ? nDataSegSize : llLeftLen;

			// read data
			filePhoto.Read(bufRead, nToBeSent);

			// build a new packet
			CPpdtPacket *pPpdtPacket = new CPpdtPacket(PACKET_TYPE_REQ, nToBeSent);

			pPpdtPacket->setReqCurFileNo(i+1);
			pPpdtPacket->setReqTotalFileCount(nPhotosCount);
			pPpdtPacket->setReqAlbum(photoItem.szAlbum);
			pPpdtPacket->setReqFileName(filePhoto.GetFileName());
			pPpdtPacket->setReqCurPacketNo(nCurPacketNo);
			pPpdtPacket->setReqTotalPacketCount(nTotalPacketCount);
			pPpdtPacket->setReqDataBuf(bufRead, nToBeSent);

			pAndroidDevice->sendPacket(pPpdtPacket);

			STRestorePhotosData *pRestorePhotosData = pAndroidDevice->m_pRestorePhotosData;
			while (TRUE)
			{
				if (pAndroidDevice->m_pRestorePhotosData != NULL && 
					pAndroidDevice->m_pRestorePhotosData->nCurFileNo == i+1 &&
					pAndroidDevice->m_pRestorePhotosData->nTotalFileCount == nPhotosCount &&
					pAndroidDevice->m_pRestorePhotosData->nCurPacketNo == nCurPacketNo &&
					pAndroidDevice->m_pRestorePhotosData->nTotalPacketCount == nTotalPacketCount)
				{			
					pAndroidDevice->m_pRestoreTask->onRestorePhotosProgress((WPARAM)pAndroidDevice->m_pRestorePhotosData, (LPARAM)0);
					delete pRestorePhotosData;
					break;
				}
				Sleep(SEND_DELAY_MS);
			}

			delete pPpdtPacket;

			// next turn
			nCurPacketNo ++;
			llLeftLen -= nToBeSent;
		}

		free(bufRead);

		filePhoto.Close();
	}

	*/
}

void CiOSDevice::restoreMusicAsync(CMyBackupPackage *i_pPkg)
{

}

void CiOSDevice::restoreVideosAsync(CMyBackupPackage *i_pPkg)
{

}

void CiOSDevice::restoreAppsAsync(CMyBackupPackage *i_pPkg)
{

}

void CiOSDevice::eraseDeviceAsync()
{

}
