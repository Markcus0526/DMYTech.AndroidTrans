

#include "stdafx.h"
#include "CameraData.h"
#include "CommonFunctions.h"

#define DEVPHOTO_PATH_LEN	100

/* ========== Photo Entity =========== */
CameraEntity::CameraEntity()
{
	filename = NULL;
	directory = NULL;
	extStr = NULL;
	strTime = NULL;
	strSize = NULL;
}

CameraEntity::~CameraEntity() {
	SAFE_FREE(filename);
	SAFE_FREE(directory);
	SAFE_FREE(extStr);
	SAFE_FREE(extStr);
	SAFE_FREE(strSize);
}


CameraEntity& CameraEntity::operator = (CameraEntity& org)
{
	setFileName(org.getFileName());
	setFullPath(org.getFullPath());
	setExtStr(org.getExtStr());
	setSize(org.getSize());
	setTime(org.getTime());
	return *this;
}

void CameraEntity::setFileName(char *fName)
{
	SAFE_FREE(filename);
	filename = strdup(fName);
}

char* CameraEntity::getFileName()
{
	return filename;
}

void CameraEntity::setFullPath(char *dir)
{
	SAFE_FREE(directory);
	directory = strdup(dir);
}

char* CameraEntity::getFullPath()
{
	return directory;
}

void CameraEntity::setExtStr(char *extstr)
{
	SAFE_FREE(extStr);
	extStr = strdup(extstr);
}

char* CameraEntity::getExtStr()
{
	return extStr;
}

void CameraEntity::setSize(char *ssize)
{
	SAFE_FREE(strSize);
	strSize = strdup(ssize);
}

char* CameraEntity::getSize()
{
	return strSize;
}

void CameraEntity::setTime(char *strtime)
{
	SAFE_FREE(strTime);
	strTime = strdup(strtime);
}

char* CameraEntity::getTime()
{
	return strTime;
}



/* =============================     Camera Data class     =============================== */
CameraData::CameraData()
{

}

CameraData::~CameraData()
{
	for ( int i = 0; i < m_arrEntities.size(); i++ )
		SAFE_DELETE(m_arrEntities[i]);
	m_arrEntities.clear();
}

void CameraData::Init()
{

}

void CameraData::Uninit()
{

}

void CameraData::AddEntity(CameraEntity *camFile)
{
	m_arrEntities.push_back(camFile);
}


uint32_t CameraData::getCount() 
{
	return m_arrEntities.size();
}

char* CameraData::GetFullPath(char* IN filename)
{

	for ( int i = 0; i < m_arrEntities.size(); i++ )
	{
		if ( strcmp(filename, m_arrEntities[i]->getFileName()) == 0 )
		{
			return m_arrEntities[i]->getFullPath();
		}
	}
	return NULL;
}

/* ====================================================================================== */

#include <Wia.h>

HRESULT ReadDeviceID( IWiaPropertyStorage *pWiaPropertyStorage, BSTR *pDevIDStr )
{
	if (NULL == pWiaPropertyStorage)
	{
		return E_INVALIDARG;
	}

	PROPSPEC PropSpec;
	PROPVARIANT PropVar;

	PropSpec.ulKind = PRSPEC_PROPID;
	PropSpec.propid = WIA_DIP_DEV_ID;

	HRESULT hr;

	hr = pWiaPropertyStorage->ReadMultiple( 1, &PropSpec, &PropVar );
	if (SUCCEEDED(hr))
	{
		if (VT_BSTR == PropVar.vt && pDevIDStr)
			*pDevIDStr = PropVar.bstrVal;
		FreePropVariantArray(1, &PropVar);
	}

	return hr;
}

HRESULT CreateWiaDevice( IWiaDevMgr *pWiaDevMgr, BSTR bstrDeviceID, IWiaItem **ppWiaDevice ) 
{
	//
	// Validate arguments
	//
	if (NULL == pWiaDevMgr || NULL == bstrDeviceID || NULL == ppWiaDevice)
	{
		return E_INVALIDARG;
	}

	//
	// Initialize out variables
	//
	*ppWiaDevice = NULL;

	//
	// Create the WIA Device
	//
	HRESULT hr = pWiaDevMgr->CreateDevice( bstrDeviceID, ppWiaDevice );

	//
	// Return the result of creating the device
	//
	return hr;
}


