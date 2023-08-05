#include "stdafx.h"
#include "root.h"
#include "ContactsData.h"
#include "DllsWrapper.h"

SYSTEMTIME	NULLDATETIME = {};

ContactsData::ContactsData(bool bCreatedFromExe)
{
	m_pContactList = NULL,	m_pContactParentList = NULL;
	m_pEmailList = NULL, m_pEmailParentList = NULL;
	m_pPhoneNumberList = NULL, m_pPhoneNumberParentList = NULL;
	m_pStreetAddressList = NULL, m_pStreetAddressParentList = NULL;
	m_pUrlList = NULL, m_pUrlParentList = NULL;
	m_pRelNameList = NULL, m_pRelNameParentList = NULL;
	m_pDateList = NULL, m_pDateParentList = NULL;
	m_pIMList = NULL, m_pIMParentList = NULL;

	m_pContact = NULL;
	m_pEmail = NULL;
	m_pPhoneNumber = NULL;
	m_pStreetAddress = NULL;
	m_pURL = NULL;
	m_pDate = NULL;
	m_pRelatedNames = NULL;
	m_pIM = NULL;

}

ContactsData::~ContactsData()
{
	FreeMemory();
}

void ContactsData::FreeMemory()
{
	SAFE_DELETE(m_pContact);
	SAFE_DELETE(m_pEmail);
	SAFE_DELETE(m_pPhoneNumber);
	SAFE_DELETE(m_pStreetAddress);
	SAFE_DELETE(m_pURL);
	SAFE_DELETE(m_pDate);
	SAFE_DELETE(m_pRelatedNames);
	SAFE_DELETE(m_pIM);	

	SAFE_VECTOR_FREE(m_arrStrLabel);
}

void ContactsData::ClearAll()
{
	if ( m_pContact )	m_pContact->ClearAll();
	if ( m_pEmail )	m_pEmail->ClearAll();
	if ( m_pPhoneNumber )	m_pPhoneNumber->ClearAll();
	if ( m_pStreetAddress )	m_pStreetAddress->ClearAll();
	if ( m_pURL )	m_pURL->ClearAll();
	if ( m_pDate )	m_pDate->ClearAll();
	if ( m_pRelatedNames )	m_pRelatedNames->ClearAll();
	if ( m_pIM )	m_pIM->ClearAll();
}

bool ContactsData::AddEntity(plist_t plist, plist_t parentPlist)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	char *entityValue = NULL;
	bool bRet = true;

	if ( plist_get_node_type(plist) != PLIST_DICT )
		return false;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);

	if (subnode && plist_get_node_type(subnode) == PLIST_DICT)
	{
		plist_dict_iter it1 = NULL;
		char* key1 = NULL;
		plist_t subnode1 = NULL;

		SAFE_FREE(key);
		SAFE_FREE(it);
		plist_dict_new_iter(subnode, &it);
		plist_dict_next_item(subnode, it, &key, &subnode1);

		plist_t nameEntity = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(nameEntity, &entityValue);

		if (!safe_strcmp(entityValue, CONTACT_ENTITY_NAME) || !safe_strcmp(entityValue, CONTACT_ENTITY_GROUP))
			m_pContactList = plist, m_pContactParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_EMAIL))
			m_pEmailList = plist, m_pEmailParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_PHONENUMBER))
			m_pPhoneNumberList = plist, m_pPhoneNumberParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_STREETADDRESS))
			m_pStreetAddressList = plist, m_pStreetAddressParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_URL))
			m_pUrlList = plist, m_pUrlParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_RELATED_NAME))
			m_pRelNameList = plist, m_pRelNameParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_DATE))
			m_pDateList = plist, m_pDateParentList = parentPlist;
		else if (!safe_strcmp(entityValue, CONTACT_ENTITY_IM))
			m_pIMList = plist, m_pIMParentList = parentPlist;
		else
		{
			bRet = false;
		}

		SAFE_FREE(entityValue);
	}
	else
		bRet =false;

	free(key);
	SAFE_FREE(it);
	return bRet;
}

void ContactsData::LoadContactData(bool bImport)
{
	if (!m_pContactList)
		return;

	SAFE_DELETE(m_pContact);
	m_pContact = new ContactsContact(m_pContactList, bImport);
	if (m_pContactParentList)
		plist_safe_free(m_pContactParentList);
}

void ContactsData::LoadEmailData()
{
	if (!m_pEmailList)
		return;

	SAFE_DELETE(m_pEmail);
	m_pEmail = new ContactsEmail(m_pEmailList, m_pContact);
	if (m_pEmailParentList)
		plist_safe_free(m_pEmailParentList);
}

void ContactsData::LoadPhoneNumberData()
{
	if (!m_pPhoneNumberList)
		return;

	SAFE_DELETE(m_pPhoneNumber);
	m_pPhoneNumber = new ContactsPhoneNumber(m_pPhoneNumberList, m_pContact);
	if (m_pPhoneNumberParentList)
		plist_safe_free(m_pPhoneNumberParentList);
}

void ContactsData::LoadStreeetAddressData()
{
	if (!m_pStreetAddressList)
		return;

	SAFE_DELETE(m_pStreetAddress);
	m_pStreetAddress = new ContactsStreetAddress(m_pStreetAddressList, m_pContact);
	if (m_pStreetAddressParentList)
		plist_safe_free(m_pStreetAddressParentList);
}

void ContactsData::LoadUrlData()
{
	if (!m_pUrlList)
		return;

	SAFE_DELETE(m_pURL);
	m_pURL = new ContactsURL(m_pUrlList, m_pContact);
	if (m_pUrlParentList)
		plist_safe_free(m_pUrlParentList);
}

void ContactsData::LoadDateData()
{
	if (!m_pDateList)
		return;

	SAFE_DELETE(m_pDate);
	m_pDate = new ContactsDate(m_pDateList, m_pContact);
	if (m_pDateParentList)
		plist_safe_free(m_pDateParentList);
}

void ContactsData::LoadIMData()
{
	if (!m_pIMList)
		return;

	SAFE_DELETE(m_pIM);
	m_pIM = new ContactsIM(m_pIMList, m_pContact);
	if (m_pIMList)
		plist_safe_free(m_pIMParentList);
}

void ContactsData::LoadRelatedNameData()
{
	if (!m_pRelNameList)
		return;

	SAFE_DELETE(m_pRelatedNames);
	m_pRelatedNames = new ContactsRelatedNames(m_pRelNameList, m_pContact);
	if (m_pRelNameParentList)
		plist_safe_free(m_pRelNameParentList);
}

plist_t ContactsData::GetPlist(int nBackup)
{
/*
ContactsContact			*m_pContact;
ContactsEmail			*m_pEmail;
ContactsPhoneNumber		*m_pPhoneNumber;
ContactsStreetAddress	*m_pStreetAddress;
ContactsURL				*m_pURL;
ContactsDate			*m_pDate;
ContactsRelatedNames	*m_pRelatedNames;
*/
	plist_t rootNode = plist_new_dict(), childNode;

	if (m_pContact)
	{
		childNode = m_pContact->GetPlist(nBackup);
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_contact", childNode);
	}


	if (m_pEmail)
	{
		childNode = m_pEmail->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_email", childNode);
	}

	if (m_pPhoneNumber)
	{
		childNode = m_pPhoneNumber->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_phonenum", childNode);
	}

	if (m_pStreetAddress)
	{
		childNode = m_pStreetAddress->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_streetaddr", childNode);
	}

	if (m_pURL)
	{
		childNode = m_pURL->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_url", childNode);
	}

	if (m_pDate)
	{
		childNode = m_pDate->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_date", childNode);
	}

	if (m_pRelatedNames)
	{
		childNode = m_pRelatedNames->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_relatednames", childNode);
	}

	if (m_pIM)
	{
		childNode = m_pIM->GetPlist();
		if (childNode)
			plist_dict_insert_item(rootNode, "contact_IM", childNode);
	}

	return rootNode;
}

