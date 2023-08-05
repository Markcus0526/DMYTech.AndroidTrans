#ifndef _VIDEO_DATA_HEADER_
#define _VIDEO_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "itdb.h"

class VideoDataEntity;
//---------------------------------------------
//			VideoData CLASS
//---------------------------------------------
class __declspec(dllexport) VideoData
{
public:
	VideoData();
	VideoData(Itdb_iTunesDB *pitdb);
	~VideoData();

	void		Init();
	void		Uninit();
	void		AddEntity(Itdb_Track *track);
	void		LoadData(Itdb_iTunesDB *pitdb);
	int			getCount()	{ return m_entities.size(); };
	std::vector<VideoDataEntity *> m_entities;
};

//---------------------------------------------
//			VideoDataEntity CLASS
//---------------------------------------------
class __declspec(dllexport) VideoDataEntity
{
public:
	VideoDataEntity();
	~VideoDataEntity();

	void		Init();
	void		Uninit();

	void		SetFileName(char*);
	char*		GetFileName();
	void		SetFilePath(char*);
	char*		GetFilePath();
	void		SetDuration(int);
	int			GetDuration();
	void		SetArtistName(char*);
	char*		GetArtistName();
	void		SetAlbumName(char*);
	char*		GetAlbumName();
	void		SetGenre(char*);
	char*		GetGenre();
	void		SetRating(int);
	int			GetRating();
	void		SetFileSize(int);
	int			GetFileSize();
	void		SetTrackPointer(void *);
	void*		GetTrackPointer();

private:
	char		*m_pFileName;
	char		*m_pFilePath;
	char		*m_pArtistName;
	char		*m_pAlbumName;
	char		*m_pGenre;
	int			m_duration;
	int			m_rating;
	int			m_fileSize;
	void		*m_trackptr;
};

#endif /*_VIDEO_DATA_HEADER_*/