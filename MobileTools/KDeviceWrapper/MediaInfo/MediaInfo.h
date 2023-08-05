/* MediaInfoDLL - All info about media files, for DLL
// Copyright (C) 2002-2009 Jerome Martinez, Zen@MediaArea.net
//
// This library is free software: you can redistribute it and/or modify it
// under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// any later version.
//
// This library is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library. If not, see <http://www.gnu.org/licenses/>.
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
// Public DLL interface implementation
// Wrapper for MediaInfo Library
// Please see MediaInfo.h for help
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

#ifndef MediaInfoDLL_StaticH
#define MediaInfoDLL_StaticH

typedef enum MediaInfo_info_t
{
	MediaInfo_Info_Name,
	MediaInfo_Info_Text,
	MediaInfo_Info_Measure,
	MediaInfo_Info_Options,
	MediaInfo_Info_Name_Text,
	MediaInfo_Info_Measure_Text,
	MediaInfo_Info_Info,
	MediaInfo_Info_HowTo,
	MediaInfo_Info_Max
} MediaInfo_info_C;


/** @brief Kinds of Stream */
typedef enum MediaInfo_stream_t
{
	MediaInfo_Stream_General,
	MediaInfo_Stream_Video,
	MediaInfo_Stream_Audio,
	MediaInfo_Stream_Text,
	MediaInfo_Stream_Chapters,
	MediaInfo_Stream_Image,
	MediaInfo_Stream_Menu,
	MediaInfo_Stream_Max
} MediaInfo_stream_C;



/** @brief Option if InfoKind = Info_Options */
typedef enum MediaInfo_infooptions_t
{
	MediaInfo_InfoOption_ShowInInform,
	MediaInfo_InfoOption_Reserved,
	MediaInfo_InfoOption_ShowInSupported,
	MediaInfo_InfoOption_TypeOfValue,
	MediaInfo_InfoOption_Max
} MediaInfo_infooptions_C;

/** @brief File opening options */
typedef enum MediaInfo_fileoptions_t
{
	MediaInfo_FileOption_Nothing        =0x00,
	MediaInfo_FileOption_NoRecursive    =0x01,
	MediaInfo_FileOption_CloseAll       =0x02,
	MediaInfo_FileOption_Max            =0x04
} MediaInfo_fileoptions_C;

typedef wchar_t MediaInfo_Char ;

typedef void*				(__stdcall*MediaInfo_NewFunc) ();
typedef size_t				(__stdcall*MediaInfo_OpenFunc) (void* , const wchar_t* );
typedef const wchar_t*		(__stdcall*MediaInfo_GetFunc) (void* Handle, MediaInfo_stream_C StreamKind, size_t StreamNumber, const wchar_t* Parameter, MediaInfo_info_C InfoKind, MediaInfo_info_C SearchKind); /*Default : InfoKind=Info_Text, SearchKind=Info_Name*/
typedef const char*			(__stdcall*MediaInfoA_GetFunc) (void* Handle, MediaInfo_stream_C StreamKind, size_t StreamNumber, const char* Parameter, MediaInfo_info_C InfoKind, MediaInfo_info_C SearchKind); /*Default : InfoKind=Info_Text, SearchKind=Info_Name*/
typedef void				(__stdcall*MediaInfo_CloseFunc) (void* Handle);
typedef size_t				(__stdcall*MediaInfo_Open_BufferFunc)(void* Handle, const unsigned char* Begin, size_t Begin_Size, const unsigned char* End, size_t End_Size); /*return Handle*/
typedef const wchar_t*		(__stdcall *MEDIAINFO_OptionFunc)(void*, const MediaInfo_Char* Parameter, const MediaInfo_Char* Value); 
typedef const wchar_t*		(__stdcall *MEDIAINFOA_OptionFunc)(void*, const char* Parameter, const char* Value); 
typedef void				(__stdcall *MEDIAINFO_DeleteFunc)(void*);

extern MediaInfo_NewFunc MediaInfo_New;
extern MediaInfo_OpenFunc MediaInfo_Open;
extern MediaInfo_GetFunc MediaInfo_Get;
extern MediaInfo_CloseFunc MediaInfo_Close;
extern MediaInfo_Open_BufferFunc MediaInfo_Open_Buffer;
extern MEDIAINFO_OptionFunc MediaInfo_Option;
extern MEDIAINFO_DeleteFunc MediaInfo_Delete;

extern MEDIAINFOA_OptionFunc MediaInfoA_Option;
extern MediaInfoA_GetFunc MediaInfoA_Get;

bool GetMediaFuncAddress();

bool get_utf8_from_mediamsg(const wchar_t *msg, char *strUtf8);;

#endif
