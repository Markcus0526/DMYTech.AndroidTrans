#ifndef _CONTACTS_DATA_HEADER_
#define _CONTACTS_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "BaseClasses.h"

//CONTACT ENTITY
#define		KEY_LAST_NAME			"last name"
#define		KEY_DEPARTMENT			"department"
#define		KEY_TITLE				"title"
#define		KEY_SUFFIX				"suffix"
#define		KEY_FIRST_NAME_YOMI		"first name yomi"
#define		KEY_LAST_NAME_YOMI		"last name yomi"
#define		KEY_MIDDLE_NAME			"middle name"
#define		KEY_COMPANY_NAME		"company name"
#define		KEY_BIRTHDAY			"birthday"
#define		KEY_IMAGE				"image"
#define		KEY_NOTES				"notes"
#define		KEY_NICKNAME			"nickname"
#define		KEY_JOB_TITLE			"job title"
#define		KEY_DISPASCOMP			"display as company"
#define		KEY_FIRST_NAME			"first name"

enum GROUP_MODE
{
	GROUP_NONE,
	GROUP_ADD,
	GROUP_USING
};

//GROUP ENTITY

			
class ContactsContact;
class ContactsEmail;
class ContactsPhoneNumber;
class ContactsStreetAddress;
class ContactsURL;
class ContactsDate;
class ContactsRelatedNames;
class ContactsIM;

class ContactsContactEntity;		
class ContactsGroupEntity;		
class ContactsEmailAddrEntity;
class ContactsPhoneNumberEntity;	
class ContactsStreetAddressEntity;
class ContactsURLEntity;			
class ContactsDateEntity;			
class ContactsRelatedNamesEntity;		
class ContactsIMEntity;			

