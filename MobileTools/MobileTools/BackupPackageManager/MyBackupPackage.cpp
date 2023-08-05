#include "StdAfx.h"
#include "MyBackupPackage.h"
#include "Global.h"

#include "libxml/parser.h"
#include "libxml/tree.h"

#define KEY_ROOT			"packageinfo"

#define KEY_CONTACTS		"contacts"
#define KEY_SMS				"sms"
#define KEY_CALLLOGS		"calllogs"
#define KEY_PHOTOS			"photos"
#define KEY_MUSIC			"music"
#define KEY_VIDEOS			"videos"
#define KEY_APPS			"apps"
#define KEY_ITEM			"item"

#define ATTR_DEVID			"devid"
#define ATTR_VENDOR			"vendor"
#define ATTR_DISPLAYNAME	"displayname"
#define ATTR_TIME			"time"

#define ATTR_PATH			"path"
#define ATTR_COUNT			"count"
#define ATTR_ALBUM			"album"
#define ATTR_TYPE			"type"


CMyBackupPackage::CMyBackupPackage(void)
{
	m_mapKeyToItemCode[_T(KEY_CONTACTS)] = BACKUP_ITEM_CONTACTS;
	m_mapKeyToItemCode[_T(KEY_SMS)] = BACKUP_ITEM_SMS;
	m_mapKeyToItemCode[_T(KEY_CALLLOGS)] = BACKUP_ITEM_CALLLOGS;
	m_mapKeyToItemCode[_T(KEY_PHOTOS)] = BACKUP_ITEM_PHOTOS;
	m_mapKeyToItemCode[_T(KEY_MUSIC)] = BACKUP_ITEM_MUSIC;
	m_mapKeyToItemCode[_T(KEY_VIDEOS)] = BACKUP_ITEM_VIDEOS;
	m_mapKeyToItemCode[_T(KEY_APPS)] = BACKUP_ITEM_APPS;

	m_nContactsCount = 0;
	m_nSmsCount = 0;
	m_nCallLogsCount = 0;
	m_nPhotosCount = 0;
	m_nMusicCount = 0;
	m_nVideosCount = 0;
	m_nAppsCount = 0;
}


CMyBackupPackage::~CMyBackupPackage(void)
{
}

CMyBackupPackage* CMyBackupPackage::parse ( LPCTSTR i_szPackageRoot )
{
	// http://wenku.baidu.com/view/bf839dc68bd63186bcebbc4f.html?re=view
	xmlDocPtr pXmlDoc;
	xmlNodePtr pXmlNode, pXmlChildNode;
	xmlChar *xmlValue;

	CString szXmlFile;
	szXmlFile.Format(_T("%s\\%s"), i_szPackageRoot, PACKAGE_INFO_XML);

	CT2A utf8XmlFilePath(szXmlFile, CP_UTF8);

	pXmlDoc = xmlReadFile(utf8XmlFilePath.m_psz, "UTF-8", 0x100);
	if ( pXmlDoc == NULL ) { // parse failed
		return NULL;
	}

	pXmlNode = xmlDocGetRootElement(pXmlDoc);
	if ( pXmlNode == NULL ) { // empty document, no root element
		xmlFreeDoc(pXmlDoc);
		return NULL;
	}

	CMyBackupPackage *pNewPackage = new CMyBackupPackage;
	CStringW szXmlValueW;

	if ( xmlStrcmp(pXmlNode->name, (const xmlChar*)KEY_ROOT) ) { // wrong root node
		xmlFreeDoc(pXmlDoc);
		return NULL;
	} else {
		xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_DEVID);
		szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
		pNewPackage->m_szDevID = CW2T(szXmlValueW);
		xmlFree(xmlValue);

		xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_VENDOR);
		szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
		pNewPackage->m_szVendor = CW2T(szXmlValueW);
		xmlFree(xmlValue);

		xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_DISPLAYNAME);
		szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
		pNewPackage->m_szDisplayName = CW2T(szXmlValueW);
		xmlFree(xmlValue);

		xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_TIME);
		szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
		pNewPackage->m_szTime = CW2T(szXmlValueW);
		xmlFree(xmlValue);
	}

	pXmlNode = pXmlNode->xmlChildrenNode;
	while ( pXmlNode != NULL ) {
		UINT nItemCode = pNewPackage->m_mapKeyToItemCode[CString(pXmlNode->name)];

		switch (nItemCode) {
		case BACKUP_ITEM_CONTACTS:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szContactsPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nContactsCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);
			break;

		case BACKUP_ITEM_SMS:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szSmsPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nSmsCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);
			break;

		case BACKUP_ITEM_CALLLOGS:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szCallLogsPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nCallLogsCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);
			break;

		case BACKUP_ITEM_PHOTOS:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szPhotosPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nPhotosCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);

			pXmlChildNode = pXmlNode->xmlChildrenNode;
			while ( pXmlChildNode != NULL ) {
				if ( xmlStrcmp(pXmlChildNode->name, (const xmlChar*)KEY_ITEM) ) { // wrong item
					xmlFreeDoc(pXmlDoc);
					return NULL;
				} else {
					STPhotoItem photoItem;

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_ALBUM);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					photoItem.szAlbum = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_PATH);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					photoItem.szPath = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					pNewPackage->m_arrPhotoItems.Add(photoItem);
				}

				pXmlChildNode = pXmlChildNode->next;
			}
			break;

		case BACKUP_ITEM_MUSIC:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szMusicPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nMusicCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);

			pXmlChildNode = pXmlNode->xmlChildrenNode;
			while ( pXmlChildNode != NULL ) {
				if ( xmlStrcmp(pXmlChildNode->name, (const xmlChar*)KEY_ITEM) ) { // wrong item
					xmlFreeDoc(pXmlDoc);
					return NULL;
				} else {
					STMusicItem musicItem;

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_TYPE);
					musicItem.nType = atoi((const char*)xmlValue);
					xmlFree(xmlValue);

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_ALBUM);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					musicItem.szAlbum = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_PATH);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					musicItem.szPath = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					pNewPackage->m_arrMusicItems.Add(musicItem);
				}

				pXmlChildNode = pXmlChildNode->next;
			}
			break;

		case BACKUP_ITEM_VIDEOS:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szVideosPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nVideosCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);

			pXmlChildNode = pXmlNode->xmlChildrenNode;
			while ( pXmlChildNode != NULL ) {
				if ( xmlStrcmp(pXmlChildNode->name, (const xmlChar*)KEY_ITEM) ) { // wrong item
					xmlFreeDoc(pXmlDoc);
					return NULL;
				} else {
					STVideoItem videoItem;

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_ALBUM);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					videoItem.szAlbum = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_PATH);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					videoItem.szPath = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					pNewPackage->m_arrVideoItems.Add(videoItem);
				}

				pXmlChildNode = pXmlChildNode->next;
			}
			break;

		case BACKUP_ITEM_APPS:
			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_PATH);
			szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
			pNewPackage->m_szAppsPath = CW2T(szXmlValueW);
			xmlFree(xmlValue);

			xmlValue = xmlGetProp(pXmlNode, (const xmlChar*)ATTR_COUNT);
			pNewPackage->m_nAppsCount = atoi((const char*)xmlValue);
			xmlFree(xmlValue);

			pXmlChildNode = pXmlNode->xmlChildrenNode;
			while ( pXmlChildNode != NULL ) {
				if ( xmlStrcmp(pXmlChildNode->name, (const xmlChar*)KEY_ITEM) ) { // wrong item
					xmlFreeDoc(pXmlDoc);
					return NULL;
				} else {
					STAppItem appItem;

					xmlValue = xmlGetProp(pXmlChildNode, (const xmlChar*)ATTR_PATH);
					szXmlValueW = CA2W((char*)xmlValue, CP_UTF8);
					appItem.szPath = CW2T(szXmlValueW);
					xmlFree(xmlValue);

					pNewPackage->m_arrAppItems.Add(appItem);
				}

				pXmlChildNode = pXmlChildNode->next;
			}
			break;

		default:
			// unknown element
			xmlFreeDoc(pXmlDoc);
			return NULL;
		}

		pXmlNode = pXmlNode->next;
	}

	xmlFreeDoc(pXmlDoc);

	return pNewPackage;
}

