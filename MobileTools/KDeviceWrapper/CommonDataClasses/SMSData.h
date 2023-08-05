#ifndef _SMS_DATA_HEADER_
#define _SMS_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"

//---------------------------------------------
//			SMSData CLASS
//---------------------------------------------
class __declspec(dllexport) SMSData
{
public:
	SMSData();
	~SMSData();

	void		Init();
	void		Uninit();
	void		AddEntity(plist_t plist);
	void		LoadData();

	plist_t		m_plist;

};
#endif /*_CALENDAR_DATA_HEADER_*/