//---------------------------------------------
//			ContactsData CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsData
{
public:
	ContactsData(bool bCreatedFromExe = false);
	~ContactsData();

	void		FreeMemory();
	bool		AddEntity(plist_t plist, plist_t parentPlist);
	void		ClearAll();

	void		LoadData(bool bImport);
	void		LoadContactData(bool bImport);
	void		LoadEmailData();
	void		LoadPhoneNumberData();
	void		LoadStreeetAddressData();
	void		LoadUrlData();
	void		LoadDateData();
	void		LoadRelatedNameData();
	void		LoadIMData();

	void		AddContactsContactEntity(ContactsContactEntity		 *entity);
	void		AddContactsGroupEntity(ContactsGroupEntity		 *entity);
	void		AddContactsEmailAddrEntity(ContactsEmailAddrEntity *entity);
	void		AddContactsPhoneNumberEntity(ContactsPhoneNumberEntity	 *entity);
	void		AddContactsStreetAddressEntity(ContactsStreetAddressEntity *entity);
	void		AddContactsURLEntity(ContactsURLEntity			 *entity);
	void		AddContactsDateEntity(ContactsDateEntity			 *entity);
	void		AddContactsRelatedNamesEntity(ContactsRelatedNamesEntity *entity);
	void		AddContactsIMEntity(ContactsIMEntity			 *entity);

	plist_t		GetPlist(int nBackup = 0);
	int			LoadData(plist_t plist, bool bImport);

	int			getCount();

	int			LoadData(char *sqlPath);

	plist_t		m_pContactList, m_pContactParentList;
	plist_t		m_pEmailList, m_pEmailParentList;
	plist_t		m_pPhoneNumberList, m_pPhoneNumberParentList;
	plist_t		m_pStreetAddressList, m_pStreetAddressParentList;
	plist_t		m_pUrlList, m_pUrlParentList;
	plist_t		m_pRelNameList, m_pRelNameParentList;
	plist_t		m_pDateList, m_pDateParentList;
	plist_t		m_pIMList, m_pIMParentList;

	ContactsContact			*m_pContact;
	ContactsEmail			*m_pEmail;
	ContactsPhoneNumber		*m_pPhoneNumber;
	ContactsStreetAddress	*m_pStreetAddress;
	ContactsURL				*m_pURL;
	ContactsDate			*m_pDate;
	ContactsRelatedNames	*m_pRelatedNames;
	ContactsIM				*m_pIM;

	ContactsContactEntity*		GetContactsNameEntity(char *key);
	ContactsGroupEntity*		GetContactsGroupEntity(char *key);
	std::vector<ContactsEmailAddrEntity*>		GetContactsEmailEntity(char *key);
	std::vector<ContactsPhoneNumberEntity*>		GetContactsPhoneEntity(char *key);
	std::vector<ContactsStreetAddressEntity*>	GetContactsStreetAddressEntity(char *key);
	std::vector<ContactsURLEntity*>				GetContactsURLEntity(char *key);
	std::vector<ContactsDateEntity*>			GetContactsDateEntity(char *key);
	std::vector<ContactsRelatedNamesEntity*>	GetContactsRelatedNamesEntity(char *key);
	std::vector<ContactsIMEntity*>				GetContactsIMEntity(char *key);


// addressbook.sqldb
public:
	//std::vector<int>		m_arrIdLabel;
	std::vector<char*>		m_arrStrLabel;

	int LoadLabelInfos(sqlite3 *sqlDB);
	ContactsContactEntity*		GetContactsNameEntity(int rowID);
	//char* GetLabelFromID(int id);
};
//---------------------------------------------
//			ContactsContactEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsContactEntity : public BaseEntity
{
public:
	ContactsContactEntity(bool bCreatedFromExe = false);
	ContactsContactEntity(std::string key, plist_t plist, bool bImport);
	~ContactsContactEntity();
	void Init();
	void Uninit();

	//Get & Set Functions
	void	LoadFromPlist(plist_t plist, bool bImport);

	char*	GetLastName() {return m_lastname;}
	void	SetLastName(char *value) {SAFE_DELETE(m_lastname); if ( value ) m_lastname = _strdup(value);}
	char*	GetDepartment() {return m_department;}
	void	SetDepartment(char *value) {SAFE_DELETE(m_department); if ( value ) m_department = _strdup(value);}
	char*	GetTitle() {return m_title;}
	void	SetTitle(char *value) {SAFE_DELETE(m_title); if ( value ) m_title = _strdup(value);}
	char*	GetSuffix() {return m_suffix;}
	void	SetSuffix(char *value) {SAFE_DELETE(m_suffix); if ( value ) m_suffix = _strdup(value);}
	char*	GetFirstNameYomi() {return m_firstname_yomi;}
	void	SetFirstNameYomi(char *value) {SAFE_DELETE(m_firstname_yomi); if ( value ) m_firstname_yomi = _strdup(value);}
	char*	GetLastNameYomi() {return m_lastname_yomi;}
	void	SetLastNameYomi(char *value) {SAFE_DELETE(m_lastname_yomi); if ( value ) m_lastname_yomi = _strdup(value);}
	char*	GetMiddleName() {return m_middlename;}
	void	SetMiddleName(char *value) {SAFE_DELETE(m_middlename); if ( value ) m_middlename = _strdup(value);}
	char*	GetCompanyName() {return m_companyname;}
	void	SetCompanyName(char *value) {SAFE_DELETE(m_companyname); if ( value ) m_companyname = _strdup(value);}
	char*	GetNotes() {return m_notes;}
	void	SetNotes(char *value) {SAFE_DELETE(m_notes); if ( value ) m_notes = _strdup(value);}
	char*	GetNickName() {return m_nickname;}
	void	SetNickName(char *value) {SAFE_DELETE(m_nickname) ; if ( value ) m_nickname = _strdup(value);}
	char*	GetDisplayAsCompany() {return m_displayascompany;}
	void	SetDisplayAsCompany(char *value) {SAFE_DELETE(m_displayascompany); if ( value ) m_displayascompany = _strdup(value);}
	char*	GetJobTitle() {return m_jobtitle;}
	void	SetJobTitle(char *value) {SAFE_DELETE(m_jobtitle); if ( value ) m_jobtitle = _strdup(value);}
	char*	GetFirstName() {return m_firstname;}
	void	SetFirstName(char *value) {SAFE_DELETE(m_firstname); if ( value ) m_firstname = _strdup(value);}
	SYSTEMTIME	GetBirthday() {return m_birthday;}
	void	SetBirthday(SYSTEMTIME value) {m_birthday = value;}
	void	GetImage(char **imageData, int *len) {*imageData = m_image; *len = m_imageSize; }
	void	SetImage(char *imageData, int len) {SAFE_DELETE(m_image); m_image = new char [len]; memcpy(m_image, imageData, len); m_imageSize = len;}

	char*	GetTmpKey() { return m_tmpKey; }

	// rowid
	void	SetCreatedTime(SYSTEMTIME value) {m_createdTime = value;}
	SYSTEMTIME	GetCreatedTime() {return m_createdTime;}
	void	SetModifiedTime(SYSTEMTIME value) {m_modifiedTime = value;}
	SYSTEMTIME	GetModifiedTime() {return m_modifiedTime;}
	void	SetRowID(int rowid) { m_rowid = rowid; }

	//dictionary values
	char		*m_lastname;
	char		*m_department;
	char		*m_title;
	char		*m_suffix;
	char		*m_firstname_yomi;
	char		*m_lastname_yomi;
	char		*m_middlename;
	char		*m_companyname;
	char		*m_notes;
	char		*m_nickname;
	char		*m_displayascompany;
	char		*m_jobtitle;
	char		*m_firstname;
	SYSTEMTIME	m_birthday;
	SYSTEMTIME	m_createdTime;
	SYSTEMTIME	m_modifiedTime;
	char		*m_image;
	int			m_imageSize;

	int			m_nSqlID; // for transfer IOS

	char		*m_tmpKey;

	int			m_rowid;	// for Addressbook.sqldb
};