int CMyBackupPackage::getContactsCount()
{
	return m_nContactsCount;
}

int CMyBackupPackage::getSmsCount()
{
	return m_nSmsCount;
}

int CMyBackupPackage::getCallLogsCount()
{
	return m_nCallLogsCount;
}

int CMyBackupPackage::getPhotosCount()
{
	return m_nPhotosCount;
}

int CMyBackupPackage::getMusicCount()
{
	return m_nMusicCount;
}

int CMyBackupPackage::getVideosCount()
{
	return m_nVideosCount;
}

int CMyBackupPackage::getAppsCount()
{
	return m_nAppsCount;
}

CString CMyBackupPackage::getContactsPath()
{
	return m_szContactsPath;
}

CString CMyBackupPackage::getSmsPath()
{
	return m_szSmsPath;
}

CString CMyBackupPackage::getCallLogsPath()
{
	return m_szCallLogsPath;
}

CString CMyBackupPackage::getPhotosPath()
{
	return m_szPhotosPath;
}

CString CMyBackupPackage::getMusicPath()
{
	return m_szMusicPath;
}

CString CMyBackupPackage::getVideosPath()
{
	return m_szVideosPath;
}

CString CMyBackupPackage::getAppsPath()
{
	return m_szAppsPath;
}


CArray<STPhotoItem>& CMyBackupPackage::getPhotoItems()
{
	return m_arrPhotoItems;
}

CArray<STMusicItem>& CMyBackupPackage::getMusicItems()
{
	return m_arrMusicItems;
}

CArray<STVideoItem>& CMyBackupPackage::getVideoItems()
{
	return m_arrVideoItems;
}

CArray<STAppItem>& CMyBackupPackage::getAppItems()
{
	return m_arrAppItems;
}



CString CMyBackupPackage::getPackageName ()
{
	return m_szDisplayName + _T(" ") + m_szTime;
}

CTime CMyBackupPackage::getBuildTime()
{
	int nYear = _ttoi(m_szTime.Left(4));
	int nMonth = _ttoi(m_szTime.Mid(4, 2));
	int nDay = _ttoi(m_szTime.Mid(6, 2));
	int nHour = _ttoi(m_szTime.Mid(8, 2));
	int nMinute = _ttoi(m_szTime.Mid(10, 2));
	int nSecond = _ttoi(m_szTime.Mid(12, 2));

	CTime tmRet(nYear, nMonth, nDay, nHour, nMinute, nSecond);

	return tmRet;
}