int ContactsData::LoadData(plist_t plist, bool bImport)
{
	plist_t childNode = NULL;

	childNode = plist_dict_get_item(plist, "contact_contact");
	if (childNode)
	{
		if (m_pContact == NULL)
			m_pContact = new ContactsContact();

		if (m_pContact->LoadData(childNode, bImport) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_email");
	if (childNode)
	{
		if (m_pEmail == NULL)
			m_pEmail = new ContactsEmail();

		if (m_pEmail->LoadData(childNode, m_pContact) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_phonenum");
	if (childNode)
	{
		if (m_pPhoneNumber == NULL)
			m_pPhoneNumber = new ContactsPhoneNumber();

		if (m_pPhoneNumber->LoadData(childNode, m_pContact) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_streetaddr");
	if (childNode)
	{
		if (m_pStreetAddress == NULL)
			m_pStreetAddress = new ContactsStreetAddress();

		if (m_pStreetAddress->LoadData(childNode, m_pContact) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_url");
	if (childNode)
	{
		if (m_pURL == NULL)
			m_pURL = new ContactsURL();

		if (m_pURL->LoadData(childNode, m_pContact) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_date");
	if (childNode)
	{
		if (m_pDate == NULL)
			m_pDate = new ContactsDate();

		if (m_pDate->LoadData(childNode, m_pContact) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_relatednames");
	if (childNode)
	{
		if (m_pRelatedNames == NULL)
			m_pRelatedNames = new ContactsRelatedNames();

		if (m_pRelatedNames->LoadData(childNode, m_pContact) < 0)
			return -1;
	}

	childNode = plist_dict_get_item(plist, "contact_IM");
	if (childNode)
	{
		if (m_pIM == NULL)
			m_pIM = new ContactsIM();

		if (m_pIM->LoadData(childNode, m_pContact) < 0)
			return -1;
	}
	
	return 0;
}

int ContactsData::getCount()
{
	int nCount = 0;

	if (m_pContact)
		nCount = m_pContact->m_contactEntities.size();

	return nCount;
}

int ContactsData::LoadData(char *sqlPath)
{
	sqlite3* myContactDb = NULL;
	int retcode = 0;
	sqlite3_stmt *stmt = NULL;
	
	retcode = g_pDllsWrapper->sqlite3_open(sqlPath, &myContactDb);
	if (retcode != SQLITE_OK)
	{
		g_pDllsWrapper->sqlite3_close(myContactDb);
		return ERR_SQL_OPEN;
	}

	SAFE_DELETE(m_pContact);
	m_pContact = new ContactsContact();
	m_pContact->LoadData(myContactDb);


	LoadLabelInfos(myContactDb);

	int nCounts = 0;

	// Load 
	SAFE_DELETE(m_pEmail);
	SAFE_DELETE(m_pPhoneNumber);
	m_pEmail = new ContactsEmail;
	m_pPhoneNumber = new ContactsPhoneNumber;

	g_pDllsWrapper->sqlite3_prepare(myContactDb,
		"SELECT UID, record_id, property, identifier, label, value, guid from ABMultiValue",
		-1, &stmt, 0);

	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{
		int UID = g_pDllsWrapper->sqlite3_column_int(stmt, 0);
		int record_id = g_pDllsWrapper->sqlite3_column_int(stmt, 1);
		int _property = g_pDllsWrapper->sqlite3_column_int(stmt, 2);
		int identifier = g_pDllsWrapper->sqlite3_column_int(stmt, 3);
		int label = g_pDllsWrapper->sqlite3_column_int(stmt, 4);
		char *_value = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 5);
		char *guid = (char*)g_pDllsWrapper->sqlite3_column_text(stmt, 6);

		ContactsContactEntity* pContacts = GetContactsNameEntity(record_id);
		if ( _property == 3 ) // phone number
		{
			ContactsPhoneNumberEntity *phonenum = new ContactsPhoneNumberEntity;
			//if ( strstr(_value, "07557") )
			//	phonenum->SetValue(_value);

			phonenum->SetValue(_value);
			if ( label >= 1 )
			phonenum->SetType(m_arrStrLabel[label - 1]);
			phonenum->SetKey(guid);
			phonenum->m_contact.push_back(pContacts);
			m_pPhoneNumber->AddEntity(phonenum);
		}
		else if ( _property == 4 ) // email address
		{
			ContactsEmailAddrEntity *emailAddr = new ContactsEmailAddrEntity;
			emailAddr->SetValue(_value);
			if ( label >= 1 )
			emailAddr->SetType(m_arrStrLabel[label - 1]);
			emailAddr->SetKey(guid);
			emailAddr->m_contact.push_back(pContacts);
			//emailAddr->AddContact(record_id, m_pContact);
			m_pEmail->AddEntity(emailAddr);
		}
		else if ( _property == 22 ) // web url
		{

		}
	}



	g_pDllsWrapper->sqlite3_close(myContactDb);
}

void ContactsData::LoadData(bool bImport)
{
	LoadContactData(bImport);
	LoadEmailData();
	LoadPhoneNumberData();
	LoadStreeetAddressData();
	LoadUrlData();
	LoadDateData();
	LoadRelatedNameData();
	LoadIMData();
}

ContactsContactEntity*		ContactsData::GetContactsNameEntity(char *key)
{
	if ( !key || !m_pContact )	return NULL;

	int nSize = m_pContact->m_contactEntities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( safe_strcmp(m_pContact->m_contactEntities[i]->GetKey(), key) == 0 )
			return m_pContact->m_contactEntities[i];
	}
	return NULL;
}

ContactsContactEntity*		ContactsData::GetContactsNameEntity(int rowID)
{
	int nContacts = m_pContact->m_contactEntities.size();;

	for(int i = 0; i < nContacts; i++)
	{
		if ( m_pContact->m_contactEntities[i]->m_rowid == rowID )
			return m_pContact->m_contactEntities[i];
	}
	return NULL;
}


ContactsGroupEntity*		ContactsData::GetContactsGroupEntity(char *key)
{
	if ( !key || !m_pContact )	return NULL;

	int nSize = m_pContact->m_groupEntities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pContact->m_groupEntities[i] )
		{
			ContactsGroupEntity *groupEntity = m_pContact->m_groupEntities[i];
			for(int j = 0; j < groupEntity->GetNumMembers(); j++)
			{
				if ( safe_strcmp(groupEntity->GetMember(j), key) == 0 )
					return groupEntity;
			}
		}
	}
	return NULL;
}

std::vector<ContactsEmailAddrEntity*>	ContactsData::GetContactsEmailEntity(char *key)
{
	std::vector<ContactsEmailAddrEntity*> retVal;
	if ( !key || !m_pEmail )	return retVal;

	int nSize = m_pEmail->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		ContactsEmailAddrEntity *entity = m_pEmail->m_entities[i];
		if ( entity )
		{
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
					retVal.push_back(entity);
			}
		}
	}
	return retVal;
}

std::vector<ContactsPhoneNumberEntity*>	ContactsData::GetContactsPhoneEntity(char *key)
{
	std::vector<ContactsPhoneNumberEntity*> retVal;

	if ( !key || !m_pPhoneNumber )	return retVal;

	int nSize = m_pPhoneNumber->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pPhoneNumber->m_entities[i] )
		{
			ContactsPhoneNumberEntity *entity = m_pPhoneNumber->m_entities[i];
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
					retVal.push_back(entity);
			}
		}
	}
	return retVal;
}

std::vector<ContactsStreetAddressEntity*> ContactsData::GetContactsStreetAddressEntity(char *key)
{
	std::vector<ContactsStreetAddressEntity*> retVal;
	if ( !key || !m_pStreetAddress )	return retVal;

	int nSize = m_pStreetAddress->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pStreetAddress->m_entities[i] )
		{
			ContactsStreetAddressEntity *entity = m_pStreetAddress->m_entities[i];
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
				{
					retVal.push_back(entity);
				}
			}
		}
	}
	return retVal;
}

std::vector<ContactsURLEntity*>			ContactsData::GetContactsURLEntity(char *key)
{
	std::vector<ContactsURLEntity*> retVal;
	if ( !key || !m_pURL  )	return retVal;

	int nSize = m_pURL->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pURL->m_entities[i] )
		{
			ContactsURLEntity *entity = m_pURL->m_entities[i];
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
					retVal.push_back(entity);
			}
		}
	}
	return retVal;
}

std::vector<ContactsDateEntity*>			ContactsData::GetContactsDateEntity(char *key)
{
	std::vector<ContactsDateEntity*> retVal;
	if ( !key || !m_pDate )	return retVal;

	int nSize = m_pDate->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pDate->m_entities[i] )
		{
			ContactsDateEntity *entity = m_pDate->m_entities[i];
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
					retVal.push_back(entity);
					//return entity;
			}
		}
	}
	return retVal;
}

std::vector<ContactsRelatedNamesEntity*>		ContactsData::GetContactsRelatedNamesEntity(char *key)
{
	std::vector<ContactsRelatedNamesEntity*>	retVal;
	if ( !key || !m_pRelatedNames )	return retVal;

	int nSize = m_pRelatedNames->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pRelatedNames->m_entities[i] )
		{
			ContactsRelatedNamesEntity *entity = m_pRelatedNames->m_entities[i];
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
					retVal.push_back(entity);
			}
		}
	}
	return retVal;
}

std::vector<ContactsIMEntity*>		ContactsData::GetContactsIMEntity(char *key)
{
	std::vector<ContactsIMEntity*>	retVal;
	if ( !key || !m_pIM )	return retVal;

	int nSize = m_pIM->m_entities.size();

	for(int i = 0; i < nSize; i++)
	{
		if ( m_pIM->m_entities[i] )
		{
			ContactsIMEntity *entity = m_pIM->m_entities[i];
			for(int j = 0; j < entity->m_contact.size(); j++)
			{
				if ( safe_strcmp(entity->m_contact[j]->GetKey(), key) == 0 )
					retVal.push_back(entity);
			}
		}
	}
	return retVal;
}

