#ifndef _CALENDAR_DATA_HEADER_
#define _CALENDAR_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "BaseClasses.h"

class CalendarInfo;
class CalendarEvent;
class CalendarDisplayAlarm;
class CalendarRecurrence;

class CalendarInfoEntity;
class CalendarEventEntity;
class CalendarDisplayAlarmEntity;
class CalendarRecurrenceEntity;

//KEY DEFINITIONS
#define KEY_TITLE				"title"
#define KEY_COLOR_COMPONENTS	"colorComponents"
#define KEY_READONLY			"read only"
#define KEY_DESCRIPTION			"description"
#define KEY_URL					"url"
#define KEY_SUMMARY				"summary"
#define KEY_LOCATION			"location"
#define KEY_TIMEZONE			"start date.timezone"
#define KEY_CALENDAR			"calendar"
#define KEY_MAIN_EVENT			"main event"
#define KEY_START_DATE			"start date"
#define KEY_END_DATE			"end date"
#define KEY_ORIGINAL_DATE		"original date"
#define KEY_EXCEPTION_DATES		"exception dates"
#define KEY_TRIGGER_DURATION	"triggerduration"
#define KEY_OWNER				"owner"
#define KEY_FREQUENCY			"frequency"
#define KEY_INTERVAL			"interval"
#define KEY_UNTIL_DATE			"until"

//---------------------------------------------
//			CalendarData CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarData
{
public:
	CalendarData();
	~CalendarData();

	void					Init();
	void					Uninit();

	void					AddEntity(plist_t plist, plist_t plist1);

	plist_t					GetPlist();
	void					LoadData();
	void					LoadCalendarData();
	void					LoadEventData();
	void					LoadDisplayAlarmData();
	void					LoadRecurrenceData();

	int						getCount();

	plist_t					m_pCalendarList, m_pCalendarParentList;
	plist_t					m_pEventList, m_pEventParentList;
	plist_t					m_pDisplayAlarmList, m_pDisplayAlarmParentList;
	plist_t					m_pRecurrenceList, m_pRecurrenceParentList;

	CalendarInfo			*m_pCalendarInfo;
	CalendarEvent			*m_pEvents;
	CalendarDisplayAlarm	*m_pDisplayAlarm;
	CalendarRecurrence		*m_pRecurrence;
};

//---------------------------------------------
//			CalendarInfo CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarInfo
{
public:
	CalendarInfo();
	CalendarInfo(plist_t plist);
	~CalendarInfo();
	void Init();
	void Uninit();

	plist_t		GetPlist(bool bBackup);
	int			LoadData(plist_t plist);
	int			AddEntity(CalendarInfoEntity *newEntity);

	bool		RemapRecordIdentifiers(plist_t pRecv);
	std::vector<CalendarInfoEntity *>	m_entities;
};

//---------------------------------------------
//			CalendarEvent CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarEvent
{
public:
	CalendarEvent();
	CalendarEvent(plist_t plist, CalendarInfo *pCalendarInfo);
	~CalendarEvent();
	void Init();
	void Uninit();

	plist_t GetPlist(bool bBackup);
	int	LoadData(plist_t plist, CalendarInfo *pCalendarInfo);
	int AddEntity(CalendarEventEntity *newEntity);
	bool RemapRecordIdentifiers(plist_t pRecv);

	std::vector<CalendarEventEntity *>	m_entities;
};

//---------------------------------------------
//			CalendarDisplayAlarm CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarDisplayAlarm
{
public:
	CalendarDisplayAlarm();
	CalendarDisplayAlarm(plist_t plist, CalendarEvent *pCalendarEvent);
	~CalendarDisplayAlarm();
	void			Init();
	void			Uninit();

	plist_t			GetPlist(bool bBackup);
	int				LoadData(plist_t plist, CalendarEvent *pCalendarEvent);
	int				AddEntity(CalendarDisplayAlarmEntity *newEntity);
	bool			RemapRecordIdentifiers(plist_t pRecv);

	std::vector<CalendarDisplayAlarmEntity *>	m_entities;
};

//---------------------------------------------
//			CalendarRecurrence CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarRecurrence
{
public:
	CalendarRecurrence();
	CalendarRecurrence(plist_t plist, CalendarEvent *pCalendarEvent);
	~CalendarRecurrence();
	void Init();
	void Uninit();

	plist_t		GetPlist(bool bBackup);
	int			LoadData(plist_t plist, CalendarEvent *pCalendarEvent);
	int			AddEntity(CalendarRecurrenceEntity *newEntity);
	bool		RemapRecordIdentifiers(plist_t pRecv);

	std::vector<CalendarRecurrenceEntity *>	m_entities;
};

//---------------------------------------------
//			CalendarInfoEntity CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarInfoEntity :  public BaseEntity
{
public:
	CalendarInfoEntity();
	CalendarInfoEntity(std::string key, plist_t plist);
	~CalendarInfoEntity();

	plist_t		GetPlist();
	void		Load(plist_t plist);
	void		Init();
	void		Uninit();

	//Get & Set Functions
	char*	GetTitle() {return m_title;}
	void	SetTitle(char *value);
	std::vector<uint64_t>	GetColorComponents() {return m_colorComponents;}
	void	SetColorComponents(std::vector<uint64_t> val) {m_colorComponents = val;}
	int		GetReadOnly() {return m_readOnly;}
	void	SetReadOnly(int val) {m_readOnly = val;}

	//dictionary values
	char		*m_title;
	std::vector<uint64_t>	m_colorComponents;
	int			m_readOnly;
};

