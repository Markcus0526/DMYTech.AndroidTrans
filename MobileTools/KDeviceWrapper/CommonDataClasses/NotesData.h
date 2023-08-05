#ifndef _NOTES_DATA_HEADER_
#define _NOTES_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "BaseClasses.h"

//KEY NAMES
#define		KEY_SUBJECT			"subject"
#define		KEY_AUTHOR			"author"
#define		KEY_CONTENT			"content"
#define		KEY_CONTENT_TYPE	"contentType"
#define		KEY_DATE_CREATED	"dateCreated"
#define		KEY_DATE_MODIFIED	"dateModified"

//---------------------------------------------
//			NotesData CLASS
//---------------------------------------------
class NotesDataEntity;
class CMobileDeviceWrapper;
class __declspec(dllexport) NotesData
{
public:
	NotesData();
	NotesData(CMobileDeviceWrapper *wrapper);
	~NotesData();

	void		Init();
	void		Uninit();
	int			LoadData();
	plist_t		GetPlist() const;

	plist_t		m_plist;
	plist_t		m_parentPlist;

	int			getCount() const;

	std::vector<NotesDataEntity *>	m_entities;
	CMobileDeviceWrapper *m_pParentWrapper;
};

//---------------------------------------------
//			NotesDataEntity CLASS
//---------------------------------------------
class __declspec(dllexport) NotesDataEntity : public BaseEntity
{
public:
	NotesDataEntity(NotesData *parent);
	NotesDataEntity(NotesData *parent, std::string key, plist_t plist);
	~NotesDataEntity();

	void			Load(plist_t plist);
	plist_t			GetPlist();
	void			Init();
	void			Uninit();

	//Get & Set Functions
	char*			GetSubject() {return m_subject;}
	void			SetSubject(char *value) {m_subject = _strdup(value);}
	char*			GetAuthor() {return m_author;}
	void			SetAuthor(char *value) {m_author = _strdup(value);}
	char*			GetContent() {return m_content;}
	void			SetContent(char *value) {m_content = _strdup(value);}
	char*			GetContentType() {return m_contentType;}
	void			SetContentType(char *value) {m_contentType = _strdup(value);}
	SYSTEMTIME		GetDateCreated() {return m_dateCreated;}
	void			SetDateCreated(SYSTEMTIME value) {m_dateCreated = value;}
	SYSTEMTIME		GetDateModified() {return m_dateModified;}
	void			SetDateModified(SYSTEMTIME value) {m_dateModified = value;}

	//dictionary values
	char			*m_subject;
	char			*m_author;
	char			*m_content;
	char			*m_contentType;
	SYSTEMTIME		m_dateCreated;
	SYSTEMTIME		m_dateModified;
	
	NotesData		*m_pParent;
};

#endif /*_NOTES_DATA_HEADER_*/