void		ContactsData::AddContactsContactEntity(ContactsContactEntity		 *entity)
{
	if ( !entity )	return;
	if ( !m_pContact )	m_pContact = new ContactsContact;

	m_pContact->AddContactEntity(entity);
}

void		ContactsData::AddContactsGroupEntity(ContactsGroupEntity		 *entity)
{
	if ( !entity )	return;
	if ( !m_pContact )	m_pContact = new ContactsContact;

	m_pContact->AddGroupEntity(entity);
}

void		ContactsData::AddContactsEmailAddrEntity(ContactsEmailAddrEntity *entity)
{
	if ( !entity )	return;
	if ( !m_pEmail )	m_pEmail = new ContactsEmail;

	m_pEmail->AddEntity(entity);
}

void		ContactsData::AddContactsPhoneNumberEntity(ContactsPhoneNumberEntity	 *entity)
{
	if ( !entity )	return;
	if ( !m_pPhoneNumber )	m_pPhoneNumber = new ContactsPhoneNumber;

	m_pPhoneNumber->AddEntity(entity);
}

void		ContactsData::AddContactsStreetAddressEntity(ContactsStreetAddressEntity *entity)
{
	if ( !entity )	return;
	if ( !m_pStreetAddress )	m_pStreetAddress = new ContactsStreetAddress;

	m_pStreetAddress->AddEntity(entity);
}

void		ContactsData::AddContactsURLEntity(ContactsURLEntity			 *entity)
{
	if ( !entity )	return;
	if ( !m_pURL )	m_pURL = new ContactsURL;

	m_pURL->AddEntity(entity);
}

void		ContactsData::AddContactsDateEntity(ContactsDateEntity			 *entity)
{
	if ( !entity )	return;
	if ( !m_pDate )	m_pDate = new ContactsDate;

	m_pDate->AddEntity(entity);
}

void		ContactsData::AddContactsRelatedNamesEntity(ContactsRelatedNamesEntity *entity)
{
	if ( !entity )	return;
	if ( !m_pRelatedNames )	m_pRelatedNames = new ContactsRelatedNames;

	m_pRelatedNames->AddEntity(entity);
}

void		ContactsData::AddContactsIMEntity(ContactsIMEntity			 *entity)
{
	if ( !entity )	return;
	if ( !m_pIM )	m_pIM = new ContactsIM;

	m_pIM->AddEntity(entity);
}

int ContactsData::LoadLabelInfos(sqlite3 *sqlDB)
{
	int nCount = 0;
	sqlite3_stmt *stmt = NULL;

	g_pDllsWrapper->sqlite3_prepare(sqlDB, "select value from ABMultiValueLabel", -1, &stmt, 0);

	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{
		char *strLabel = _strdup((const char*)g_pDllsWrapper->sqlite3_column_text(stmt, 0));
		if (strLabel && strncmp(strLabel, "_$!<", 4) == 0)
		{
			char *bufLabel = NULL;
			if ( bufLabel = strstr(strLabel, ">!$_") )
			{
				bufLabel[0] = NULL;
			}
			bufLabel = _strdup(MakeLower(strLabel + 4));
			free(strLabel);
			strLabel = bufLabel;
		}
		m_arrStrLabel.push_back( strLabel );
		//m_arrIdLabel.push_back(nCount);
		nCount++;
	}

	SAFE_sqlite_finalize(stmt);
	return nCount;
}

// char* ContactsData::GetLabelFromID(int id)
// {
// 	for ( int i = 0; i < m_arrIdLabel.size(); i++ )
// 		if ( m_arrIdLabel[i] == id )
// 			return m_arrStrLabel[i];
// }


//---------------------------------------------
//			ContactsContact CLASS
//---------------------------------------------
 ContactsContact::ContactsContact(bool bCreatedFromExe)
 {
 	Init();
 }

ContactsContact::ContactsContact(plist_t plist, bool bImport)
{
	Init();
	LoadData(plist, bImport);

}

ContactsContact::~ContactsContact()
{
	Uninit();
}

void ContactsContact::Init()
{
	m_contactEntities.clear();
	m_groupEntities.clear();
}

void ContactsContact::Uninit()
{
	int i;
	for (i = 0; i < (int)m_contactEntities.size(); i ++)
		SAFE_DELETE(m_contactEntities[i]);

	for (i = 0; i < (int)m_groupEntities.size(); i ++)
		SAFE_DELETE(m_groupEntities[i]);
}

plist_t	ContactsContact::GetPlist(int nBackupMode)
{
	int i, j;
	plist_t dict, subdict, arrayData;
	dict = plist_new_dict();
	

	ContactsContactEntity	*pContact = NULL;
	ContactsGroupEntity		*pGroup = NULL;

	for (i = 0; i < (int)m_contactEntities.size(); i ++)
	{
		pContact = m_contactEntities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_NAME));

		if (pContact->m_lastname)
			plist_dict_insert_item(subdict, KEY_LAST_NAME, plist_new_string(pContact->m_lastname));

		if (pContact->m_department)
			plist_dict_insert_item(subdict, KEY_DEPARTMENT, plist_new_string(pContact->m_department));

		if (pContact->m_title)
			plist_dict_insert_item(subdict, KEY_TITLE, plist_new_string(pContact->m_title));

		if (pContact->m_suffix)
			plist_dict_insert_item(subdict, KEY_SUFFIX, plist_new_string(pContact->m_suffix));

		if (pContact->m_firstname_yomi)
			plist_dict_insert_item(subdict, KEY_FIRST_NAME_YOMI, plist_new_string(pContact->m_firstname_yomi));

		if (pContact->m_lastname_yomi)
			plist_dict_insert_item(subdict, KEY_LAST_NAME_YOMI, plist_new_string(pContact->m_lastname_yomi));

		if (pContact->m_middlename)
			plist_dict_insert_item(subdict, KEY_MIDDLE_NAME, plist_new_string(pContact->m_middlename));

		if (pContact->m_companyname)
			plist_dict_insert_item(subdict, KEY_COMPANY_NAME, plist_new_string(pContact->m_companyname));

		if (VALID_TIME(pContact->m_birthday))
		{
			if ( nBackupMode != 2 )
			{
				plist_t pTime = GetPlistFromTime(pContact->m_birthday);
				plist_dict_insert_item(subdict, KEY_BIRTHDAY, pTime);
			}
			else
			{
				char strTime[40];
				sprintf(strTime, "%04d-%02d-%02d %02d:%02d:%02d"
					, pContact->m_birthday.wYear
					, pContact->m_birthday.wMonth
					, pContact->m_birthday.wDay
					, pContact->m_birthday.wHour
					, pContact->m_birthday.wMinute
					, pContact->m_birthday.wSecond
					);
				plist_dict_insert_item(subdict, KEY_BIRTHDAY, plist_new_string(strTime));
			}
		}

		if (pContact->m_image)
			plist_dict_insert_item(subdict, KEY_IMAGE, plist_new_data(pContact->m_image, pContact->m_imageSize));

		if (pContact->m_notes)
			plist_dict_insert_item(subdict, KEY_NOTES, plist_new_string(pContact->m_notes));

		if (pContact->m_nickname)
			plist_dict_insert_item(subdict, KEY_NICKNAME, plist_new_string(pContact->m_nickname));

		if (pContact->m_jobtitle)
			plist_dict_insert_item(subdict, KEY_JOB_TITLE, plist_new_string(pContact->m_jobtitle));

		if (pContact->m_displayascompany)
			plist_dict_insert_item(subdict, KEY_DISPASCOMP, plist_new_string(pContact->m_displayascompany));

		if (pContact->m_firstname)
			plist_dict_insert_item(subdict, KEY_FIRST_NAME, plist_new_string(pContact->m_firstname));

		if ( nBackupMode )
		{
			if (pContact->m_key)
				plist_dict_insert_item(dict, pContact->m_key, subdict);
		}
		else
		{
			SAFE_FREE(pContact->m_tmpKey);
			pContact->m_tmpKey = strdup(getNewUUID());
			plist_dict_insert_item(dict, pContact->m_tmpKey, subdict);		
		}
	}


	for (i = 0; i < (int)m_groupEntities.size(); i ++)
	{
		pGroup = m_groupEntities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_GROUP));
		if (pGroup->m_name)		plist_dict_insert_item(subdict, "name" , plist_new_string(pGroup->m_name));
		if (pGroup->m_members.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pGroup->m_members.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pGroup->GetMember(j)));
			plist_dict_insert_item(subdict, "members", arrayData);
		}

		if (pGroup->m_key)
			plist_dict_insert_item(dict, pGroup->m_key, subdict);
		else
			plist_dict_insert_item(dict, getNewUUID(), subdict);
	}

	return dict;
}