//---------------------------------------------
//			CalendarEventEntity CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarEventEntity :  public BaseEntity
{
public:
	CalendarEventEntity();
	CalendarEventEntity(std::string key, plist_t plist, CalendarInfo *pCalendarInfo);
	~CalendarEventEntity();

	plist_t					GetPlist();
	void					Load(plist_t plist, CalendarInfo *pCalendarInfo);
	void					Init();
	void					Uninit();

	//Get & Set Functions
	char*					GetDescription() {return m_description;}
	void					SetDescription(char *value) {m_description = _strdup(value);}
	char*					GetURL() {return m_url;}
	void					SetURL(char *value) {m_url = _strdup(value);}
	char*					GetSummary() {return m_summary;}
	void					SetSummary(char *value) {m_summary = _strdup(value);}
	char*					GetLocation() {return m_location;}
	void					SetLocation(char *value) {m_location = _strdup(value);}
	char*					GetStartDateTimeZone() {return m_startDateTimeZone;}
	void					SetStartDateTimeZone(char *value) {m_startDateTimeZone = _strdup(value);}
	std::vector<CalendarInfoEntity *>		GetCalendar() {return m_calendar;}
	void					SetCalendar(std::vector<CalendarInfoEntity *> value) {m_calendar = value;}
	std::vector<char *>		GetMainEvent() {return m_mainEvent;}
	void					SetMainEvent(std::vector<char *> value) {m_mainEvent = value;}
	SYSTEMTIME				GetStartDate() {return m_startDate;}
	void					SetStartDate(SYSTEMTIME value) {m_startDate = value;}
	SYSTEMTIME				GetEndDate() {return m_endDate;}
	void					SetEndDate(SYSTEMTIME value) {m_endDate = value;}
	SYSTEMTIME				GetOriginalDate() {return m_originalDate;}
	void					SetOriginalDate(SYSTEMTIME value) {m_originalDate = value;}
	std::vector<SYSTEMTIME>	GetExceptionDates() {return m_exceptionDates;}
	void					SetExceptionDates(std::vector<SYSTEMTIME> value) {m_exceptionDates = value;}

	//dictionary values
	char					*m_description;
	char					*m_url;
	char					*m_summary;
	char					*m_location;
	char					*m_startDateTimeZone;

	std::vector<CalendarInfoEntity*>	m_calendar;
	//std::vector<char *>		m_calendar;
	std::vector<char *>		m_mainEvent;

	plist_t					m_startDatePlist;
	plist_t					m_endDatePlist;
	plist_t					m_orgDatePlist;
	std::vector<plist_t>	m_exceptionDatesPlist;

	SYSTEMTIME				m_startDate;
	SYSTEMTIME				m_endDate;
	SYSTEMTIME				m_originalDate;
	std::vector<SYSTEMTIME>	m_exceptionDates;
};

//---------------------------------------------
//			CalendarDisplayAlarmEntity CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarDisplayAlarmEntity : public  BaseEntity
{
public:
	CalendarDisplayAlarmEntity();
	CalendarDisplayAlarmEntity(std::string key, plist_t plist, CalendarEvent *pCalendarEvenvt);
	~CalendarDisplayAlarmEntity();

	plist_t		GetPlist();
	void		Load(plist_t plist, CalendarEvent * pCalendarEvent);
	void		Init();
	void		Uninit();

	//Get & Set Functions
	char*	GetDescription() {return m_description;}
	void	SetDescription(char *value) {m_description = _strdup(value);}
	uint64_t	GetTriggerDuration() {return m_triggerDuration;}
	void	SetTriggerDuration(int value) {m_triggerDuration = value;}

	//dictionary values
	char		*m_description;
	uint64_t	m_triggerDuration;
	//std::vector<char *>	m_owner;
	std::vector<CalendarEventEntity*>	m_owner;
};

//---------------------------------------------
//			CalendarRecurrenceEntity CLASS
//---------------------------------------------
class __declspec(dllexport) CalendarRecurrenceEntity :  public BaseEntity
{
public:
	CalendarRecurrenceEntity();
	CalendarRecurrenceEntity(std::string key, plist_t plist, CalendarEvent* pCalendarEvenvt);
	~CalendarRecurrenceEntity();

	plist_t		GetPlist();
	void		Load(plist_t plist, CalendarEvent *pCalendarEvent);
	void		Init();
	void		Uninit();

	//Get & Set Functions
	char*		GetFrequency() {return m_frequency;}
	void		SetFrequency(char *value) {m_frequency = _strdup(value);}
	uint64_t	GetInterval() {return m_interval;}
	void		SetInterval(int value) {m_interval = value;}
	SYSTEMTIME	GetUntil() {return m_until;}
	void		SetUntil(SYSTEMTIME value) {m_until = value;}

	//dictionary values
	char		*m_frequency;
	uint64_t	m_interval;
	SYSTEMTIME	m_until;
	plist_t		m_untilDate;

	//std::vector<char *>	m_owner;
	std::vector<CalendarEventEntity*>	m_owner;
};
#endif /*_CALENDAR_DATA_HEADER_*/