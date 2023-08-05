//#include "stdafx.h"
#ifndef _LOADTODEVICE_
#define _MOBILEDEV_WRAPPER_HEADER_

#include "DllsWrapper.h"

enum WORKING_KIND
{
	WNONE = 0,
	WCONTACTS,
	WNOTES,
	WMOVIES,
	WMUSICS,	
	WPHOTOS,	
	WSMS,
	WAPPS,
	WENDS,
};

struct WORKINGINFO
{
	int workID;
	int percent;
};

struct TOTALCOUNTSINFO
{
	int nContacts;
	int nNotes;
	int nVideos;
	int nMusics;
	int nPhotos;
	int nSms;
	int nApps;
};

struct FLAGS_SELECTEDTOREAD
{
	int bContacts;
	int bNotes;
	int bMusics;
	int bMovie;
	int bPhoto;
	int bSms;
	int bApp;
};

DWORD WINAPI LoadToDeviceThread(_In_ LPVOID lpParameter);
DWORD WINAPI ReadFromDeviceThread(_In_ LPVOID lpParameter);

#endif