HRESULT CheckCorrectDevice( IWiaItem *pWiaItem, CameraData *camData, int *matchFilesNum )
{
	if (NULL == pWiaItem)
		return E_INVALIDARG;

	LONG lItemType = 0;
	HRESULT hr = pWiaItem->GetItemType( &lItemType );
	if (SUCCEEDED(hr))
	{
		if (lItemType & WiaItemTypeFolder || lItemType & WiaItemTypeHasAttachments)
		{
			IEnumWiaItem *pEnumWiaItem = NULL; 

			hr = pWiaItem->EnumChildItems( &pEnumWiaItem );
			if (SUCCEEDED(hr))
			{
				while (S_OK == hr)
				{
					IWiaItem *pChildWiaItem = NULL; 
					hr = pEnumWiaItem->Next( 1, &pChildWiaItem, NULL );

					if (S_OK == hr)
					{
						CheckCorrectDevice( pChildWiaItem, camData, matchFilesNum );
						pChildWiaItem->Release();
						pChildWiaItem = NULL;
					}
				}

				if (S_FALSE == hr)
				{
					hr = S_OK;
				}

				pEnumWiaItem->Release();
				pEnumWiaItem = NULL;
			}
		}
		else
		{
			IWiaPropertyStorage *pWiaPropertyStorage = NULL;
			HRESULT hr = pWiaItem->QueryInterface( IID_IWiaPropertyStorage, (void**)&pWiaPropertyStorage );
			if (SUCCEEDED(hr))
			{


				PROPSPEC PropSpec[2] = {0};
				PROPVARIANT PropVar[2] = {0};
				const ULONG c_nPropertyCount = sizeof(PropSpec)/sizeof(PropSpec[0]);

				PropSpec[0].ulKind = PRSPEC_PROPID;
				PropSpec[0].propid = WIA_IPA_ITEM_NAME;

				PropSpec[1].ulKind = PRSPEC_PROPID;
				PropSpec[1].propid = WIA_IPA_FULL_ITEM_NAME;

				hr = pWiaPropertyStorage->ReadMultiple( c_nPropertyCount, PropSpec, PropVar );
				char strUtf8[MAX_STR];
				//const char *strUtf8 = 
				get_utf8_from_unic((const WCHAR*)PropVar[0].bstrVal, strUtf8);

				for (int i = 0; i < (int)camData->getCount(); i ++)
					if (!strcmp(strUtf8, (const char*)camData->m_arrEntities[i]->getFileName()))
					{
						int incNum = *matchFilesNum;
						incNum ++;
						if (matchFilesNum)
							*matchFilesNum = incNum;
						break;
					}
			}
		}
	}

	if (camData->getCount() == *matchFilesNum)
		return S_OK;
	else 
		return S_FALSE;
}

