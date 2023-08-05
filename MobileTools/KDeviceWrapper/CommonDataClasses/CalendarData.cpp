#include "stdafx.h"
#include "CalendarData.h"
#include "root.h"


CalendarData::CalendarData()
{
	Init();
}

CalendarData::~CalendarData()
{
	Uninit();
}

void CalendarData::Init()
{
	m_pCalendarList = NULL;
	m_pEventList = NULL;
	m_pDisplayAlarmList = NULL;
	m_pRecurrenceList = NULL;
	m_pCalendarParentList = NULL;
	m_pEventParentList = NULL;
	m_pDisplayAlarmParentList = NULL;
	m_pRecurrenceParentList = NULL;

	m_pCalendarInfo = NULL;
	m_pEvents = NULL;
	m_pDisplayAlarm = NULL;
	m_pRecurrence = NULL;

}

void CalendarData::Uninit()
{
	SAFE_DELETE(m_pCalendarInfo);
	SAFE_DELETE(m_pEvents);
	SAFE_DELETE(m_pDisplayAlarm);
	SAFE_DELETE(m_pRecurrence);
}

void CalendarData::AddEntity(plist_t plist, plist_t parentPlist)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	char *entityValue = NULL;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return ;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);

	if (subnode && plist_get_node_type(subnode) == PLIST_DICT)
	{
		plist_t subnode1 = NULL;

		SAFE_FREE(key);
		SAFE_FREE(it);
		plist_dict_new_iter(subnode, &it);
		plist_dict_next_item(subnode, it, &key, &subnode1);

		plist_t nameEntity = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(nameEntity, &entityValue);

		if (!safe_strcmp(entityValue, CALENDAR_ENTITY_NAME))
			m_pCalendarList = plist, m_pCalendarParentList = parentPlist;
		else if (!safe_strcmp(entityValue, EVENT_ENTITY_NAME))
			m_pEventList = plist, m_pEventParentList = parentPlist;
		else if (!safe_strcmp(entityValue, DISPLAY_ALARM_ENTITY_NAME))
			m_pDisplayAlarmList = plist, m_pDisplayAlarmParentList = parentPlist;
		else if (!safe_strcmp(entityValue, RECURRENCE_ENTITY_NAME))
			m_pRecurrenceList = plist, m_pRecurrenceParentList = parentPlist;
		//free(pDic);

		SAFE_FREE(entityValue);
	}

	SAFE_FREE(key);
	SAFE_FREE(it);
}

plist_t CalendarData::GetPlist()
{
	plist_t rootNode = NULL, childNode = NULL;

	rootNode = plist_new_dict();

// 	CalendarInfo			*m_pCalendarInfo;
// 	CalendarEvent			*m_pEvents;
// 	CalendarDisplayAlarm	*m_pDisplayAlarm;
// 	CalendarRecurrence		*m_pRecurrence;

	
	if (m_pCalendarInfo)
	{
		childNode = m_pCalendarInfo->GetPlist(true);
		if (childNode)
			plist_dict_insert_item(rootNode, "calendarinfo", childNode);
	}

	if (m_pEvents)
	{
		childNode = m_pEvents->GetPlist(true);
		if (childNode)
			plist_dict_insert_item(rootNode, "eventinfo", childNode);
	}

	if (m_pDisplayAlarm)
	{
		childNode = m_pDisplayAlarm->GetPlist(true);
		if (childNode)
			plist_dict_insert_item(rootNode, "displayalarm", childNode);
	}

	if (m_pRecurrence)
	{
		childNode = m_pRecurrence->GetPlist(true);
		if (childNode)
			plist_dict_insert_item(rootNode, "recurrence", childNode);
	}

	return rootNode;
}

int CalendarData::getCount()
{
	if (m_pCalendarInfo == NULL)
		return 0;

	return (int)m_pCalendarInfo->m_entities.size();
}

void CalendarData::LoadData()
{
	LoadCalendarData();
	LoadEventData();
	LoadDisplayAlarmData();
	LoadRecurrenceData();
}

void CalendarData::LoadCalendarData()
{
	if (!m_pCalendarList)
		return;

	SAFE_DELETE(m_pCalendarInfo);
	m_pCalendarInfo = new CalendarInfo(m_pCalendarList);

	if (m_pCalendarParentList)
		plist_safe_free(m_pCalendarParentList);
}

