#include "stdafx.h"
#include "root.h"
#include "MusicData.h"

//---------------------------------------------
//			MusicData CLASS
//---------------------------------------------
MusicData::MusicData()
{
	Init();
}

MusicData::MusicData(Itdb_iTunesDB *pitdb)
{
	Init();
	LoadData(pitdb);	
}

MusicData::~MusicData()
{
	Uninit();
}

void MusicData::Init()
{
	m_entities.clear();
}

void MusicData::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
}

void MusicData::AddEntity(Itdb_Track *track)
{
	MusicDataEntity *anEntity = new MusicDataEntity();
	anEntity->SetFileName(track->title);
	anEntity->SetFilePath(track->ipod_path);
	anEntity->SetAlbumName(track->album);
	anEntity->SetArtistName(track->artist);
	anEntity->SetGenre(track->genre);
	anEntity->SetDuration(track->tracklen);
	anEntity->SetRating(track->rating);
	anEntity->SetTrackPointer(track);
	anEntity->SetFileSize(track->size);
	anEntity->SetTrackID(track->id);
	m_entities.push_back(anEntity);
}

void MusicData::LoadData(Itdb_iTunesDB *pitdb)
{
	GList* gl;
	Itdb_Track *track;

	for (gl = pitdb->tracks; gl; gl = g_list_next(gl)) 
	{
		track = (Itdb_Track *)gl->data;

		if (ITDB_MEDIATYPE_AUDIO == track->mediatype)
			AddEntity(track);
	}
}

//---------------------------------------------
//			MusicDataEntity CLASS
//---------------------------------------------
MusicDataEntity::MusicDataEntity()
{
	Init();
}

MusicDataEntity::~MusicDataEntity()
{
	Uninit();
}

void MusicDataEntity::Init()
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

void MusicDataEntity::Uninit()
{
	SAFE_FREE(m_pFileName);
	SAFE_FREE(m_pFilePath);
	SAFE_FREE(m_pArtistName);
	SAFE_FREE(m_pAlbumName);
	SAFE_FREE(m_pGenre);
}

void MusicDataEntity::SetFileName(char* fileName)
{
	if (!fileName)
		return;

	SAFE_FREE(m_pFileName);
	m_pFileName = strdup(fileName);
}

char* MusicDataEntity::GetFileName()
{
	return m_pFileName;
}

void MusicDataEntity::SetFilePath(char* filePath)
{
	if (!filePath)
		return;

	SAFE_FREE(m_pFilePath);
	int nlen = safe_strlen(filePath) + 1;
	m_pFilePath = (char*)malloc(nlen);

	str_replace(filePath, m_pFilePath, nlen, ':', '/');
}

char* MusicDataEntity::GetFilePath()
{
	return m_pFilePath;
}

void MusicDataEntity::SetDuration(int duration)
{
	m_duration = duration;
}

int	MusicDataEntity::GetDuration()
{
	return m_duration;
}

void MusicDataEntity::SetArtistName(char* artistName)
{
	if (!artistName)
		return;

	SAFE_FREE(m_pArtistName);
	m_pArtistName = strdup(artistName);
}

char* MusicDataEntity::GetArtistName()
{
	return m_pArtistName;
}

void MusicDataEntity::SetAlbumName(char* albumName)
{
	if (!albumName)
		return;

	SAFE_FREE(m_pAlbumName);
	m_pAlbumName = strdup(albumName);
}

char* MusicDataEntity::GetAlbumName()
{
	return m_pAlbumName;
}

void MusicDataEntity::SetGenre(char *genre)
{
	if (!genre)
		return;

	SAFE_FREE(m_pGenre);
	m_pGenre = strdup(genre);
}

char* MusicDataEntity::GetGenre()
{
	return m_pGenre;
}

void MusicDataEntity::SetRating(int rating)
{
	m_rating = rating;
}

int	MusicDataEntity::GetRating()
{
	return m_rating;

}

void MusicDataEntity::SetFileSize(int filesize)
{
	m_fileSize = filesize;
}

int	MusicDataEntity::GetFileSize()
{
	return m_fileSize;
}

void MusicDataEntity::SetTrackPointer(void *val)
{
	m_trackptr = val;
}

void* MusicDataEntity::GetTrackPointer()
{
	return m_trackptr;
}

void MusicDataEntity::SetTrackID(int id)
{
	m_ID = id;
}

int	MusicDataEntity::GetTrackID()
{
	return m_ID;
}