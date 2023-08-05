#include "stdafx.h"
#include "MediaInfo.h"

MediaInfo_NewFunc MediaInfo_New = NULL;
MediaInfo_OpenFunc MediaInfo_Open = NULL;
MediaInfo_GetFunc MediaInfo_Get = NULL;
MediaInfoA_GetFunc MediaInfoA_Get = NULL;
MediaInfo_CloseFunc MediaInfo_Close = NULL;
MediaInfo_Open_BufferFunc MediaInfo_Open_Buffer = NULL;
MEDIAINFO_OptionFunc MediaInfo_Option = NULL;
MEDIAINFO_DeleteFunc MediaInfo_Delete = NULL;

MEDIAINFOA_OptionFunc MediaInfoA_Option = NULL;

bool GetMediaFuncAddress()
{
	HMODULE hMod = LoadLibraryA("MediaInfo.dll");
	if ( hMod )
	{
		MediaInfo_New = (MediaInfo_NewFunc)GetProcAddress(hMod, "MediaInfo_New");
		MediaInfo_Open = (MediaInfo_OpenFunc)GetProcAddress(hMod, "MediaInfo_Open");
		MediaInfo_Get = (MediaInfo_GetFunc)GetProcAddress(hMod, "MediaInfo_Get");
		MediaInfoA_Get = (MediaInfoA_GetFunc)GetProcAddress(hMod, "MediaInfoA_Get");
		MediaInfo_Close = (MediaInfo_CloseFunc)GetProcAddress(hMod, "MediaInfo_Close");
		MediaInfo_Open_Buffer = (MediaInfo_Open_BufferFunc)GetProcAddress(hMod, "MediaInfo_Open_Buffer");
		MediaInfo_Option = (MEDIAINFO_OptionFunc)GetProcAddress(hMod, "MediaInfo_Option");
		MediaInfo_Delete = (MEDIAINFO_DeleteFunc)GetProcAddress(hMod, "MediaInfo_Delete");

		MediaInfoA_Option = (MEDIAINFOA_OptionFunc)GetProcAddress(hMod, "MediaInfoA_Options");

		return true;
	}
	return false;
}

bool get_utf8_from_mediamsg(const wchar_t *msg, char *strUtf8)
{
	bool bRet = false;

	const char *strRet = NULL;

	if ( !msg || !strUtf8 )	return strRet;
		
	int wLen = wcslen(msg);
	
	char *strAnsi = (char*)malloc(wLen + 1);
	if ( !strAnsi )
		return NULL;
	memset(strAnsi, 0, wLen + 1);

	int i = 0;
	for ( i = 0; i < wLen; i++ )
	{
		if ( *((BYTE*)&msg[i] + 1) != 0 )
			break;
		strAnsi[i] = (BYTE)msg[i];		
	}
	
	if ( i >= wLen )
	{
		bRet = get_utf8_from_ansi(strAnsi, strUtf8);
	}
	else
		bRet = get_utf8_from_unic(msg, strUtf8);

	SAFE_FREE(strAnsi);
	return bRet;
}