void CalendarData::LoadEventData()
{
	if (!m_pEventList)
		return;

	SAFE_DELETE(m_pEvents);
	m_pEvents = new CalendarEvent(m_pEventList, m_pCalendarInfo);

	if (m_pEventParentList)
		plist_safe_free(m_pEventParentList);
}

void CalendarData::LoadDisplayAlarmData()
{
	if (!m_pDisplayAlarmList)
		return;

	SAFE_DELETE(m_pDisplayAlarm);
	m_pDisplayAlarm = new CalendarDisplayAlarm(m_pDisplayAlarmList, m_pEvents);

	if (m_pDisplayAlarmParentList)
		plist_safe_free(m_pDisplayAlarmParentList);
}

void CalendarData::LoadRecurrenceData()
{
	if (!m_pRecurrenceList)
		return;

	SAFE_DELETE(m_pRecurrence);
	m_pRecurrence = new CalendarRecurrence(m_pRecurrenceList, m_pEvents);

	if (m_pRecurrenceParentList)
		plist_safe_free(m_pRecurrenceParentList);
}

//---------------------------------------------
//			CalendarInfo CLASS
//---------------------------------------------
CalendarInfo::CalendarInfo()
{
	Init();
}

CalendarInfo::CalendarInfo(plist_t plist)
{
	Init();
	LoadData(plist);

}

CalendarInfo::~CalendarInfo()
{
	Uninit();
}

void CalendarInfo::Init()
{
	m_entities.clear();
}

void CalendarInfo::Uninit()
{
	int i;
	for (i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);

}

plist_t CalendarInfo::GetPlist(bool bBackup)
{
	plist_t rootNode = plist_new_dict(), childNode = NULL;

	for (int i = 0; i < (int)m_entities.size(); i++)
	{
		if (m_entities[i] == NULL)
			continue;

		childNode = m_entities[i]->GetPlist();
		if (childNode)
		{
			if ( !bBackup )
				m_entities[i]->SetKey(getNewUUID());			
			plist_dict_insert_item(rootNode, m_entities[i]->GetKey(), childNode);
		}
	}

	return rootNode;
}

int	CalendarInfo::LoadData(plist_t plist)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t entityName;
	char	*strValue = NULL;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return 0;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		entityName = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(entityName, &strValue);

		if (!safe_strcmp(strValue, CALENDAR_ENTITY_NAME))
			m_entities.push_back(new CalendarInfoEntity(key, subnode));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return 0;
}

int CalendarInfo::AddEntity(CalendarInfoEntity *newEntity)
{
	m_entities.push_back(newEntity);
	return 0;
}

