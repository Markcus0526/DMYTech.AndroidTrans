#include "stdafx.h"
#include "root.h"
#include "VideoData.h"

//---------------------------------------------
//			VideoData CLASS
//---------------------------------------------
VideoData::VideoData()
{
	Init();
}

VideoData::VideoData(Itdb_iTunesDB *pitdb)
{
	Init();
	LoadData(pitdb);	
}

VideoData::~VideoData()
{
	Uninit();
}

void VideoData::Init()
{
	m_entities.clear();
}

void VideoData::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}


void VideoData::AddEntity(Itdb_Track *track)
{
	VideoDataEntity *anEntity = new VideoDataEntity();
	anEntity->SetFileName(track->title);
	anEntity->SetFilePath(track->ipod_path);
	anEntity->SetAlbumName(track->album);
	anEntity->SetArtistName(track->artist);
	anEntity->SetGenre(track->genre);
	anEntity->SetDuration(track->tracklen);
	anEntity->SetRating(track->rating);
	anEntity->SetTrackPointer(track);
	anEntity->SetFileSize(track->size);
	m_entities.push_back(anEntity);
}

void VideoData::LoadData(Itdb_iTunesDB *pitdb)
{
	GList* gl;
	Itdb_Track *track;

	for (gl = pitdb->tracks; gl; gl = g_list_next(gl)) 
	{
		track = (Itdb_Track *)gl->data;

		if (ITDB_MEDIATYPE_MOVIE == track->mediatype)
			AddEntity(track);
	}
}

//---------------------------------------------
//			VideoDataEntity CLASS
//---------------------------------------------
VideoDataEntity::VideoDataEntity()
{
	Init();
}

VideoDataEntity::~VideoDataEntity()
{
	Uninit();
}

void VideoDataEntity::Init()
{
	m_pFileName = NULL;
	m_pFilePath = NULL;
	m_duration = 0;
	m_pArtistName = NULL;
	m_pAlbumName = NULL;
	m_pGenre = NULL;
	m_rating = 0;
	m_fileSize = 0;
	m_trackptr = NULL;
}

void VideoDataEntity::Uninit()
{
	SAFE_FREE(m_pFileName);
	SAFE_FREE(m_pFilePath);
	SAFE_FREE(m_pArtistName);
	SAFE_FREE(m_pAlbumName);
	SAFE_FREE(m_pGenre);
}


void VideoDataEntity::SetFileName(char* fileName)
{
	if (!fileName)
		return;

	SAFE_FREE(m_pFileName);
	m_pFileName = strdup(fileName);
}

char* VideoDataEntity::GetFileName()
{
	return m_pFileName;
}

void VideoDataEntity::SetFilePath(char* filePath)
{
	if (!filePath)
		return;

	SAFE_FREE(m_pFilePath);
	m_pFilePath = strdup(filePath);

	for(int i = 0; i < (int)safe_strlen(m_pFilePath); i ++)
		if (m_pFilePath[i] == ':')
			m_pFilePath[i] = '/';
}

char* VideoDataEntity::GetFilePath()
{
	return m_pFilePath;
}

void VideoDataEntity::SetDuration(int duration)
{
	m_duration = duration;
}

int	VideoDataEntity::GetDuration()
{
	return m_duration;
}

void VideoDataEntity::SetArtistName(char* artistName)
{
	if (!artistName)
		return;

	SAFE_FREE(m_pArtistName);
	m_pArtistName = strdup(artistName);
}

char* VideoDataEntity::GetArtistName()
{
	return m_pArtistName;
}

void VideoDataEntity::SetAlbumName(char* albumName)
{
	if (!albumName)
		return;

	SAFE_FREE(m_pAlbumName);
	m_pAlbumName = strdup(albumName);
}

char* VideoDataEntity::GetAlbumName()
{
	return m_pAlbumName;
}

void VideoDataEntity::SetGenre(char *genre)
{
	if (!genre)
		return;

	SAFE_FREE(m_pGenre);
	m_pGenre = strdup(genre);
}

char* VideoDataEntity::GetGenre()
{
	return m_pGenre;
}

void VideoDataEntity::SetRating(int rating)
{
	m_rating = rating;
}

int	VideoDataEntity::GetRating()
{
	return m_rating;

}

void VideoDataEntity::SetFileSize(int filesize)
{
	m_fileSize = filesize;
}

int	VideoDataEntity::GetFileSize()
{
	return m_fileSize;
}

void VideoDataEntity::SetTrackPointer(void *val)
{
	m_trackptr = val;
}

void* VideoDataEntity::GetTrackPointer()
{
	return m_trackptr;
}