HRESULT DeleteWiaItems( IWiaItem *pWiaItem, std::vector <wchar_t *> itemNames)
{
	if (NULL == pWiaItem)
		return E_INVALIDARG;

	LONG lItemType = 0;
	HRESULT hr = pWiaItem->GetItemType( &lItemType );
	if (SUCCEEDED(hr))
	{
		if (lItemType & WiaItemTypeFolder || lItemType & WiaItemTypeHasAttachments)
		{
			IEnumWiaItem *pEnumWiaItem = NULL; 
			hr = pWiaItem->EnumChildItems( &pEnumWiaItem );
			if (SUCCEEDED(hr))
			{
				while (S_OK == hr)
				{
					IWiaItem *pChildWiaItem = NULL; 
					hr = pEnumWiaItem->Next( 1, &pChildWiaItem, NULL );

					if (S_OK == hr)
					{
						DeleteWiaItems( pChildWiaItem, itemNames );
						pChildWiaItem->Release();
						pChildWiaItem = NULL;
					}
				}

				if (S_FALSE == hr)
				{
					hr = S_OK;
				}

				pEnumWiaItem->Release();
				pEnumWiaItem = NULL;
			}
		}
		else
		{
			IWiaPropertyStorage *pWiaPropertyStorage = NULL;
			HRESULT hr = pWiaItem->QueryInterface( IID_IWiaPropertyStorage, (void**)&pWiaPropertyStorage );
			if (SUCCEEDED(hr))
			{
				PROPSPEC PropSpec[2] = {0};
				PROPVARIANT PropVar[2] = {0};
				const ULONG c_nPropertyCount = sizeof(PropSpec)/sizeof(PropSpec[0]);

				PropSpec[0].ulKind = PRSPEC_PROPID;
				PropSpec[0].propid = WIA_IPA_ITEM_NAME;
				PropSpec[1].ulKind = PRSPEC_PROPID;
				PropSpec[1].propid = WIA_IPA_FULL_ITEM_NAME;

				hr = pWiaPropertyStorage->ReadMultiple( c_nPropertyCount, PropSpec, PropVar );

				for (int i = 0; i < (int)itemNames.size(); i ++)
					if (!_wcsicmp(PropVar[0].bstrVal, itemNames[i]) == 0)
					{
						pWiaItem->DeleteItem(0);
						break;
					}

			}
		}
	}

	return hr;
}

int DELTE_CAMERA_ROLL_XP(std::vector<wchar_t *> &itemNames, CameraData *camData)
{
	int nRet = ERR_DELETE_CAMERA;

	HRESULT hr;
	IWiaDevMgr *pWiaDevMgr = NULL;
	IWiaItem *pWiaDevice = NULL;
	IWiaDevMgr2 *pWiaDevMgr2 = NULL;
	IWiaItem2 *pWiaDevice2 = NULL;
	IEnumWIA_DEV_INFO *pWiaEnumDevInfo = NULL;
	BSTR	pDevIDStr;

	int nMatchFiles;

	CoInitializeEx(NULL, COINIT_MULTITHREADED);

	hr = CoCreateInstance( CLSID_WiaDevMgr, NULL, CLSCTX_LOCAL_SERVER, IID_IWiaDevMgr, (void**)&pWiaDevMgr );

	if (SUCCEEDED(hr))
	{
		hr = pWiaDevMgr->EnumDeviceInfo( WIA_DEVINFO_ENUM_LOCAL, &pWiaEnumDevInfo );

		if (SUCCEEDED(hr))
		{
			while (S_OK == hr)
			{
				IWiaPropertyStorage *pWiaPropertyStorage = NULL;

				hr = pWiaEnumDevInfo->Next( 1, &pWiaPropertyStorage, NULL );

				if (hr == S_OK)
				{
					pDevIDStr = NULL;
					ReadDeviceID(pWiaPropertyStorage, &pDevIDStr);

					if (pDevIDStr)
					{
						pWiaDevice = NULL;

						hr = CreateWiaDevice(pWiaDevMgr, pDevIDStr, &pWiaDevice);

						if (SUCCEEDED(hr))
						{
							nMatchFiles = 0;

							//OutPutStringToFile("Delete Camera");
							hr = CheckCorrectDevice(pWiaDevice, camData, &nMatchFiles);

							if (SUCCEEDED(hr))
							{
								//OutPutStringToFile("Delete Camera 1");
								DeleteWiaItems(pWiaDevice, itemNames);
								nRet = ERR_OK;
							}
						}
					}

					pWiaPropertyStorage->Release();
					pWiaPropertyStorage = NULL;
				}
			}

			if (S_FALSE == hr)
			{
				hr = S_OK;
			}

			pWiaEnumDevInfo->Release();
			pWiaEnumDevInfo = NULL;
		}
	
	}

	return nRet;
}

#include "PortableDeviceTypes.h"
#include <PortableDeviceApi.h>
#include <PortableDevice.h>  
#include <atlbase.h>

struct INFO_PORTABLE_DEVICE
{
	LPWSTR lpFileName;
	LPWSTR lpObjectName;
};