bool CalendarInfo::RemapRecordIdentifiers(plist_t pRecv)
{
	if ( pRecv == NULL )
		return false;

	if ( plist_array_get_size(pRecv) <= 0 )
	{
		return false;
	}

	plist_t sdm = plist_array_get_item(pRecv, 0);
	if ( plist_get_node_type(sdm) != PLIST_STRING)
	{
		return false;
	}

	char * strkind = NULL;
	plist_get_string_val(sdm, &strkind);
	if ( safe_strcmp(strkind, IDM_SDM_REMAP))
	{
		return false;
	}
	SAFE_FREE(strkind);

	plist_t dictcontacts = plist_array_get_item(pRecv, 2);
	if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
	{
		return false;
	}

	char *key = NULL;
	char *strValue = NULL;
	plist_t subnode = NULL;
	plist_dict_iter it = NULL;
	plist_dict_new_iter(dictcontacts, &it);
	plist_dict_next_item(dictcontacts, it, &key, &subnode);
	while (subnode)
	{
		if ( plist_get_node_type(subnode) != PLIST_STRING )
		{
			SAFE_FREE(key);
			return false;
		}
		plist_get_string_val(subnode, &strValue);

		for(int i = 0; m_entities.size(); i++)
		{
			if ( safe_strcmp(m_entities[i]->GetKey(), key) == 0 )
			{
				m_entities[i]->SetKey(strValue);
				break;
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(dictcontacts, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return true;
}


//---------------------------------------------
//			CalendarEvent CLASS
//---------------------------------------------
CalendarEvent::CalendarEvent()
{
	Init();
}

CalendarEvent::CalendarEvent(plist_t plist, CalendarInfo *pCalendarInfo)
{
	Init();
	LoadData(plist, pCalendarInfo);
}

CalendarEvent::~CalendarEvent()
{
	Uninit();
}

void CalendarEvent::Init()
{
	m_entities.clear();
}

void CalendarEvent::Uninit()
{
	int i;
	for (i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);

}

plist_t CalendarEvent::GetPlist(bool bBackup)
{
	plist_t rootNode = plist_new_dict(), childNode = NULL;

	for (int i = 0; i < (int)m_entities.size(); i++)
	{
		if (m_entities[i] == NULL)
			continue;

		childNode = m_entities[i]->GetPlist();
		if (childNode)
		{
			if ( !bBackup )
				m_entities[i]->SetKey(getNewUUID());			
			plist_dict_insert_item(rootNode, m_entities[i]->GetKey(), childNode);
		}
	}

	return rootNode;
}

int	CalendarEvent::LoadData(plist_t plist, CalendarInfo *pCalendarInfo)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t entityName;
	char	*strValue = NULL;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return 0;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		entityName = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(entityName, &strValue);

		if (!safe_strcmp(strValue, EVENT_ENTITY_NAME))
			m_entities.push_back(new CalendarEventEntity(key, subnode, pCalendarInfo));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return 0;
}

int CalendarEvent::AddEntity(CalendarEventEntity *newEntity)
{
	m_entities.push_back(newEntity);
	return 0;
}

bool CalendarEvent::RemapRecordIdentifiers(plist_t pRecv)
{
	if ( pRecv == NULL )
		return false;

	if ( plist_array_get_size(pRecv) <= 0 )
	{
		return false;
	}

	plist_t sdm = plist_array_get_item(pRecv, 0);
	if ( plist_get_node_type(sdm) != PLIST_STRING)
	{
		return false;
	}

	char * strkind = NULL;
	plist_get_string_val(sdm, &strkind);
	if ( safe_strcmp(strkind, IDM_SDM_REMAP))
	{
		SAFE_FREE(strkind);
		return false;
	}
	SAFE_FREE(strkind);

	plist_t dictcontacts = plist_array_get_item(pRecv, 2);
	if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
	{
		return false;
	}

	char *key = NULL;
	char *strValue = NULL;
	plist_t subnode = NULL;
	plist_dict_iter it = NULL;
	plist_dict_new_iter(dictcontacts, &it);
	plist_dict_next_item(dictcontacts, it, &key, &subnode);
	while (subnode)
	{
		if ( plist_get_node_type(subnode) != PLIST_STRING )
		{
			SAFE_FREE(key);
			return false;
		}
		plist_get_string_val(subnode, &strValue);

		for(int i = 0; m_entities.size(); i++)
		{
			if ( safe_strcmp(m_entities[i]->GetKey(), key) == 0 )
			{
				m_entities[i]->SetKey(strValue);
				break;
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(dictcontacts, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return true;
}

//---------------------------------------------
//			CalendarDisplayAlarm CLASS
//---------------------------------------------
CalendarDisplayAlarm::CalendarDisplayAlarm()
{
	Init();
}

CalendarDisplayAlarm::CalendarDisplayAlarm(plist_t plist, CalendarEvent *pCalendarEvent)
{
	Init();
	LoadData(plist, pCalendarEvent);
}

CalendarDisplayAlarm::~CalendarDisplayAlarm()
{
	Uninit();
}

void CalendarDisplayAlarm::Init()
{
	m_entities.clear();
}

void CalendarDisplayAlarm::Uninit()
{
	int i;
	for (i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);

}

plist_t CalendarDisplayAlarm::GetPlist(bool bBackup)
{
	plist_t rootNode = plist_new_dict(), childNode = NULL;

	for (int i = 0; i < (int)m_entities.size(); i++)
	{
		if (m_entities[i] == NULL)
			continue;

		childNode = m_entities[i]->GetPlist();
		if (childNode)
		{
			if ( !bBackup )
				m_entities[i]->SetKey(getNewUUID());			
			plist_dict_insert_item(rootNode, m_entities[i]->GetKey(), childNode);
		}
	}

	return rootNode;
}

int	CalendarDisplayAlarm::LoadData(plist_t plist, CalendarEvent *pCalendarEvent)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t entityName;
	char	*strValue = NULL;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return 0;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		entityName = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(entityName, &strValue);

		if (!safe_strcmp(strValue, DISPLAY_ALARM_ENTITY_NAME))
			m_entities.push_back(new CalendarDisplayAlarmEntity(key, subnode, pCalendarEvent));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	
	SAFE_FREE(it);
	return 0;
}

int CalendarDisplayAlarm::AddEntity(CalendarDisplayAlarmEntity *newEntity)
{
	m_entities.push_back(newEntity);
	return 0;
}

bool CalendarDisplayAlarm::RemapRecordIdentifiers(plist_t pRecv)
{
	if ( pRecv == NULL )
		return false;

	if ( plist_array_get_size(pRecv) <= 0 )
	{
		return false;
	}

	plist_t sdm = plist_array_get_item(pRecv, 0);
	if ( plist_get_node_type(sdm) != PLIST_STRING)
	{
		return false;
	}

	char * strkind = NULL;
	plist_get_string_val(sdm, &strkind);
	if ( safe_strcmp(strkind, IDM_SDM_REMAP))
	{
		return false;
	}
	SAFE_FREE(strkind);

	plist_t dictcontacts = plist_array_get_item(pRecv, 2);
	if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
	{
		return false;
	}

	char *key = NULL;
	char *strValue = NULL;
	plist_t subnode = NULL;
	plist_dict_iter it = NULL;
	plist_dict_new_iter(dictcontacts, &it);
	plist_dict_next_item(dictcontacts, it, &key, &subnode);
	while (subnode)
	{
		if ( plist_get_node_type(subnode) != PLIST_STRING )
		{
			SAFE_FREE(key);
			return false;
		}
		plist_get_string_val(subnode, &strValue);

		for(int i = 0; m_entities.size(); i++)
		{
			if ( safe_strcmp(m_entities[i]->GetKey(), key) == 0 )
			{
				m_entities[i]->SetKey(strValue);
				break;
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(dictcontacts, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return true;
}

//---------------------------------------------
//			CalendarRecurrence CLASS
//---------------------------------------------
CalendarRecurrence::CalendarRecurrence()
{
	Init();
}

CalendarRecurrence::CalendarRecurrence(plist_t plist, CalendarEvent *pCalendarEvent)
{
	Init();
	LoadData(plist, pCalendarEvent);
}

CalendarRecurrence::~CalendarRecurrence()
{
	Uninit();
}

void CalendarRecurrence::Init()
{
	m_entities.clear();
}

void CalendarRecurrence::Uninit()
{
	int i;
	for (i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);

}

plist_t	CalendarRecurrence::GetPlist(bool bBackup)
{
	plist_t rootNode = plist_new_dict(), childNode = NULL;

	for (int i = 0; i < (int)m_entities.size(); i++)
	{
		if (m_entities[i] == NULL)
			continue;

		childNode = m_entities[i]->GetPlist();
		if (childNode)
		{
			if ( !bBackup )
				m_entities[i]->SetKey(getNewUUID());			
			plist_dict_insert_item(rootNode, m_entities[i]->GetKey(), childNode);
		}
	}

	return rootNode;
}

int	CalendarRecurrence::LoadData(plist_t plist, CalendarEvent *pCalendarEvent)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t entityName;
	char	*strValue = NULL;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return 0;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		entityName = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(entityName, &strValue);

		if (!safe_strcmp(strValue, RECURRENCE_ENTITY_NAME))
			m_entities.push_back(new CalendarRecurrenceEntity(key, subnode, pCalendarEvent));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	
	SAFE_FREE(it);
	return 0;
}

int CalendarRecurrence::AddEntity(CalendarRecurrenceEntity *newEntity)
{
	m_entities.push_back(newEntity);
	return 0;
}

bool CalendarRecurrence::RemapRecordIdentifiers(plist_t pRecv)
{
	if ( pRecv == NULL )
		return false;

	if ( plist_array_get_size(pRecv) <= 0 )
	{
		return false;
	}

	plist_t sdm = plist_array_get_item(pRecv, 0);
	if ( plist_get_node_type(sdm) != PLIST_STRING)
	{
		return false;
	}

	char * strkind = NULL;
	plist_get_string_val(sdm, &strkind);
	if ( safe_strcmp(strkind, IDM_SDM_REMAP))
	{
		return false;
	}
	SAFE_FREE(strkind);

	plist_t dictcontacts = plist_array_get_item(pRecv, 2);
	if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
	{
		return false;
	}

	char *key = NULL;
	char *strValue = NULL;
	plist_t subnode = NULL;
	plist_dict_iter it = NULL;
	plist_dict_new_iter(dictcontacts, &it);
	plist_dict_next_item(dictcontacts, it, &key, &subnode);
	while (subnode)
	{
		if ( plist_get_node_type(subnode) != PLIST_STRING )
		{
			SAFE_FREE(key);
			return false;
		}
		plist_get_string_val(subnode, &strValue);

		for(int i = 0; m_entities.size(); i++)
		{
			if ( safe_strcmp(m_entities[i]->GetKey(), key) == 0 )
			{
				m_entities[i]->SetKey(strValue);
				break;
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(dictcontacts, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return true;
}

//---------------------------------------------
//			CalendarInfoEntity CLASS
//---------------------------------------------

CalendarInfoEntity::CalendarInfoEntity()
	: BaseEntity()
{
	Init();
}

CalendarInfoEntity::CalendarInfoEntity(std::string key, plist_t plist)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist);
}

CalendarInfoEntity::~CalendarInfoEntity()
{
	Uninit();
}

plist_t CalendarInfoEntity::GetPlist()
{
	plist_t rootNode = NULL, childNode = NULL, grandChild = NULL;

/*	char		*m_title;
	std::vector<uint64_t>	m_colorComponents;
	int			m_readOnly;		*/
	rootNode = plist_new_dict();

	plist_dict_insert_item(rootNode, KEY_TITLE, plist_new_string(m_title));
	plist_dict_insert_item(rootNode, KEY_ENTITY_NAME, plist_new_string(CALENDAR_ENTITY_NAME));

	//childNode = ;
	//if (childNode)

	if (m_colorComponents.size() > 0)
	{
		childNode = plist_new_dict();
		for (int i = 0; i < (int)m_colorComponents.size(); i++)
		{
			grandChild = plist_new_uint(m_colorComponents[i]);
			if (grandChild != NULL)
				plist_dict_insert_item(childNode, "subitem", grandChild);
		}

		if (childNode)
			plist_dict_insert_item(rootNode, KEY_COLOR_COMPONENTS, childNode);
	}
		
	plist_dict_insert_item(rootNode, KEY_READONLY, plist_new_uint((uint64)m_readOnly));

	return rootNode;
}

void CalendarInfoEntity::Load(plist_t plist)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return ;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, KEY_TITLE))
		{
			plist_get_string_val(subnode, &strValue);
			SetTitle(strValue);
		}
		else if (!safe_strcmp(key, KEY_COLOR_COMPONENTS))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_colorComponents.clear();

			for( i = 0; i < arraySize; i ++)
			{
				uint64_t val = 0;
				pString = plist_array_get_item(subnode, i);
				plist_get_uint_val(pString, &val);
				this->m_colorComponents.push_back(val);
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

char rili[] = {0xE6, 0x97, 0xA5, 0xE5, 0x8E, 0x86, 0};
void	CalendarInfoEntity::SetTitle(char *value) 
{
	if ( _strcmpi(value, "calendar") == 0 )
		m_title = _strdup(rili);
	else
		m_title = _strdup(value);
}

void CalendarInfoEntity::Init()
{
	//BaseEntity::Init();

	m_title = NULL;
	m_colorComponents.clear();
	m_readOnly = 0;
}
void CalendarInfoEntity::Uninit()
{
	BaseEntity::Uninit();
	
	SAFE_DELETE(m_title);

}

//---------------------------------------------
//			CalendarEventEntity CLASS
//---------------------------------------------

CalendarEventEntity::CalendarEventEntity()
	: BaseEntity()
{
	Init();
}

CalendarEventEntity::CalendarEventEntity(std::string key, plist_t plist, CalendarInfo *pCalendarInfo)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, pCalendarInfo);
}

CalendarEventEntity::~CalendarEventEntity()
{
	Uninit();
}

plist_t CalendarEventEntity::GetPlist()
{
	plist_t rootNode = plist_new_dict(), childNode = NULL, grandChildNode = NULL;

	plist_dict_insert_item(rootNode, KEY_ENTITY_NAME, plist_new_string(EVENT_ENTITY_NAME));

	childNode = plist_new_string(m_description);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_DESCRIPTION, childNode);

	childNode = plist_new_string(m_url);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_URL, childNode);

	childNode = plist_new_string(m_summary);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_SUMMARY, childNode);

	childNode = plist_new_string(m_location);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_LOCATION, childNode);

	childNode = plist_new_string(m_startDateTimeZone);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_TIMEZONE, childNode);

	if (m_calendar.size() > 0)
	{
		childNode = plist_new_array();
		for (int i = 0; i < (int)m_calendar.size(); i++)
		{
			plist_array_append_item(childNode, plist_new_string(m_calendar[i]->GetKey()));
		}
		//plist_dict_insert_item

		
		if (childNode)
		{
			plist_dict_insert_item(rootNode, KEY_CALENDAR, childNode);
		}
		
	}

	if (m_mainEvent.size() > 0)
	{
		childNode = plist_new_array();
		for (int i = 0; i < (int)m_mainEvent.size(); i++)
		{
			grandChildNode = plist_new_string(m_mainEvent[i]);
			if (grandChildNode)
				plist_array_append_item(childNode, grandChildNode);
		}

		if (childNode)
			plist_dict_insert_item(rootNode, KEY_MAIN_EVENT, childNode);
	}

	if (m_startDatePlist)
		plist_dict_insert_item(rootNode,	KEY_START_DATE,		m_startDatePlist);//GetPlistFromTime(m_startDate));
	if (m_endDatePlist)
		plist_dict_insert_item(rootNode,	KEY_END_DATE,		m_endDatePlist);//GetPlistFromTime(m_endDate));
	if (m_orgDatePlist)
		plist_dict_insert_item(rootNode,	KEY_ORIGINAL_DATE,	m_orgDatePlist);//GetPlistFromTime(m_originalDate));

	//if (m_exceptionDates.size() > 0)
	//if (m_exceptionDatesPlist.size() > 0)
	{
		childNode = plist_new_array();
		for (int i = 0; i < (int)m_exceptionDates.size(); i++)
		{
			plist_array_append_item(childNode, m_exceptionDatesPlist[i]);
		}

		if (childNode)
			plist_dict_insert_item(rootNode, KEY_EXCEPTION_DATES, childNode);
	}

	return rootNode;
}

void CalendarEventEntity::Load(plist_t plist, CalendarInfo *pCalendarInfo)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i, j;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return ;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, KEY_DESCRIPTION))
		{
			plist_get_string_val(subnode, &strValue);
			SetDescription(strValue);
		}
		else if (!safe_strcmp(key, KEY_URL))
		{
			plist_get_string_val(subnode, &strValue);
			SetURL(strValue);
		}
		else if (!safe_strcmp(key, KEY_SUMMARY))
		{
			plist_get_string_val(subnode, &strValue);
			SetSummary(strValue);
		}
		else if (!safe_strcmp(key, KEY_LOCATION))
		{
			plist_get_string_val(subnode, &strValue);
			SetLocation(strValue);
		}
		else if (!safe_strcmp(key, KEY_TIMEZONE))
		{
			plist_get_string_val(subnode, &strValue);
			SetStartDateTimeZone(strValue);
		}
		else if (!safe_strcmp(key, KEY_START_DATE))
		{
			//SetStartDate(GetTimeFromPlist(subnode));
			m_startDatePlist = plist_copy(subnode);
		}
		else if (!safe_strcmp(key, KEY_END_DATE))
		{
			//SetEndDate(GetTimeFromPlist(subnode));
			m_endDatePlist = plist_copy(subnode);
		}
		else if (!safe_strcmp(key, KEY_ORIGINAL_DATE))
		{
			//SetOriginalDate(GetTimeFromPlist(subnode));
			m_orgDatePlist = plist_copy(subnode);
		}
		else if (!safe_strcmp(key, KEY_MAIN_EVENT))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_mainEvent.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);

				m_mainEvent.push_back(_strdup(strValue));
			}
		}
		else if (!safe_strcmp(key, KEY_CALENDAR))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_calendar.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);

				for ( j = 0; j < pCalendarInfo->m_entities.size(); j++ )
					if ( stricmp(pCalendarInfo->m_entities[j]->GetKey(), strValue) == 0 )
					{
						m_calendar.push_back(pCalendarInfo->m_entities[j]);
						break;
					}
			}
		}
		else if (!safe_strcmp(key, KEY_EXCEPTION_DATES))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			//this->m_exceptionDates.clear();
			this->m_exceptionDatesPlist.clear();

			for( i = 0; i < arraySize; i ++)
			{
				//this->m_exceptionDates.push_back(GetTimeFromPlist(plist_array_get_item(subnode, i)));
				this->m_exceptionDatesPlist.push_back(plist_copy(plist_array_get_item(subnode, i)));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
	SAFE_FREE(strValue);
	SAFE_FREE(key);

}

