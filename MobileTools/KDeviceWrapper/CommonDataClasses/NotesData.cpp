#include "stdafx.h"
#include "NotesData.h"
#include "root.h"
#include "MobileDeviceWrapper.h"

NotesData::NotesData()
{

}

NotesData::NotesData(CMobileDeviceWrapper *wrapper)
{
	Init();
	m_pParentWrapper = wrapper;
}

NotesData::~NotesData()
{
	Uninit();
}

void NotesData::Init()
{
	m_plist = NULL;
	m_entities.clear();
	m_parentPlist = NULL;
}

void NotesData::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);

	m_entities.clear();
}

int NotesData::LoadData()
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t entityName;
	char	*strValue = NULL;

	plist_dict_new_iter(m_plist, &it);
	plist_dict_next_item(m_plist, it, &key, &subnode);
	while (subnode)
	{
		entityName = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(entityName, &strValue);

		if (!safe_strcmp(strValue, NOTE_ENTITY_NAME))
			m_entities.push_back(new NotesDataEntity(this, key, subnode));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(m_plist, it, &key, &subnode);
	}

	SAFE_FREE(key);
	SAFE_FREE(it);

	if (m_parentPlist)
		plist_safe_free(m_parentPlist);

	return 0;
}

int NotesData::getCount() const
{
	return (int)m_entities.size();
}

plist_t NotesData::GetPlist() const
{
	plist_t rootNode = NULL;

	rootNode = plist_new_dict();

	for (int i = 0; i < (int)m_entities.size(); i++)
	{
		if (m_entities[i] == NULL)
			continue;

		plist_t childItem = m_entities[i]->GetPlist();
		if (childItem)
			//plist_dict_insert_item(rootNode, getNewUUID(), childItem);
			plist_dict_insert_item(rootNode, m_entities[i]->GetKey(), childItem);
	}

	return rootNode;
}

//---------------------------------------------
//			NotesDataEntity CLASS
//---------------------------------------------

NotesDataEntity::NotesDataEntity(NotesData *parent)
	: BaseEntity()
{
	Init();
	m_pParent = parent;
}

NotesDataEntity::NotesDataEntity(NotesData *parent, std::string key, plist_t plist)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist);
	m_pParent = parent;
}

NotesDataEntity::~NotesDataEntity()
{
	Uninit();
}

void NotesDataEntity::Load(plist_t plist)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	char	*strValue = NULL;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, KEY_SUBJECT))
		{
			plist_get_string_val(subnode, &strValue);
			SetSubject(strValue);
		}
		else if (!safe_strcmp(key, KEY_AUTHOR))
		{
			plist_get_string_val(subnode, &strValue);
			SetAuthor(strValue);
		}
		else if (!safe_strcmp(key, KEY_CONTENT))
		{
			plist_get_string_val(subnode, &strValue);
			SetContent(strValue);
		}
		else if (!safe_strcmp(key, KEY_CONTENT_TYPE))
		{
			plist_get_string_val(subnode, &strValue);
			SetContentType(strValue);
		}
		else if (!safe_strcmp(key, KEY_DATE_MODIFIED))
		{
			SetDateModified(GetTimeFromPlist(subnode));
		}
		else if (!safe_strcmp(key, KEY_DATE_CREATED))
		{
			SetDateCreated(GetTimeFromPlist(subnode));
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(strValue);
	SAFE_FREE(key);
	SAFE_FREE(it);
}

/************************************************************************
 * Function to get plist_t object from this object
 * Added by KHM. 20130704
************************************************************************/

plist_t NotesDataEntity::GetPlist()
{
	plist_t rootNode = plist_new_dict();
	plist_t createdTimePlist = NULL, modifiedTimePlist = NULL;

	if ( m_dateCreated.wYear == 0 && m_dateCreated.wMonth == 0 && m_dateCreated.wDay == 0 )
	{
		m_pParent->m_pParentWrapper->getCurrentDeviceTimePlist(&createdTimePlist);
		SYSTEMTIME systime = GetTimeFromPlist(createdTimePlist);
		systime = systime;
	}
	else
		createdTimePlist = GetPlistFromTime(m_dateCreated);

	if ( m_dateModified.wYear == 0 && m_dateModified.wMonth == 0 && m_dateModified.wDay == 0 )
		m_pParent->m_pParentWrapper->getCurrentDeviceTimePlist(&modifiedTimePlist);
	else
	{
		modifiedTimePlist = GetPlistFromTime(m_dateModified);
	}




	plist_dict_insert_item(rootNode,	KEY_ENTITY_NAME,	plist_new_string(NOTE_ENTITY_NAME));

	if (m_subject)
		plist_dict_insert_item(rootNode,	KEY_SUBJECT,		plist_new_string(m_subject));

	if (m_author)
		plist_dict_insert_item(rootNode,	KEY_AUTHOR,			plist_new_string(m_author));

	if (m_content)
		plist_dict_insert_item(rootNode,	KEY_CONTENT,		plist_new_string(m_content));

	if (m_contentType)
		plist_dict_insert_item(rootNode,	KEY_CONTENT_TYPE,	plist_new_string(m_contentType));

	plist_dict_insert_item(rootNode,	KEY_DATE_CREATED,	createdTimePlist);
	plist_dict_insert_item(rootNode,	KEY_DATE_MODIFIED,	modifiedTimePlist);

	return rootNode;
}

void NotesDataEntity::Init()
{
	//BaseEntity::Init();

	m_subject = NULL;
	m_author = NULL;
	m_contentType = NULL;
	m_content = NULL;
	memset(&m_dateCreated, 0, sizeof(SYSTEMTIME));
	memset(&m_dateModified, 0, sizeof(SYSTEMTIME));
}

void NotesDataEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_subject);
	SAFE_DELETE(m_author);
	SAFE_DELETE(m_content);
	SAFE_DELETE(m_contentType);
}