//---------------------------------------------
//			ContactsGroupEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsGroupEntity : public BaseEntity
{
public:
	ContactsGroupEntity(bool bCreatedFromExe = false);
	ContactsGroupEntity(std::string key, plist_t plist, ContactsContact *contact);
	~ContactsGroupEntity();
	
	//ContactsGroupEntity(ContactsGroupEntity& contGroup);
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();
	
	//Get & Set Functions
	char*	GetName() {return m_name;}
	void	SetName(char *value) {SAFE_DELETE(m_name); m_name = _strdup(value);}
	int		GetNumMembers() {return m_members.size();}
	//std::vector<char *>	GetMembers() {return m_members;}
	char*	GetMember(int index) {
		if (index < (int)m_members.size()) 
			return m_members[index]->GetKey();
		return NULL;
	}
// 	char*	GetMemberConts(int index) {
// 		if (index < (int)m_members.size()) 
// 			return m_members[index]->GetKey();
// 		return NULL;
// 	}
	void	AddMember(char *newMember, ContactsContact *contacts);
	void	ClearMembers() {
		//for (int i = 0; i < (int)m_members.size(); i ++)
		//	SAFE_DELETE(m_members[i]);
		m_members.clear();
	}
	int	RemoveMember(unsigned int n) {
		if (n >= m_members.size())
			return -1;
		//SAFE_FREE(m_members[n]);
		m_members.erase(m_members.begin() + n);
		return m_members.size();
	}

	//dictionary values
	std::vector<ContactsContactEntity *>	m_members;
	char		*m_name;
};