void CalendarEventEntity::Init()
{
	//BaseEntity::Init();

	m_description = NULL;
	m_url = NULL;
	m_summary = NULL;
	m_location = NULL;
	m_startDateTimeZone = NULL;
	m_calendar.clear();
	m_mainEvent.clear();

	m_startDatePlist = NULL;
	m_endDatePlist = NULL;
	m_orgDatePlist = NULL;

	memset(&m_startDate, 0, sizeof(SYSTEMTIME));
	memset(&m_endDate, 0, sizeof(SYSTEMTIME));
	m_exceptionDates.clear();
}
void CalendarEventEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_description);
	SAFE_DELETE(m_url);
	SAFE_DELETE(m_summary);
	SAFE_DELETE(m_location);
	SAFE_DELETE(m_startDateTimeZone);

	int i;
	m_calendar.clear();
	//for (i = 0; i < (int)m_calendar.size(); i ++)
	//	SAFE_DELETE(m_calendar[i]);

	for (i = 0; i < (int)m_mainEvent.size(); i ++)
		SAFE_DELETE(m_mainEvent[i]);
}

//---------------------------------------------
//			CalendarDisplayAlarmEntity CLASS
//---------------------------------------------

CalendarDisplayAlarmEntity::CalendarDisplayAlarmEntity()
	: BaseEntity()
{
	Init();
}