struct CAMERA_INSTANCES
{
	IPortableDevice			*pDevice;
	IPortableDeviceContent	*pContent;
	IPortableDeviceProperties *pProperties;
	std::vector<INFO_PORTABLE_DEVICE>	arrayCameraDeviceInfo;
};


BOOL RJW_CAMERA_DELETE_GetCCI_64DB00(CAMERA_INSTANCES *camInsts, char *serialNumber)
{
	char strUtf8[MAX_STR];
	IPortableDeviceValues	*pValues = NULL;
	LPWSTR pStrProp = NULL;

	IPortableDeviceManager*  deviceManager = NULL;
	IPortableDeviceValues* pClientInformation = NULL;
	IPortableDeviceKeyCollection* pKeys = NULL;

	DWORD num_of_devices = 0;
	DWORD *_idDevices = NULL; //new DWORD[num_of_devices];

	//CoInitializeEx(NULL, COINIT_MULTITHREADED);

	OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 0");
	HRESULT hrC = NULL;
	if ( SUCCEEDED(hrC = CoCreateInstance(CLSID_PortableDeviceManager, NULL, CLSCTX_INPROC_SERVER, IID_IPortableDeviceManager, (LPVOID*)(&deviceManager))) )
	{
		OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 1");
		deviceManager->RefreshDeviceList();
		if ( SUCCEEDED(deviceManager->GetDevices(NULL, &num_of_devices)) && num_of_devices > 0 )
		{
			OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 2");
			_idDevices = new DWORD[num_of_devices];
			memset(_idDevices, 0, num_of_devices * sizeof(DWORD));
			if ( SUCCEEDED(deviceManager->GetDevices((LPWSTR*)_idDevices, &num_of_devices)) )
			{
				OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 3");
				if ( SUCCEEDED(CoCreateInstance(CLSID_PortableDeviceFTM, NULL, CLSCTX_INPROC_SERVER, IID_IPortableDevice, (LPVOID*)&camInsts->pDevice)) )
				{
					OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 4");
					if ( SUCCEEDED(CoCreateInstance(CLSID_PortableDeviceValues, NULL, CLSCTX_INPROC_SERVER, IID_IPortableDeviceValues, (LPVOID*)&pClientInformation)) )
					{
						OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 5");
						pClientInformation->SetUnsignedIntegerValue(WPD_CLIENT_NAME, 0x20000);
						if ( SUCCEEDED(CoCreateInstance(CLSID_PortableDeviceKeyCollection, NULL, CLSCTX_INPROC_SERVER, IID_IPortableDeviceKeyCollection, (LPVOID*)&pKeys)) )
						{
							OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 6");
							pKeys->Add(WPD_DEVICE_SERIAL_NUMBER);

							int i = 0;
							int idSuccess = 0;

							OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 7");
							for ( i = 0; i < num_of_devices; i++ )
							{
								if ( SUCCEEDED(camInsts->pDevice->Open((LPCWSTR)_idDevices[i], pClientInformation)) )
								{
									if ( SUCCEEDED(camInsts->pDevice->Content(&camInsts->pContent)) )
									{
										if ( SUCCEEDED(camInsts->pContent->Properties(&camInsts->pProperties)) )
										{
											if ( SUCCEEDED(camInsts->pProperties->GetValues(WPD_DEVICE_OBJECT_ID, pKeys, &pValues)) )
											{
												pStrProp = NULL;

												if ( SUCCEEDED(pValues->GetStringValue(WPD_DEVICE_SERIAL_NUMBER, &pStrProp)) )
												{
													if ( get_utf8_from_unic(pStrProp, strUtf8) && stricmp(serialNumber, strUtf8) == 0 )
													{
														//i = num_of_devices; // safe brea;
														((IUnknown*)pValues)->Release();
														((IUnknown*)pKeys)->Release();
														((IUnknown*)pClientInformation)->Release();
														((IUnknown*)deviceManager)->Release();
														SAFE_DELETE(_idDevices);
														return TRUE;
													}
												}
												((IUnknown*)pValues)->Release();
											}
											((IUnknown*)camInsts->pProperties)->Release();
											camInsts->pProperties = NULL;
										}
										((IUnknown*)camInsts->pContent)->Release();
										camInsts->pContent = NULL;
									}
									camInsts->pDevice->Close();
								}
							}
							if ( pKeys )
								pKeys->Release();	
						}				
						if ( pClientInformation )
							pClientInformation->Release();
					}
					
					if ( camInsts->pDevice )
					{
						camInsts->pDevice->Release();
						camInsts->pDevice = NULL;	
					}
				}

			}
			SAFE_DELETE(_idDevices);
		}
		((IUnknown*)deviceManager)->Release();
	}
	OutPutStringToFile("RJW_CAMERA_DELETE_GetCCI_64DB00 Fail : %08x", hrC);

	return FALSE;
}