plist_t ContactsContact::GetContactsPlist(bool bNew)
{
	int i, j;
	plist_t dict, subdict, arrayData;
	dict = plist_new_dict();

	ContactsContactEntity	*pContact = NULL;

	for (i = 0; i < (int)m_contactEntities.size(); i ++)
	{
		pContact = m_contactEntities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_NAME));

		if (pContact->m_lastname)
			plist_dict_insert_item(subdict, KEY_LAST_NAME, plist_new_string(pContact->m_lastname));

		if (pContact->m_department)
			plist_dict_insert_item(subdict, KEY_DEPARTMENT, plist_new_string(pContact->m_department));

		if (pContact->m_title)
			plist_dict_insert_item(subdict, KEY_TITLE, plist_new_string(pContact->m_title));

		if (pContact->m_suffix)
			plist_dict_insert_item(subdict, KEY_SUFFIX, plist_new_string(pContact->m_suffix));

		if (pContact->m_firstname_yomi)
			plist_dict_insert_item(subdict, KEY_FIRST_NAME_YOMI, plist_new_string(pContact->m_firstname_yomi));

		if (pContact->m_lastname_yomi)
			plist_dict_insert_item(subdict, KEY_LAST_NAME_YOMI, plist_new_string(pContact->m_lastname_yomi));

		if (pContact->m_middlename)
			plist_dict_insert_item(subdict, KEY_MIDDLE_NAME, plist_new_string(pContact->m_middlename));

		if (pContact->m_companyname)
			plist_dict_insert_item(subdict, KEY_COMPANY_NAME, plist_new_string(pContact->m_companyname));

		if (VALID_TIME(pContact->m_birthday))
		{
			plist_dict_insert_item(subdict, KEY_BIRTHDAY, GetPlistFromTime(pContact->m_birthday));
			SYSTEMTIME time = GetTimeFromPlist(GetPlistFromTime(pContact->m_birthday));
			time = time;
		}

		if (pContact->m_image)
			plist_dict_insert_item(subdict, KEY_IMAGE, plist_new_data(pContact->m_image, pContact->m_imageSize));

		if (pContact->m_notes)
			plist_dict_insert_item(subdict, KEY_NOTES, plist_new_string(pContact->m_notes));

		if (pContact->m_nickname)
			plist_dict_insert_item(subdict, KEY_NICKNAME, plist_new_string(pContact->m_nickname));

		if (pContact->m_jobtitle)
			plist_dict_insert_item(subdict, KEY_JOB_TITLE, plist_new_string(pContact->m_jobtitle));

		if (pContact->m_displayascompany)
			plist_dict_insert_item(subdict, KEY_DISPASCOMP, plist_new_string(pContact->m_displayascompany));

		if (pContact->m_firstname)
			plist_dict_insert_item(subdict, KEY_FIRST_NAME, plist_new_string(pContact->m_firstname));

		if ( !bNew )
		{
			if (pContact->m_key)
				plist_dict_insert_item(dict, pContact->m_key, subdict);
		}
		else
		{
			SAFE_FREE(pContact->m_tmpKey);
			pContact->m_tmpKey = strdup(getNewUUID());
			plist_dict_insert_item(dict, pContact->m_tmpKey, subdict);		
		}
	}
	return dict;
}

plist_t ContactsContact::GetGroupsPlist(GROUP_MODE groupMode)
{
	int i, j;
	plist_t dict, subdict, arrayData;
	dict = plist_new_dict();

	ContactsGroupEntity		*pGroup = NULL;
	for (i = 0; i < (int)m_groupEntities.size(); i ++)
	{
		pGroup = m_groupEntities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_GROUP));
		if (pGroup->m_name)		plist_dict_insert_item(subdict, "name" , plist_new_string(pGroup->m_name));
		
		if (groupMode == GROUP_USING)
		{
			if (pGroup->m_members.size() > 0)		
			{
				arrayData = plist_new_array();
				for (j = 0; j < (int)pGroup->m_members.size(); j ++)
					plist_array_append_item(arrayData, plist_new_string(pGroup->GetMember(j)));
				plist_dict_insert_item(subdict, "members", arrayData);
			}
			plist_dict_insert_item(dict, pGroup->GetKey(), subdict);
		}
		else
		{
			char keyBuf[100] = "Group/";
			strcat(keyBuf, getNewUUID());
			pGroup->SetKey(keyBuf);
			plist_dict_insert_item(dict, pGroup->GetKey(), subdict);
		}
	}
	return dict;
}

int	ContactsContact::LoadData(sqlite3 *sqlDB)
{
	int nCounts = 0;
	sqlite3_stmt *stmt = NULL;

	g_pDllsWrapper->sqlite3_prepare(sqlDB,
		ADDRESSBOOK_SELECT,
		-1, &stmt, 0);

	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{
		ContactsContactEntity *newContact = new ContactsContactEntity();

		int i = 0;
		int ROWID						= g_pDllsWrapper->sqlite3_column_int(stmt, i);
		i++;
		char *First						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i);	
		i++;
		char *Last						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *Middle					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//FirstPhonetic 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//MiddlePhonetic					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//LastPhonetic 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//Organization 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//Department 						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *Note						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//Kind 							= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		double Birthday 				= g_pDllsWrapper->sqlite3_column_double(stmt, i); 					
		i++;
		char *JobTitle 						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *Nickname					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *Prefix 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *Suffix 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//FirstSort 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//LastSort 						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		double CreationDate 			= g_pDllsWrapper->sqlite3_column_double(stmt, i); 					
		i++;
		double ModificationDate 		= g_pDllsWrapper->sqlite3_column_double(stmt, i); 					
		i++;
		//CompositeNameFallback 			= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//ExternalIdentifier				= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//ExternalModificationTag			= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//ExternalUUID					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//StoreID							= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *DisplayName				= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//ExternalRepresentation BLOB	= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//FirstSortSection				= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//LastSortSection				= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//FirstSortLanguageIndex		= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//LastSortLanguageIndex			= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//PersonLink					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//ImageURI 						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//IsPreferredName				= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		char *guid						= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;
		//PhonemeData 					= (char*)g_pDllsWrapper->sqlite3_column_text(stmt, i); 					
		i++;


		newContact->SetRowID(ROWID);

		//SetEntityName(strValue);
		newContact->SetFirstName(First);
		newContact->SetMiddleName(Middle);
		newContact->SetLastName(Last);
		//newContact->SetDepartment(strValue);
		newContact->SetTitle(DisplayName);
		newContact->SetSuffix(Suffix);
		//newContact->SetFirstNameYomi(strValue);
		//newContact->SetLastNameYomi(strValue);
		//newContact->SetCompanyName(strValue);		
		newContact->SetBirthday(Birthday ? DoubleToSystemTime(Birthday) : NULLDATETIME);

		//newContact->SetImage(data, (int)len);
		newContact->SetNotes(Note);
		newContact->SetNickName(Nickname);
		newContact->SetJobTitle(JobTitle);
		//newContact->SetDisplayAsCompany(strValue);

		newContact->SetCreatedTime(DoubleToSystemTime(CreationDate));
		newContact->SetModifiedTime(DoubleToSystemTime(ModificationDate));
		newContact->SetKey(guid);

		AddContactEntity(newContact);
		nCounts++;
	}

	SAFE_sqlite_finalize(stmt);
	return nCounts;
}