CalendarDisplayAlarmEntity::CalendarDisplayAlarmEntity(std::string key, plist_t plist, CalendarEvent *pCalendarEvenvt)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, pCalendarEvenvt);
}

CalendarDisplayAlarmEntity::~CalendarDisplayAlarmEntity()
{
	Uninit();
}

plist_t CalendarDisplayAlarmEntity::GetPlist()
{
	plist_t rootNode = NULL, childNode = NULL, grandChild = NULL;

	rootNode = plist_new_dict();

	plist_dict_insert_item(rootNode, KEY_ENTITY_NAME, plist_new_string(DISPLAY_ALARM_ENTITY_NAME));

	childNode = plist_new_string(m_description);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_DESCRIPTION, childNode);

	childNode = plist_new_uint(m_triggerDuration);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_TRIGGER_DURATION, childNode);

	if (m_owner.size() > 0)
	{
		childNode = plist_new_array();
		for (int i = 0; i < (int)m_owner.size(); i++)
		{
			grandChild = plist_new_string(m_owner[i]->GetKey());
			if (grandChild)
				plist_array_append_item(childNode, grandChild);
		}

		if (childNode)
			plist_dict_insert_item(rootNode, KEY_OWNER, childNode);
	}

	return rootNode;
}

void CalendarDisplayAlarmEntity::Load(plist_t plist, CalendarEvent * pCalendarEvent)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i, j;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return ;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, KEY_DESCRIPTION))
		{
			plist_get_string_val(subnode, &strValue);
			SetDescription(strValue);
		}
		else if (!safe_strcmp(key, KEY_TRIGGER_DURATION))
		{
			uint64_t val = 0;
			plist_get_uint_val(subnode, &val);
			SetTriggerDuration((int)val);
		}
		else if (!safe_strcmp(key, KEY_OWNER))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_owner.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);

				for( j = 0; j < pCalendarEvent->m_entities.size(); j++)
				{
					if ( stricmp(pCalendarEvent->m_entities[j]->GetKey(), strValue) == 0 )
					{
						m_owner.push_back(pCalendarEvent->m_entities[j]);
						break;
					}
				}
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	SAFE_FREE(it);
}

