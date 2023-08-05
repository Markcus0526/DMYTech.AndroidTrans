#ifndef _BASE_CLASSES_HEADER_
#define	_BASE_CLASSES_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "root.h"
#ifdef DEV_TEST
#include <vld.h>
#endif

//ENTITY NAMES
#define		KEY_ENTITY_NAME				"com.apple.syncservices.RecordEntityName"
#define		CONTACT_ENTITY_NAME			"com.apple.contacts.Contact"
#define		CONTACT_ENTITY_GROUP			"com.apple.contacts.Group"
#define		CONTACT_ENTITY_EMAIL			"com.apple.contacts.Email Address"
#define		CONTACT_ENTITY_PHONENUMBER		"com.apple.contacts.Phone Number"
#define		CONTACT_ENTITY_STREETADDRESS	"com.apple.contacts.Street Address"
#define		CONTACT_ENTITY_URL				"com.apple.contacts.URL"
#define		CONTACT_ENTITY_RELATED_NAME	"com.apple.contacts.Related Name"
#define		CONTACT_ENTITY_DATE			"com.apple.contacts.Date"
#define		CONTACT_ENTITY_IM			"com.apple.contacts.IM"

#define		NOTE_ENTITY_NAME			"com.apple.notes.Note"

#define		CALENDAR_ENTITY_NAME		"com.apple.calendars.Calendar"
#define		EVENT_ENTITY_NAME			"com.apple.calendars.Event"
#define		DISPLAY_ALARM_ENTITY_NAME	"com.apple.calendars.DisplayAlarm"
#define		RECURRENCE_ENTITY_NAME		"com.apple.calendars.Recurrence"

#define SYNC_SERVICE					"com.apple.mobilesync"

#define SYNC_SERVICE_SMS				"com.apple.mobile.file_relay"	// SMS

#define SYNC_SERVICE_APP				"com.apple.mobile.house_arrest"

#define IMD_CLASS_NAME_NOTE				"com.apple.Notes"
#define IMD_CLASS_NAME_CONTACT			"com.apple.Contacts"
#define IMD_CLASS_NAME_CALENDAR			"com.apple.Calendars"
#define IMD_CLASS_NAME_BOOKMARK			"com.apple.Bookmarks"

#define IMD_SMS_USERDATABASES			"UserDatabases"
#define IMD_SMS_SOURCES					"Sources"

#define IMD_ANCHOR_CONTACT				"Contacts-Device-Anchor"
#define IMD_ANCHOR_NOTE					"Notes-Device-Anchor"
#define IMD_ANCHOR_BOOKMARK				"Bookmarks-Device-Anchor"
#define IMD_ANCHOR_CALENDAR				"Calendars-Device-Anchor"

#define IMD_SDM_SYNCDATA				"SDMessageSyncDataClassWithDevice"
#define IDM_SDM_LOADCONTACT				"SDMessageGetAllRecordsFromDevice"
#define IDM_SDM_PROCCHANGE				"SDMessageProcessChanges"
#define IDM_SDM_ACK						"SDMessageAcknowledgeChangesFromDevice"
#define IDM_SDM_FINISH					"SDMessageFinishSessionOnDevice"
#define IDM_SDM_GETCHANGE				"SDMessageGetChangesFromDevice"
#define IDM_SDM_REMAP					"SDMessageRemapRecordIdentifiers"
#define IDM_SDM_FINISHED				"SDMessageDeviceFinishedSession"
#define IDM_SDM_DEVICEREADY				"SDMessageDeviceReadyToReceiveChanges"

#define IMD_DL_VEREXC					"DLMessageVersionExchange"
#define IDM_DL_PING						"DLMessagePing"
#define IMD_DL_VEROK					"DLVersionsOk"

#define IDM_SYNC_DEVLINK				"SyncDeviceLinkEntityNamesKey"
#define IDM_SYNC_DEVALLRECORDS			"SyncDeviceLinkAllRecordsOfPulledEntityTypeSentKey"

#define IDM_PREPARING_GETCHANGES		"Preparing to get changes for device"

#define IDM_PARAM_END	"___EmptyParameterString___"

//---------------------------------------------
//			BaseEntity CLASS
//---------------------------------------------
class __declspec(dllexport) BaseEntity
{
public:
	BaseEntity(bool bCreatedFromExe = false);
	BaseEntity(std::string key, plist_t plist);
	BaseEntity(BaseEntity &entity);
	~BaseEntity();

	//virtual void Load(plist_t plist, ContactsContact *contacts);
	virtual void Init();
	virtual void Uninit();
	//virtual plist_t	GetPlist();

	//Get & Set Functions
	char*	GetKey() {return m_key;}
	void	SetKey(char *value) {
		SAFE_DELETE(m_key); 
		m_key = _strdup(value);
	}
	char*	GetEntityName() {return m_entityName;}
	void	SetEntityName(char *value) {SAFE_DELETE(m_entityName); m_entityName = _strdup(value);}

	char		*m_key;
	char		*m_entityName;
	
};

#endif /*_BASE_CLASSES_HEADER_*/