//---------------------------------------------
//			ContactsEmailAddrEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsEmailAddrEntity : public BaseEntity
{
public:
	ContactsEmailAddrEntity(bool bCreatedFromExe = false);
	ContactsEmailAddrEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsEmailAddrEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {
		m_type = _strdup(value);
	}
	char*	GetValue() {return m_value;}
	void	SetValue(char *value) {SAFE_DELETE(m_value); if ( value) m_value = _strdup(value);}
	char*	GetLabel() {return m_label;}
	void	SetLabel(char *value) {SAFE_DELETE(m_label); if ( value) m_label = _strdup(value);}
	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}

	void	AddContact(char *newContact, ContactsContact *contacts) ;
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_type;
	char		*m_value;
	char		*m_label;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsPhoneNumberEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsPhoneNumberEntity : public BaseEntity
{
public:
	ContactsPhoneNumberEntity(bool bCreatedFromExe = false);
	ContactsPhoneNumberEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsPhoneNumberEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {SAFE_DELETE(m_type); if ( value) m_type = _strdup(value);}
	char*	GetValue() {return m_value;}
	void	SetValue(char *value) {SAFE_DELETE(m_value); if ( value) m_value = _strdup(value);}
	char*	GetLabel() {return m_label;}
	void	SetLabel(char *value) {SAFE_DELETE(m_label); if ( value) m_label = _strdup(value);}
	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}
	void	AddContact(int rowId, ContactsContact *contacts);
	void	AddContact(char *newContact, ContactsContact *contacts) ;
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_type;
	char		*m_value;
	char		*m_label;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsStreetAddressEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsStreetAddressEntity : public BaseEntity
{
public:
	ContactsStreetAddressEntity(bool bCreatedFromExe = false);
	ContactsStreetAddressEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsStreetAddressEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {m_type = _strdup(value);}
	char*	GetValue() {return m_value;}
	void	SetValue(char *value) {m_value = _strdup(value);}
	char*	GetPostalCode() {return m_postalcode;}
	void	SetPostalCode(char *value) {m_postalcode = _strdup(value);}
	char*	GetCity() {return m_city;}
	void	SetCity(char *value) {m_city = _strdup(value);}
	char*	GetState() {return m_state;}
	void	SetState(char *value) {m_state = _strdup(value);}
	char*	GetCountry() {return m_country;}
	void	SetCountry(char *value) {m_country = _strdup(value);}
	char*	GetCountryCode() {return m_countrycode;}
	void	SetCountryCode(char *value) {m_countrycode = _strdup(value);}
	char*	GetStreet() {return m_street;}
	void	SetStreet(char *value) {m_street = _strdup(value);}
	char*	GetLabel() {return m_label;}
	void	SetLabel(char *value) {m_label = _strdup(value);}

	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}
	void	AddContact(char *newContact, ContactsContact *contacts);
	
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_postalcode;
	char		*m_city;
	char		*m_state;
	char		*m_country;
	char		*m_countrycode;
	char		*m_street;
	char		*m_label;
	char		*m_type;
	char		*m_value;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsURLEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsURLEntity : public BaseEntity
{
public:
	ContactsURLEntity(bool bCreatedFromExe = false);
	ContactsURLEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsURLEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {m_type = _strdup(value);}
	char*	GetValue() {return m_value;}
	void	SetValue(char *value) {m_value = _strdup(value);}
	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}
	//void	AddContact(char *newContact) {m_contact.push_back(_strdup(newContact));}
	void	AddContact(char *newContact, ContactsContact *contacts);
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_type;
	char		*m_value;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsDateEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsDateEntity : public BaseEntity
{
public:
	ContactsDateEntity(bool bCreatedFromExe = false);
	ContactsDateEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsDateEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {m_type = _strdup(value);}
	SYSTEMTIME	GetValue() {return m_value;}
	void	SetValue(SYSTEMTIME value) {m_value = value;}
	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}
	void	AddContact(char *newContact, ContactsContact *contacts);
	//void	AddContact(char *newContact) {m_contact.push_back(_strdup(newContact));}
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_type;
	SYSTEMTIME	m_value;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsRelatedNamesEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsRelatedNamesEntity : public BaseEntity
{
public:
	ContactsRelatedNamesEntity(bool bCreatedFromExe = false);
	ContactsRelatedNamesEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsRelatedNamesEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {m_type = _strdup(value);}
	char*	GetValue() {return m_value;}
	void	SetValue(char *value) {m_value = _strdup(value);}
	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}
	//void	AddContact(char *newContact) {m_contact.push_back(_strdup(newContact));}
	void	AddContact(char *newContact, ContactsContact *contacts);
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_type;
	char		*m_value;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsIMEntity CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsIMEntity : public BaseEntity
{
public:
	ContactsIMEntity(bool bCreatedFromExe = false);
	ContactsIMEntity(std::string key, plist_t plist, ContactsContact *contacts);
	~ContactsIMEntity();
	void Load(plist_t plist, ContactsContact *contacts);
	void Init();
	void Uninit();

	//Get & Set Functions
	char*	GetType() {return m_type;}
	void	SetType(char *value) {m_type = _strdup(value);}
	char*	GetService() {return m_service;}
	void	SetService(char *value) {m_service = _strdup(value);}
	char*	GetUser() {return m_user;}
	void	SetUser(char *value) {m_user = _strdup(value);}
	//std::vector<char *>	GetContacts() {return m_contact;}
	char*	GetContact(int index) {
		if (index < (int)m_contact.size()) 
			return m_contact[index]->GetKey();
		return NULL;
	}
	//void	AddContact(char *newContact) {m_contact.push_back(_strdup(newContact));}
	void	AddContact(char *newContact, ContactsContact *contacts);
	void	ClearContacts() {
		//for (int i = 0; i < (int)m_contact.size(); i ++)
		//	SAFE_DELETE(m_contact[i]);
		m_contact.clear();
	}

	//dictionary values
	char		*m_type;
	char		*m_service;
	char		*m_user;
	std::vector<ContactsContactEntity *>	m_contact;
};