void CalendarDisplayAlarmEntity::Init()
{
	//BaseEntity::Init();

	m_description = NULL;
	m_triggerDuration = 0;
	m_owner.clear();
}
void CalendarDisplayAlarmEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_description);
	//for (int i = 0; i < (int)m_owner.size(); i ++)
	//	SAFE_DELETE(m_owner[i]);
	m_owner.clear();
}

//---------------------------------------------
//			CalendarRecurrenceEntity CLASS
//---------------------------------------------

CalendarRecurrenceEntity::CalendarRecurrenceEntity()
	: BaseEntity()
{
	Init();
}

CalendarRecurrenceEntity::CalendarRecurrenceEntity(std::string key, plist_t plist, CalendarEvent* pCalendarEvenvt)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, pCalendarEvenvt);
}

CalendarRecurrenceEntity::~CalendarRecurrenceEntity()
{
	Uninit();
}

plist_t CalendarRecurrenceEntity::GetPlist()
{
	plist_t rootNode = plist_new_dict(), childNode = NULL, grandChild = NULL;

	plist_dict_insert_item(rootNode, KEY_ENTITY_NAME, plist_new_string(RECURRENCE_ENTITY_NAME));

	childNode = plist_new_string(m_frequency);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_FREQUENCY, childNode);

	childNode = plist_new_uint(m_interval);
	if (childNode)
		plist_dict_insert_item(rootNode, KEY_INTERVAL, childNode);

	if ( m_untilDate )
		plist_dict_insert_item(rootNode, KEY_UNTIL_DATE, m_untilDate); //GetPlistFromTime(m_until));

	if (m_owner.size() > 0)
	{
		childNode = plist_new_array();

		for (int i = 0; i < (int)m_owner.size(); i++)
		{
			grandChild = plist_new_string(m_owner[i]->GetKey());
			if (grandChild)
				plist_array_append_item(childNode, grandChild);
		}

		if (childNode)
			plist_dict_insert_item(rootNode, KEY_OWNER, childNode);
	}

	return rootNode;
}