int	ContactsContact::LoadData(plist_t plist, bool bImport)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_NAME))
			m_contactEntities.push_back(new ContactsContactEntity(key, subnode, bImport));
		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	SAFE_FREE(it);

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		entityName = plist_dict_get_item(subnode, KEY_ENTITY_NAME);
		plist_get_string_val(entityName, &strValue);

		if (!safe_strcmp(strValue, CONTACT_ENTITY_GROUP))
		{
			m_groupEntities.push_back(new ContactsGroupEntity(key, subnode, this));
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsContact::AddContactEntity(ContactsContactEntity *newEntity)
{
	for(int i = 0; i < m_contactEntities.size(); i++)
		if ( safe_strcmp(m_contactEntities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_contactEntities.push_back(newEntity);
	return 0;
}

int ContactsContact::AddGroupEntity(ContactsGroupEntity *newEntity)
{
	for(int i = 0; i < m_groupEntities.size(); i++)
		if ( safe_strcmp(m_groupEntities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_groupEntities.push_back(newEntity);
	return 0;
}

int	ContactsContact::RemapContactsKey(plist_t pRecv)
{
	if ( pRecv == NULL )
		return ERR_INVALID_PACKET;

	if ( plist_array_get_size(pRecv) <= 0 )
	{
		return ERR_INVALID_PACKET;
	}

	plist_t sdm = plist_array_get_item(pRecv, 0);
	if ( plist_get_node_type(sdm) != PLIST_STRING)
	{
		return ERR_INVALID_PACKET;
	}

	char * strkind = NULL;
	plist_get_string_val(sdm, &strkind);
	if ( safe_strcmp(strkind, IDM_SDM_REMAP))
	{
		return ERR_INVALID_PACKET;
	}
	SAFE_FREE(strkind);

	plist_t dictcontacts = plist_array_get_item(pRecv, 2);
	if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
	{
		return ERR_INVALID_PACKET;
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
			return ERR_INVALID_PACKET;
		}
		plist_get_string_val(subnode, &strValue);

		for(int i = 0; m_contactEntities.size(); i++)
		{
			if ( safe_strcmp(m_contactEntities[i]->GetTmpKey(), key) == 0 )
			{
				m_contactEntities[i]->SetKey(strValue);
				break;
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(dictcontacts, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return ERR_OK;
}

int	ContactsContact::RemapGroupsKey(plist_t pRecv)
{
	if ( pRecv == NULL )
		return ERR_INVALID_PACKET;

	if ( plist_array_get_size(pRecv) <= 0 )
	{
		return ERR_INVALID_PACKET;
	}

	plist_t sdm = plist_array_get_item(pRecv, 0);
	if ( plist_get_node_type(sdm) != PLIST_STRING)
	{
		return ERR_INVALID_PACKET;
	}

	char * strkind = NULL;
	plist_get_string_val(sdm, &strkind);
	if ( safe_strcmp(strkind, IDM_SDM_REMAP))
	{
		return ERR_INVALID_PACKET;
	}
	SAFE_FREE(strkind);

	plist_t dictcontacts = plist_array_get_item(pRecv, 2);
	if ( plist_get_node_type(dictcontacts) != PLIST_DICT)
	{
		return ERR_INVALID_PACKET;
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
			return ERR_INVALID_PACKET;
		}
		plist_get_string_val(subnode, &strValue);

		for(int i = 0; m_groupEntities.size(); i++)
		{
			if ( safe_strcmp(m_groupEntities[i]->GetKey(), key) == 0 )
			{
				m_groupEntities[i]->SetKey(strValue);
				break;
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(dictcontacts, it, &key, &subnode);
	}

	SAFE_FREE(it);
	return ERR_OK;
}


ContactsContactEntity* ContactsContact::GetConactsEntity(char *key)
{
	int nContacts = m_contactEntities.size();
	int i = 0;
	if ( nContacts > 0 )
	{
		for (i = 0; i < m_contactEntities.size(); i++)
		{
			if ( !safe_strcmp(m_contactEntities[i]->GetKey(), key) )
				return m_contactEntities[i];
		}
		return NULL;
	}
	else
		return NULL;
}

ContactsContactEntity* ContactsContact::GetConactsEntity(int rowId)
{
	int nContacts = m_contactEntities.size();
	int i = 0;
	if ( nContacts > 0 )
	{
		for (i = 0; i < m_contactEntities.size(); i++)
		{
			if ( m_contactEntities[i] && m_contactEntities[i]->m_rowid == rowId )
				return m_contactEntities[i];
		}
		return NULL;
	}
	else
		return NULL;
}
//---------------------------------------------
//			ContactsEmail CLASS
//---------------------------------------------
ContactsEmail::ContactsEmail(bool bCreatedFromExe)
{
	Init();
}

ContactsEmail::ContactsEmail(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsEmail::~ContactsEmail()
{
	Uninit();
}

void ContactsEmail::Init()
{
	m_entities.clear();
}

void ContactsEmail::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

plist_t	ContactsEmail::GetPlist()
{
	int i, j;
	plist_t dict, subdict, arrayData;
	dict = plist_new_dict();


	ContactsEmailAddrEntity	*pEntity = NULL;

	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_EMAIL));
		if (pEntity->m_type)		plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
		else	plist_dict_insert_item(subdict, "type", plist_new_string("home"));
		if (pEntity->m_value)		plist_dict_insert_item(subdict, "value", plist_new_string(pEntity->m_value));
		if (pEntity->m_label)		plist_dict_insert_item(subdict, "label", plist_new_string(pEntity->m_label));
		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		//if (pEntity->m_key)
		{
// 			char *orgKey = pEntity->m_key;
// 			char key[6];
// 			sprintf(key, "XXX%d", /*m_entities.size() -*/ (orgKey[safe_strlen(orgKey) - 1] - '0'));
			pEntity->SetKey(getNewUUID());
// 			SAFE_DELETE(pEntity->m_key);
// 			pEntity->m_key = strdup(getNewUUID());
			plist_dict_insert_item(dict, pEntity->m_key, subdict);
		}

		//if (pEntity->m_key)
		//	plist_dict_insert_item(dict, pEntity->m_key, subdict);
	}

	return dict;
}

int	ContactsEmail::LoadData(sqlite3* sqlDB, ContactsContact *pContacts)
{
	int nCounts = 0;
	sqlite3_stmt *stmt = NULL;

	g_pDllsWrapper->sqlite3_prepare(sqlDB,
		ADDRESSBOOK_SELECT,
		-1, &stmt, 0);

	while (g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{
		ContactsEmailAddrEntity *newEmail = new ContactsEmailAddrEntity();

	}
	return 0;
}

int	ContactsEmail::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_EMAIL))
			m_entities.push_back(new ContactsEmailAddrEntity(key, subnode, contacts));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsEmail::AddEntity(ContactsEmailAddrEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}

//---------------------------------------------
//			ContactsPhoneNumber CLASS
//---------------------------------------------
ContactsPhoneNumber::ContactsPhoneNumber(bool bCreatedFromExe)
{
	Init();
}

ContactsPhoneNumber::ContactsPhoneNumber(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsPhoneNumber::~ContactsPhoneNumber()
{
	Uninit();
}

void ContactsPhoneNumber::Init()
{
	m_entities.clear();
}

void ContactsPhoneNumber::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

plist_t	ContactsPhoneNumber::GetPlist()
{
	int i, j;
	plist_t dict, subdict, arrayData;
	ContactsPhoneNumberEntity	*pEntity = NULL;

	dict = plist_new_dict();
	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_PHONENUMBER));

		
		
		if ( _strcmpi(pEntity->m_type, "iphone") == 0 )
		{
			plist_dict_insert_item(subdict, "type", plist_new_string("other"));
			plist_dict_insert_item(subdict, "label", plist_new_string("iPhone"));
		}
		else
		{
			plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
			if (pEntity->m_label)		plist_dict_insert_item(subdict, "label", plist_new_string(pEntity->m_label));
		}
		
		if (pEntity->m_value)		plist_dict_insert_item(subdict, "value", plist_new_string(pEntity->m_value));

		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		SAFE_DELETE(pEntity->m_key);
		pEntity->m_key = strdup(getNewUUID());
		plist_dict_insert_item(dict, pEntity->m_key, subdict);

		//if (pEntity->m_key)
		//{
		//	char *orgKey = pEntity->m_key;
		//	char key[6];
		//	sprintf(key, "XXX%d", /*m_entities.size() -*/ (orgKey[safe_strlen(orgKey) - 1] - '0'));
		//	plist_dict_insert_item(dict, key, subdict);
		//}
	}

	return dict;
}

int	ContactsPhoneNumber::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_PHONENUMBER))
		{
			m_entities.insert(m_entities.begin(), new ContactsPhoneNumberEntity(key, subnode, contacts));
			//m_entities.push_back(new ContactsPhoneNumberEntity(key, subnode));
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsPhoneNumber::AddEntity(ContactsPhoneNumberEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}

//---------------------------------------------
//			ContactsStreetAddress CLASS
//---------------------------------------------
ContactsStreetAddress::ContactsStreetAddress(bool bCreatedFromExe)
{
	Init();
}

ContactsStreetAddress::ContactsStreetAddress(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsStreetAddress::~ContactsStreetAddress()
{
	Uninit();
}

void ContactsStreetAddress::Init()
{
	m_entities.clear();
}

plist_t	ContactsStreetAddress::GetPlist()
{
	int i, j;
	plist_t dict, subdict, arrayData;
	ContactsStreetAddressEntity	*pEntity = NULL;

	dict = plist_new_dict();
	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_STREETADDRESS));
		if (pEntity->m_type)			plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
		if (pEntity->m_value)		plist_dict_insert_item(subdict, "value", plist_new_string(pEntity->m_value));
		if (pEntity->m_label)		plist_dict_insert_item(subdict, "label", plist_new_string(pEntity->m_label));
		if (pEntity->m_postalcode)		plist_dict_insert_item(subdict, "postal code", plist_new_string(pEntity->m_postalcode));
		if (pEntity->m_city)		plist_dict_insert_item(subdict, "city", plist_new_string(pEntity->m_city));
		if (pEntity->m_state)		plist_dict_insert_item(subdict, "state", plist_new_string(pEntity->m_state));
		if (pEntity->m_country)		plist_dict_insert_item(subdict, "country", plist_new_string(pEntity->m_country));
		if (pEntity->m_countrycode)		plist_dict_insert_item(subdict, "country code", plist_new_string(pEntity->m_countrycode));
		if (pEntity->m_street)		plist_dict_insert_item(subdict, "street", plist_new_string(pEntity->m_street));
		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		SAFE_DELETE(pEntity->m_key);
		pEntity->m_key = strdup(getNewUUID());
		plist_dict_insert_item(dict, pEntity->m_key, subdict);

//		if (pEntity->m_key)
//		{
//			plist_dict_insert_item(dict, "XXX", subdict);
////			plist_dict_insert_item(dict, pEntity->m_key, subdict);
//		}
	}

	return dict;
}

void ContactsStreetAddress::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

int	ContactsStreetAddress::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_STREETADDRESS))
			m_entities.push_back(new ContactsStreetAddressEntity(key, subnode, contacts));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsStreetAddress::AddEntity(ContactsStreetAddressEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}