void RJW_CAMERA_ENUM_INFOS_64DF50(CAMERA_INSTANCES *camInsts, LPCWSTR pcwObjectID, IPortableDeviceKeyCollection *pKeys)
{
	IPortableDeviceValues	*pValues = NULL;

	GUID guidValue = WPD_CONTENT_TYPE_UNSPECIFIED;
	LPWSTR lpFileName = NULL;
	ULONGLONG ulSize = 0;
	PROPVARIANT propVar;

	if ( SUCCEEDED(camInsts->pProperties->GetValues(pcwObjectID, pKeys, &pValues)) )
	{
		pValues->GetGuidValue(WPD_OBJECT_CONTENT_TYPE, &guidValue);
		if ( !IsEqualGUID(guidValue, WPD_CONTENT_TYPE_FOLDER) )
		{
			if ( !IsEqualGUID(guidValue, WPD_CONTENT_TYPE_FUNCTIONAL_OBJECT) )
			{
				pValues->GetStringValue(WPD_OBJECT_ORIGINAL_FILE_NAME, &lpFileName);
				pValues->GetUnsignedLargeIntegerValue(WPD_OBJECT_SIZE, &ulSize);
				pValues->GetValue(WPD_OBJECT_DATE_MODIFIED, &propVar);

				INFO_PORTABLE_DEVICE camFileInfo;
				camFileInfo.lpFileName = _wcsdup(lpFileName);
				camFileInfo.lpObjectName = _wcsdup(pcwObjectID);
				camInsts->arrayCameraDeviceInfo.push_back(camFileInfo);
			}
		}
	}

	IEnumPortableDeviceObjectIDs *pEnum = NULL;
	LPWSTR dwObjects[2];
	ULONG cFetched = 0;

	if ( camInsts->pContent->EnumObjects(0, pcwObjectID, NULL, &pEnum) == 0 )
	{

		while ( 1 )
		{
			if ( pEnum->Next(1, dwObjects, &cFetched) )
				break;
			if ( cFetched )
			{
				RJW_CAMERA_ENUM_INFOS_64DF50(camInsts, dwObjects[0], pKeys);
				CoTaskMemFree(dwObjects[0]);
			}
		}
	}

	if ( pEnum )
		((IUnknown*)pEnum)->Release();

	if ( pValues )
		((IUnknown*)pValues)->Release();

}

void RJW_CAMERA_DELETE_ITEM_O_64DE70(CAMERA_INSTANCES *camInsts)
{
	IPortableDeviceKeyCollection *pKeys = NULL;

	if ( SUCCEEDED(CoCreateInstance(CLSID_PortableDeviceKeyCollection, NULL, CLSCTX_INPROC_SERVER, IID_IPortableDeviceKeyCollection, (LPVOID*)&pKeys)) )
	{
		pKeys->Add(WPD_OBJECT_SIZE);
		pKeys->Add(WPD_OBJECT_CONTENT_TYPE);
		pKeys->Add(WPD_OBJECT_DATE_MODIFIED);
		pKeys->Add(WPD_OBJECT_ORIGINAL_FILE_NAME);
		RJW_CAMERA_ENUM_INFOS_64DF50(camInsts, WPD_DEVICE_OBJECT_ID, pKeys);
	}

	if (pKeys)
		((IUnknown*)pKeys)->Release();
}