void CalendarRecurrenceEntity::Load(plist_t plist, CalendarEvent *pCalendarEvent)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i, j;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return ;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, KEY_FREQUENCY))
		{
			plist_get_string_val(subnode, &strValue);
			SetFrequency(strValue);
		}
		else if (!safe_strcmp(key, KEY_INTERVAL))
		{
			uint64_t val = 0;
			plist_get_uint_val(subnode, &val);
			SetInterval((int)val);
		}
		else if (!safe_strcmp(key, KEY_UNTIL_DATE))
		{
			//SetUntil(GetTimeFromPlist(subnode));
			m_untilDate = plist_copy(subnode);
		}
		else if (!safe_strcmp(key, KEY_OWNER))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			m_owner.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);

				for(j = 0; j < pCalendarEvent->m_entities.size(); j++)
				{
					if ( stricmp(pCalendarEvent->m_entities[j]->GetKey(), strValue) == 0 )
					{
						m_owner.push_back(pCalendarEvent->m_entities[j]);
						break;
					}
				}
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	SAFE_FREE(it);
}

void CalendarRecurrenceEntity::Init()
{
	//BaseEntity::Init();

	m_frequency = NULL;
	m_interval = 0;
	m_owner.clear();
	m_untilDate = NULL;

	memset(&m_until, 0, sizeof(SYSTEMTIME));
}
void CalendarRecurrenceEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_frequency);
	//for (int i = 0; i < (int)m_owner.size(); i ++)
	//	SAFE_DELETE(m_owner[i]);

	m_owner.clear();
}