//---------------------------------------------
//			ContactsURL CLASS
//---------------------------------------------
ContactsURL::ContactsURL(bool bCreatedFromExe)
{
	Init();
}

ContactsURL::ContactsURL(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsURL::~ContactsURL()
{
	Uninit();
}

void ContactsURL::Init()
{
	m_entities.clear();
}

void ContactsURL::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

plist_t	ContactsURL::GetPlist()
{
	int i, j;
	plist_t dict = NULL, subdict, arrayData;
	ContactsURLEntity	*pEntity = NULL;

	if ( m_entities.size() > 0)
		dict = plist_new_dict();

	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		if (m_entities[i] == NULL)
			continue;

		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_URL));
		if (pEntity->m_type)			plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
		if (pEntity->m_value)		plist_dict_insert_item(subdict, "value", plist_new_string(pEntity->m_value));
		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		SAFE_DELETE(pEntity->m_key);
		pEntity->m_key = strdup(getNewUUID());
		plist_dict_insert_item(dict, pEntity->m_key, subdict);

		//if (pEntity->m_key)
		//{
		//	char *orgKey = pEntity->m_key;
		//	char key[6];
		//	sprintf(key, "XXX%d",/* m_entities.size() -*/ (orgKey[safe_strlen(orgKey) - 1] - '0'));
		//	plist_dict_insert_item(dict, key, subdict);
		//}

		//if (pEntity->m_key)
		//	plist_dict_insert_item(dict, pEntity->m_key, subdict);
	}

	return dict;
}

int	ContactsURL::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_URL))
			m_entities.push_back(new ContactsURLEntity(key, subnode, contacts));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsURL::AddEntity(ContactsURLEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}

//---------------------------------------------
//			ContactsDate CLASS
//---------------------------------------------
ContactsDate::ContactsDate(bool bCreatedFromExe)
{
	Init();
}

ContactsDate::ContactsDate(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsDate::~ContactsDate()
{
	Uninit();
}

void ContactsDate::Init()
{
	m_entities.clear();
}

void ContactsDate::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

plist_t	ContactsDate::GetPlist()
{
	int i, j;
	plist_t dict, subdict, arrayData;
	ContactsDateEntity	*pEntity = NULL;

	dict = plist_new_dict();
	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		if (m_entities[i] == NULL)
			continue;

		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_DATE));
		if (pEntity->m_type)			plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
		if (VALID_TIME(pEntity->m_value))		plist_dict_insert_item(subdict, "value", GetPlistFromTime(pEntity->m_value));
		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		if (pEntity->m_key)
			plist_dict_insert_item(dict, pEntity->m_key, subdict);
	}

	return dict;
}

int	ContactsDate::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_DATE))
			m_entities.push_back(new ContactsDateEntity(key, subnode, contacts));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsDate::AddEntity(ContactsDateEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}
//---------------------------------------------
//			ContactsRelatedNames CLASS
//---------------------------------------------
ContactsRelatedNames::ContactsRelatedNames(bool bCreatedFromExe)
{
	Init();
}

ContactsRelatedNames::ContactsRelatedNames(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsRelatedNames::~ContactsRelatedNames()
{
	Uninit();
}

void ContactsRelatedNames::Init()
{
	m_entities.clear();
}

void ContactsRelatedNames::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

plist_t	ContactsRelatedNames::GetPlist()
{
	int i, j;
	plist_t dict, subdict, arrayData;
	ContactsRelatedNamesEntity	*pEntity = NULL;

	dict = plist_new_dict();
	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		if (m_entities[i] == NULL)
			continue;

		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_RELATED_NAME));
		if (pEntity->m_type)			plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
		if (pEntity->m_value)		plist_dict_insert_item(subdict, "value", plist_new_string(pEntity->m_value));
		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		SAFE_DELETE(pEntity->m_key);
		pEntity->m_key = strdup(getNewUUID());
		plist_dict_insert_item(dict, pEntity->m_key, subdict);
		//if (pEntity->m_key)
		//	plist_dict_insert_item(dict, pEntity->m_key, subdict);
	}

	return dict;
}

int	ContactsRelatedNames::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_RELATED_NAME))
			m_entities.push_back(new ContactsRelatedNamesEntity(key, subnode, contacts));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsRelatedNames::AddEntity(ContactsRelatedNamesEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}

//---------------------------------------------
//			ContactsRelatedNames CLASS
//---------------------------------------------
ContactsIM::ContactsIM(bool bCreatedFromExe)
{
	Init();
}

ContactsIM::ContactsIM(plist_t plist, ContactsContact *contacts)
{
	Init();
	LoadData(plist, contacts);

}

ContactsIM::~ContactsIM()
{
	Uninit();
}

void ContactsIM::Init()
{
	m_entities.clear();
}

void ContactsIM::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

plist_t	ContactsIM::GetPlist()
{
	int i, j;
	plist_t dict, subdict, arrayData;
	ContactsIMEntity	*pEntity = NULL;

	dict = plist_new_dict();
	for (i = 0; i < (int)m_entities.size(); i ++)
	{
		if (m_entities[i] == NULL)
			continue;

		pEntity = m_entities[i];

		subdict = plist_new_dict();
		plist_dict_insert_item(subdict, KEY_ENTITY_NAME, plist_new_string(CONTACT_ENTITY_IM));
		if (pEntity->m_service)			plist_dict_insert_item(subdict, "service", plist_new_string(pEntity->m_service));
		if (pEntity->m_type)			plist_dict_insert_item(subdict, "type", plist_new_string(pEntity->m_type));
		if (pEntity->m_user)			plist_dict_insert_item(subdict, "user", plist_new_string(pEntity->m_user));
		if (pEntity->m_contact.size() > 0)		
		{
			arrayData = plist_new_array();
			for (j = 0; j < (int)pEntity->m_contact.size(); j ++)
				plist_array_append_item(arrayData, plist_new_string(pEntity->GetContact(j)));
			plist_dict_insert_item(subdict, "contact", arrayData);
		}

		SAFE_DELETE(pEntity->m_key);
		pEntity->m_key = strdup(getNewUUID());
		plist_dict_insert_item(dict, pEntity->m_key, subdict);

		//if (pEntity->m_key)
		//	plist_dict_insert_item(dict, pEntity->m_key, subdict);
	}

	return dict;
}

int	ContactsIM::LoadData(plist_t plist, ContactsContact *contacts)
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

		if (!safe_strcmp(strValue, CONTACT_ENTITY_IM))
			m_entities.push_back(new ContactsIMEntity(key, subnode, contacts));

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);

	return 0;
}

int ContactsIM::AddEntity(ContactsIMEntity *newEntity)
{
	for(int i = 0; i < m_entities.size(); i++)
		if ( safe_strcmp(m_entities[i]->GetKey(), newEntity->GetKey()) == 0 )
			return -1;
	m_entities.push_back(newEntity);
	return 0;
}

//---------------------------------------------
//			ContactsContactEntity CLASS
//---------------------------------------------
ContactsContactEntity::ContactsContactEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsContactEntity::ContactsContactEntity(std::string key, plist_t plist, bool bImport)
	: BaseEntity (key, plist)
{
	Init();
	LoadFromPlist(plist, bImport);
}

ContactsContactEntity::~ContactsContactEntity()
{
	Uninit();
}

