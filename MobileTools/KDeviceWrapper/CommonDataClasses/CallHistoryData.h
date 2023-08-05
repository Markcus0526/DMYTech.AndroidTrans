#ifndef _CALLHISTORY_DATA_HEADER_
#define _CALLHISTORY_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"

//---------------------------------------------
//			CallHistoryData CLASS
//---------------------------------------------
class __declspec(dllexport) CallHistoryData
{
public:
	CallHistoryData();
	~CallHistoryData();

	void		Init();
	void		Uninit();
	void		AddEntity(plist_t plist);
	void		LoadData();

	plist_t		m_plist;

};
#endif /*_CALLHISTORY_DATA_HEADER_*/