//---------------------------------------------
//			ContactsContact CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsContact
{
public:
	ContactsContact(bool bCreatedFromExe = false);
	ContactsContact(plist_t plist, bool bImport);
	~ContactsContact();
	void ClearAll() { m_contactEntities.clear(); m_groupEntities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist(int nBackupMode);
	plist_t GetContactsPlist(bool bNew);
	plist_t GetGroupsPlist(GROUP_MODE groupMode = GROUP_USING);

	int	LoadData(plist_t plist, bool bImport);
	int	LoadData(sqlite3 *sqlDB);
	
	ContactsContactEntity* GetConactsEntity(char *key);
	ContactsContactEntity* GetConactsEntity(int rowId);
	
	int AddContactEntity(ContactsContactEntity *newEntity);
	int AddGroupEntity(ContactsGroupEntity *newEntity);
	int RemoveGroupEntity(unsigned int n)
	{
		if (n >= m_groupEntities.size())
			return -1;
		SAFE_DELETE(m_groupEntities[n]);
		m_groupEntities.erase(m_groupEntities.begin() + n);
		return m_groupEntities.size();
	}
	int	RemapContactsKey(plist_t pRecv);
	int	RemapGroupsKey(plist_t pRecv);
	

	std::vector<ContactsContactEntity *>	m_contactEntities;
	std::vector<ContactsGroupEntity *>		m_groupEntities;
};


//---------------------------------------------
//			ContactsEmail CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsEmail
{
public:
	ContactsEmail(bool bCreatedFromExe = false);
	ContactsEmail(plist_t plist, ContactsContact *contacts);
	~ContactsEmail();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int	LoadData(sqlite3* sqlDB, ContactsContact *pContacts);

	
	int AddEntity(ContactsEmailAddrEntity *newEntity);

	std::vector<ContactsEmailAddrEntity *>	m_entities;

};

//---------------------------------------------
//			ContactsPhoneNumber CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsPhoneNumber
{
public:
	ContactsPhoneNumber(bool bCreatedFromExe = false);
	ContactsPhoneNumber(plist_t plist, ContactsContact *contacts);
	~ContactsPhoneNumber();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int AddEntity(ContactsPhoneNumberEntity *newEntity);

	std::vector<ContactsPhoneNumberEntity *>	m_entities;

};

//---------------------------------------------
//			ContactsStreetAddress CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsStreetAddress
{
public:
	ContactsStreetAddress(bool bCreatedFromExe = false);
	ContactsStreetAddress(plist_t plist, ContactsContact *contacts);
	~ContactsStreetAddress();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int AddEntity(ContactsStreetAddressEntity *newEntity);

	std::vector<ContactsStreetAddressEntity *>	m_entities;

};

//---------------------------------------------
//			ContactsURL CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsURL
{
public:
	ContactsURL(bool bCreatedFromExe = false);
	ContactsURL(plist_t plist, ContactsContact *contacts);
	~ContactsURL();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int AddEntity(ContactsURLEntity *newEntity);

	std::vector<ContactsURLEntity *>	m_entities;

};

//---------------------------------------------
//			ContactsDate CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsDate
{
public:
	ContactsDate(bool bCreatedFromExe = false);
	ContactsDate(plist_t plist, ContactsContact *contacts);
	~ContactsDate();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int AddEntity(ContactsDateEntity *newEntity);

	std::vector<ContactsDateEntity *>	m_entities;

};

//---------------------------------------------
//			ContactsRelatedNames CLASS
//---------------------------------------------
class __declspec(dllexport) ContactsRelatedNames
{
public:
	ContactsRelatedNames(bool bCreatedFromExe = false);
	ContactsRelatedNames(plist_t plist, ContactsContact *contacts);
	~ContactsRelatedNames();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int AddEntity(ContactsRelatedNamesEntity *newEntity);

	std::vector<ContactsRelatedNamesEntity *>	m_entities;

};

class __declspec(dllexport) ContactsIM
{
public:
	ContactsIM(bool bCreatedFromExe = false);
	ContactsIM(plist_t plist, ContactsContact *contacts);
	~ContactsIM();
	void ClearAll() { m_entities.clear(); }
	void Init();
	void Uninit();
	plist_t	GetPlist();

	int	LoadData(plist_t plist, ContactsContact *contacts);
	int AddEntity(ContactsIMEntity *newEntity);

	std::vector<ContactsIMEntity *>	m_entities;

};


#define  ADDRESSBOOK_SELECT		"SELECT  ROWID,First,Last,Middle,FirstPhonetic,MiddlePhonetic,LastPhonetic,Organization,Department,Note,Kind,Birthday,JobTitle,Nickname,Prefix,Suffix,FirstSort,LastSort,CreationDate,ModificationDate,CompositeNameFallback,ExternalIdentifier,ExternalModificationTag,ExternalUUID,StoreID,DisplayName,ExternalRepresentation,FirstSortSection,LastSortSection,FirstSortLanguageIndex,LastSortLanguageIndex,PersonLink,ImageURI,IsPreferredName From ABPerson"

#endif /*_CONTACTS_DATA_HEADER_*/