void ContactsContactEntity::LoadFromPlist(plist_t plist, bool bImport)
{
	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	char	*strValue = NULL;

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
		else if (!safe_strcmp(key, KEY_LAST_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetLastName(strValue);
		}
		else if (!safe_strcmp(key, KEY_DEPARTMENT))
		{
			plist_get_string_val(subnode, &strValue);
			SetDepartment(strValue);
		}
		else if (!safe_strcmp(key, KEY_TITLE))
		{
			plist_get_string_val(subnode, &strValue);
			SetTitle(strValue);
		}
		else if (!safe_strcmp(key, KEY_SUFFIX))
		{
			plist_get_string_val(subnode, &strValue);
			SetSuffix(strValue);
		}
		else if (!safe_strcmp(key, KEY_FIRST_NAME_YOMI))
		{
			plist_get_string_val(subnode, &strValue);
			SetFirstNameYomi(strValue);
		}
		else if (!safe_strcmp(key, KEY_LAST_NAME_YOMI))
		{
			plist_get_string_val(subnode, &strValue);
			SetLastNameYomi(strValue);
		}
		else if (!safe_strcmp(key, KEY_MIDDLE_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetMiddleName(strValue);
		}
		else if (!safe_strcmp(key, KEY_COMPANY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetCompanyName(strValue);
		}
		else if (!safe_strcmp(key, KEY_BIRTHDAY))
		{
			plist_t pTime = NULL;
			if ( !bImport )
			{
				SetBirthday(GetTimeFromPlist(subnode));
			}
			else
			{
// 				char strTime[40];
// 				sprintf(strTime, "%02d-%02d-%02d %02d:%02d:%02d"
// 					, pContact->m_birthday.wYear
// 					, pContact->m_birthday.wMonth
// 					, pContact->m_birthday.wDay
// 					, pContact->m_birthday.wHour
// 					, pContact->m_birthday.wMinute
// 					, pContact->m_birthday.wSecond
// 					);
// 				plist_dict_insert_item(subdict, KEY_BIRTHDAY, plist_new_string(strTime)				
				char *strTime = NULL;
				plist_get_string_val(subnode, &strTime);
				SYSTEMTIME time;
				memset(&time, 0, sizeof(time));
				if ( strTime )
					sscanf(strTime, "%04d-%02d-%02d %02d:%02d:%02d"
						, &time.wYear
						, &time.wMonth
						, &time.wDay
						, &time.wHour
						, &time.wMinute
						, &time.wSecond
						);
				SetBirthday(time);
			}
			//g_pCurrentDevice->getCurrentDeviceTimePlist(&pTime);
			//SYSTEMTIME devTime = GetTimeFromPlist(pTime);
		}
		else if (!safe_strcmp(key, KEY_IMAGE))
		{
			uint64_t len = 0;
			char *data = NULL;
			plist_get_data_val(subnode, &data, &len);
			SetImage(data, (int)len);
			SAFE_FREE(data);
		}
		else if (!safe_strcmp(key, KEY_NOTES))
		{
			plist_get_string_val(subnode, &strValue);
			SetNotes(strValue);
		}
		else if (!safe_strcmp(key, KEY_NICKNAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetNickName(strValue);
		}
		else if (!safe_strcmp(key, KEY_JOB_TITLE))
		{
			plist_get_string_val(subnode, &strValue);
			SetJobTitle(strValue);
		}
		else if (!safe_strcmp(key, KEY_DISPASCOMP))
		{
			plist_get_string_val(subnode, &strValue);
			SetDisplayAsCompany(strValue);
		}
		else if (!safe_strcmp(key, KEY_FIRST_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetFirstName(strValue);
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	

	SAFE_FREE(it);
}


void ContactsContactEntity::Init()
{
	//BaseEntity::Init();

	m_lastname = NULL;
	m_department = NULL;
	m_title = NULL;
	m_suffix = NULL;
	m_firstname_yomi = NULL;
	m_lastname_yomi = NULL;
	m_middlename = NULL;
	m_companyname = NULL;
	m_image = NULL;
	m_imageSize = 0;
	m_notes = NULL;
	m_nickname = NULL;
	m_displayascompany = NULL;
	m_jobtitle = NULL;
	m_firstname = NULL;

	m_tmpKey = NULL;

	m_rowid = 0;

	memset(&m_birthday, 0, sizeof(m_birthday));

	memset(&m_createdTime, 0, sizeof(m_createdTime));
	memset(&m_modifiedTime, 0, sizeof(m_modifiedTime));
}

void ContactsContactEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_lastname);
	SAFE_DELETE(m_department);
	SAFE_DELETE(m_title);
	SAFE_DELETE(m_suffix);
	SAFE_DELETE(m_firstname_yomi);
	SAFE_DELETE(m_lastname_yomi);
	SAFE_DELETE(m_middlename);
	SAFE_DELETE(m_companyname);
	SAFE_DELETE(m_image);
	SAFE_DELETE(m_notes);
	SAFE_DELETE(m_nickname);
	SAFE_DELETE(m_displayascompany);
	SAFE_DELETE(m_jobtitle);
	SAFE_DELETE(m_firstname);

	SAFE_FREE(m_tmpKey);
}

//---------------------------------------------
//			ContactsGroupEntity CLASS
//---------------------------------------------

ContactsGroupEntity::ContactsGroupEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsGroupEntity::ContactsGroupEntity(std::string key, plist_t plist, ContactsContact *contact)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contact);
}

ContactsGroupEntity::~ContactsGroupEntity()
{
	Uninit();
}

// ContactsGroupEntity::ContactsGroupEntity(ContactsGroupEntity& contGroup) : BaseEntity(contGroup)
// {
// 	Init();
// 	if ( contGroup.GetName() )
// 	{
// 		SAFE_DELETE(m_name);
// 		m_name = strdup(contGroup.GetName());
// 	}
// 	if ( contGroup.m_members.size() > 0)
// 	{		
// 		m_members.clear();
// 		for (int i = 0; i < contGroup.GetNumMembers(); i++)
// 		{
// 			m_members.push_back(strdup(contGroup.GetMember(i)));
// 		}
// 	}
// }

void ContactsGroupEntity::Load(plist_t plist, ContactsContact *contacts)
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
		else if (!safe_strcmp(key, "name"))
		{
			plist_get_string_val(subnode, &strValue);
			SetName(strValue);
		}
		else if (!safe_strcmp(key, "members"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			m_members.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				
				AddMember(strValue, contacts);
				//m_members.push_back(_strdup(strValue));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}
	
	if ( !m_name || !safe_strlen(m_name) )
		SetName("Contacts");

	SAFE_FREE(it);
	//delete pDic;
}

void ContactsGroupEntity::Init()
{
	//BaseEntity::Init();

	m_name = NULL;
	m_members.clear();
}
void ContactsGroupEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_name);
	//for (int i = 0; i < (int)m_members.size(); i ++)
	//	SAFE_DELETE(m_members[i]);
}

void ContactsGroupEntity::AddMember(char *newMember, ContactsContact *contacts) 
{
	for (int i = 0; i < m_members.size(); i++)
		if ( safe_strcmp(m_members[i]->GetKey(), newMember) == 0 )
			return ;
	m_members.push_back(contacts->GetConactsEntity(newMember));
}

//---------------------------------------------
//			ContactsEmailAddrEntity CLASS
//---------------------------------------------

ContactsEmailAddrEntity::ContactsEmailAddrEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsEmailAddrEntity::ContactsEmailAddrEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsEmailAddrEntity::~ContactsEmailAddrEntity()
{
	Uninit();
}

void ContactsEmailAddrEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "value"))
		{
			plist_get_string_val(subnode, &strValue);
			SetValue(strValue);
		}
		else if (!safe_strcmp(key, "label"))
		{
			plist_get_string_val(subnode, &strValue);
			SetLabel(strValue);
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				AddContact(strValue, contacts);
				//m_contact.push_back(_strdup(strValue));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsEmailAddrEntity::Init()
{
	//BaseEntity::Init();

	m_type = NULL;
	m_value = NULL;
	m_label = NULL;
	m_contact.clear();
}

void ContactsEmailAddrEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_type);
	SAFE_DELETE(m_value);
	SAFE_DELETE(m_label);

	//for (int i = 0; i < (int)m_contact.size(); i ++)
	//	SAFE_DELETE(m_contact[i]);
	m_contact.clear();
}

void	ContactsEmailAddrEntity::AddContact(char *newContact, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}
//---------------------------------------------
//			ContactsPhoneNumberEntity CLASS
//---------------------------------------------

ContactsPhoneNumberEntity::ContactsPhoneNumberEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsPhoneNumberEntity::ContactsPhoneNumberEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsPhoneNumberEntity::~ContactsPhoneNumberEntity()
{
	Uninit();
}

void ContactsPhoneNumberEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "value"))
		{
			plist_get_string_val(subnode, &strValue);
			SetValue(strValue);
		}
		else if (!safe_strcmp(key, "label"))
		{
			plist_get_string_val(subnode, &strValue);
			SetLabel(strValue);
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				AddContact(strValue, contacts);
				//this->m_contact.push_back(_strdup(strValue));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsPhoneNumberEntity::Init()
{
	//BaseEntity::Init();

	m_value = NULL;
	m_type = NULL;
	m_label = NULL;
	m_contact.clear();
}

void ContactsPhoneNumberEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_value);
	SAFE_DELETE(m_type);
	SAFE_DELETE(m_label);

	m_contact.clear();
	//for (int i = 0; i < (int)m_contact.size(); i ++)
	//	SAFE_DELETE(m_contact[i]);

}

void ContactsPhoneNumberEntity::AddContact(char *newContact, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}

void ContactsPhoneNumberEntity::AddContact(int rowId, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(rowId)); 
}

//---------------------------------------------
//			ContactsStreetAddressEntity CLASS
//---------------------------------------------

ContactsStreetAddressEntity::ContactsStreetAddressEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsStreetAddressEntity::ContactsStreetAddressEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsStreetAddressEntity::~ContactsStreetAddressEntity()
{
	Uninit();
}

void ContactsStreetAddressEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "value"))
		{
			plist_get_string_val(subnode, &strValue);
			SetValue(strValue);
		}
		else if (!safe_strcmp(key, "label"))
		{
			plist_get_string_val(subnode, &strValue);
			SetLabel(strValue);
		}
		else if (!safe_strcmp(key, "postal code"))
		{
			plist_get_string_val(subnode, &strValue);
			SetPostalCode(strValue);
		}
		else if (!safe_strcmp(key, "city"))
		{
			plist_get_string_val(subnode, &strValue);
			SetCity(strValue);
		}
		else if (!safe_strcmp(key, "state"))
		{
			plist_get_string_val(subnode, &strValue);
			SetState(strValue);
		}
		else if (!safe_strcmp(key, "country"))
		{
			plist_get_string_val(subnode, &strValue);
			SetCountry(strValue);
		}
		else if (!safe_strcmp(key, "country code"))
		{
			plist_get_string_val(subnode, &strValue);
			SetCountryCode(strValue);
		}
		else if (!safe_strcmp(key, "street"))
		{
			plist_get_string_val(subnode, &strValue);
			SetStreet(strValue);
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				AddContact(strValue, contacts);
				//this->m_contact.push_back(_strdup(strValue));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsStreetAddressEntity::Init()
{
	//BaseEntity::Init();

	m_type = NULL;
	m_postalcode = NULL;
	m_city = NULL;
	m_state = NULL;
	m_country = NULL;
	m_countrycode = NULL;
	m_street = NULL;
	m_value = NULL;
	m_label = NULL;
	m_contact.clear();

}

void ContactsStreetAddressEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_type);
	SAFE_DELETE(m_postalcode);
	SAFE_DELETE(m_city);
	SAFE_DELETE(m_state);
	SAFE_DELETE(m_country);
	SAFE_DELETE(m_countrycode);
	SAFE_DELETE(m_street);
	SAFE_DELETE(m_value);
	SAFE_DELETE(m_label);

	m_contact.clear();
	//for (int i = 0; i < (int)m_contact.size(); i ++)
	//	SAFE_DELETE(m_contact[i]);
}

void ContactsStreetAddressEntity::AddContact(char *newContact, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}

//---------------------------------------------
//			ContactsURLEntity CLASS
//---------------------------------------------

ContactsURLEntity::ContactsURLEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}


ContactsURLEntity::ContactsURLEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsURLEntity::~ContactsURLEntity()
{
	Uninit();	
}

void ContactsURLEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "value"))
		{
			plist_get_string_val(subnode, &strValue);
			SetValue(strValue);
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				AddContact(strValue, contacts);
				//this->m_contact.push_back(_strdup(strValue));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsURLEntity::Init()
{
	//BaseEntity::Init();

	m_type = NULL;
	m_value = NULL;
	m_contact.clear();
}

void ContactsURLEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_type);
	SAFE_DELETE(m_value);

	m_contact.clear();
// 	for (int i = 0; i < (int)m_contact.size(); i ++)
// 		SAFE_DELETE(m_contact[i]);
}

void ContactsURLEntity::AddContact(char *newContact, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}

//---------------------------------------------
//			ContactsDateEntity CLASS
//---------------------------------------------

ContactsDateEntity::ContactsDateEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsDateEntity::ContactsDateEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsDateEntity::~ContactsDateEntity()
{
	Uninit();
}

void ContactsDateEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "value"))
		{
			SetValue(GetTimeFromPlist(subnode));
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				AddContact(strValue, contacts);
				//this->m_contact.push_back(_strdup(strValue));
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsDateEntity::Init()
{
	//BaseEntity::Init();

	m_type = NULL;
	memset(&m_value, 0, sizeof(m_value));
	m_contact.clear();
}

void ContactsDateEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_type);

	m_contact.clear();
// 	for (int i = 0; i < (int)m_contact.size(); i ++)
// 		SAFE_DELETE(m_contact[i]);
}

void ContactsDateEntity::AddContact(char *newContact, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}

//---------------------------------------------
//			ContactsRelatedNamesEntity CLASS
//---------------------------------------------

ContactsRelatedNamesEntity::ContactsRelatedNamesEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsRelatedNamesEntity::ContactsRelatedNamesEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsRelatedNamesEntity::~ContactsRelatedNamesEntity()
{
	Uninit();
}

void ContactsRelatedNamesEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "value"))
		{
			plist_get_string_val(subnode, &strValue);
			SetValue(strValue);
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				AddContact(strValue, contacts);				
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsRelatedNamesEntity::Init()
{
	//BaseEntity::Init();

	m_type = NULL;
	m_value = NULL;
	m_contact.clear();
}

void ContactsRelatedNamesEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_type);
	SAFE_DELETE(m_value);

	m_contact.clear();

// 	for (int i = 0; i < (int)m_contact.size(); i ++)
// 		SAFE_DELETE(m_contact[i]);
}

void ContactsRelatedNamesEntity::AddContact(char *newContact, ContactsContact *contacts) 
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}


//---------------------------------------------
//			ContactsRelatedNamesEntity CLASS
//---------------------------------------------

ContactsIMEntity::ContactsIMEntity(bool bCreatedFromExe)
	: BaseEntity(bCreatedFromExe)
{
	Init();
}

ContactsIMEntity::ContactsIMEntity(std::string key, plist_t plist, ContactsContact *contacts)
	: BaseEntity(key, plist)
{
	Init();
	Load(plist, contacts);
}

ContactsIMEntity::~ContactsIMEntity()
{
	Uninit();
}

void ContactsIMEntity::Load(plist_t plist, ContactsContact *contacts)
{
	if (plist_get_node_type(plist) != PLIST_DICT)
		return;

	plist_dict_iter it = NULL;
	char* key = NULL;
	plist_t subnode = NULL;
	plist_t pString;
	char	*strValue = NULL;
	uint32_t i;

	plist_dict_new_iter(plist, &it);
	plist_dict_next_item(plist, it, &key, &subnode);
	while (subnode)
	{
		if (!safe_strcmp(key, KEY_ENTITY_NAME))
		{
			plist_get_string_val(subnode, &strValue);
			SetEntityName(strValue);
		}
		else if (!safe_strcmp(key, "service"))
		{
			plist_get_string_val(subnode, &strValue);
			SetService(strValue);
		}
		else if (!safe_strcmp(key, "type"))
		{
			plist_get_string_val(subnode, &strValue);
			SetType(strValue);
		}
		else if (!safe_strcmp(key, "user"))
		{
			plist_get_string_val(subnode, &strValue);
			SetUser(strValue);
		}
		else if (!safe_strcmp(key, "contact"))
		{
			uint32_t arraySize = plist_array_get_size(subnode);
			this->m_contact.clear();

			for( i = 0; i < arraySize; i ++)
			{
				pString = plist_array_get_item(subnode, i);
				SAFE_FREE(strValue);
				plist_get_string_val(pString, &strValue);
				//this->m_contact.push_back(_strdup(strValue));
				AddContact(strValue, contacts);
			}
		}

		SAFE_FREE(strValue);
		SAFE_FREE(key);
		plist_dict_next_item(plist, it, &key, &subnode);
	}

	SAFE_FREE(it);
}

void ContactsIMEntity::Init()
{
	//BaseEntity::Init();

	m_type = NULL;
	m_service = NULL;
	m_user = NULL;
	m_contact.clear();
}

void ContactsIMEntity::Uninit()
{
	BaseEntity::Uninit();

	SAFE_DELETE(m_type);
	SAFE_DELETE(m_service);
	SAFE_DELETE(m_user);

	m_contact.clear();
// 	for (int i = 0; i < (int)m_contact.size(); i ++)
// 		SAFE_DELETE(m_contact[i]);
}

void ContactsIMEntity::AddContact(char *newContact, ContactsContact *contacts)
{ 
	m_contact.push_back(contacts->GetConactsEntity(newContact)); 
}