bool DeleteItemsFinally(CAMERA_INSTANCES *camDevInfos, wchar_t *itemNames)
{
	wchar_t *devItemNames = NULL;
	for (int i = 0; i < camDevInfos->arrayCameraDeviceInfo.size(); i++ )
	{
		if ( _wcsicmp(camDevInfos->arrayCameraDeviceInfo[i].lpFileName, itemNames) == 0 )
		{
			devItemNames = camDevInfos->arrayCameraDeviceInfo[i].lpObjectName;
			break;
		}
	}

	if ( !devItemNames )
		return false;

	IPortableDevicePropVariantCollection * pObjectsToMove = NULL;
	HRESULT hr = CoCreateInstance( CLSID_PortableDevicePropVariantCollection
		, NULL, CLSCTX_INPROC_SERVER
		, IID_IPortableDevicePropVariantCollection
		, (LPVOID*)(&pObjectsToMove) );

	if (SUCCEEDED(hr))
	{
		if (pObjectsToMove != NULL)
		{
			PROPVARIANT pv;
			PropVariantInit(&pv);

			pv.wReserved2 = 0;
			pv.vt = VT_LPWSTR;
			pv.pwszVal = (LPWSTR)CoTaskMemAlloc((wcslen((const wchar_t*)devItemNames) + 1) * sizeof(wchar_t));
			wcscpy((wchar_t*)pv.pwszVal, (const wchar_t*)devItemNames);

			IUnknown *pUnknown = pObjectsToMove;

			//pObjectsToMove->
			pObjectsToMove->Add(&pv);
			PropVariantClear(&pv);

			camDevInfos->pContent->Delete(0, pObjectsToMove, NULL);

			pObjectsToMove->Release();


			return true;
		}
	}
	return false;
}

int DELTE_CAMERA_ROLL_WIN78(std::vector<wchar_t *> &itemNames, char *deviceSerial)
{
	HRESULT hr = S_OK;
	int nRet = ERR_DELETE_CAMERA;

	DWORD targetVal = 0;
	int i;

	//CallSystemCBDll();

	hr = CoInitialize(0);

	OutPutStringToFile("CoInitialize: %x", hr);
	//hr = OleInitialize(0);
	//OutPutStringToFile("OleInitialize: %x", hr);
	//hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

	CAMERA_INSTANCES camInsts;
	camInsts.pContent = NULL;
	camInsts.pDevice = NULL;
	camInsts.pProperties = NULL;

	OutPutStringToFile("Camera Delete 0");
	if ( RJW_CAMERA_DELETE_GetCCI_64DB00(&camInsts, deviceSerial) )
	{
		OutPutStringToFile("Camera Delete 1");
		RJW_CAMERA_DELETE_ITEM_O_64DE70(&camInsts);

		OutPutStringToFile("Camera Delete 2");
		if ( camInsts.arrayCameraDeviceInfo.size() >= itemNames.size() )
		{
			OutPutStringToFile("Camera Delete 3");
			for ( i = 0; i < itemNames.size(); i++ )
			{
				if ( !DeleteItemsFinally(&camInsts, itemNames[i]) )
				{
					nRet = ERR_DELETE_CAMERA;
					goto LOC_FREE;
				}
			}
			nRet = ERR_OK;
		}		
		else
			nRet = ERR_DELETE_CAMERA; 
	}

LOC_FREE:

// 	if ( nRet != ERR_OK )
// 		MessageBoxA(NULL, "Now can not delete camera files, Please restart ios", "Fail", MB_OK);

	for(i = 0; i < camInsts.arrayCameraDeviceInfo.size(); i++)
	{
		SAFE_FREE(camInsts.arrayCameraDeviceInfo[i].lpFileName);
		SAFE_FREE(camInsts.arrayCameraDeviceInfo[i].lpObjectName);
	}

	if ( camInsts.pProperties )
		camInsts.pProperties->Release();
	if ( camInsts.pContent )
		camInsts.pContent->Release();
	if ( camInsts.pDevice )
		camInsts.pDevice->Release();

	CoUninitialize();

	HMODULE hMod = GetModuleHandleA("cryptbase.dll");
	if ( hMod )
		FreeLibrary(hMod);
//	CallSamDirDll();

	return nRet;
}
