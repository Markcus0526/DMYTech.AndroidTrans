#include "stdafx.h"
#include "root.h"
#include "PlayListData.h"


PlayListData::PlayListData()
{
	Init();
}

PlayListData::PlayListData(Itdb_iTunesDB *pitdb)
{
	Init();
	LoadData(pitdb);	
}

PlayListData::~PlayListData()
{
	Uninit();
}

void PlayListData::Init()
{
	m_entities.clear();
}

void PlayListData::Uninit()
{
	for (int i = 0; i < (int)m_entities.size(); i ++)
		SAFE_DELETE(m_entities[i]);
	m_entities.clear();
}

void PlayListData::AddEntity(Itdb_Playlist *playlist)
{
	PlayListDataEntity *anEntity = new PlayListDataEntity();
	anEntity->SetName(playlist->name);
	anEntity->SetPlaylistPtr(playlist);
	anEntity->SetID(playlist->id);
	m_entities.push_back(anEntity);
}

void PlayListData::LoadData(Itdb_iTunesDB *pitdb)
{
	GList *gl;
	Itdb_Playlist *playlist;
	
	for (gl = pitdb->playlists; gl; gl = g_list_next(gl))
	{
		playlist = (Itdb_Playlist *)gl->data;
		AddEntity(playlist);
	}
}



PlayListDataEntity::PlayListDataEntity()
{
	Init();
}

PlayListDataEntity::~PlayListDataEntity()
{
	Uninit();
}

void PlayListDataEntity::Init()
{
	m_tracks.clear();
	m_playlistptr = NULL;
}

void PlayListDataEntity::Uninit()
{
	m_tracks.clear();
}

void PlayListDataEntity::SetName(char *name)
{
	m_name = name;
}

char* PlayListDataEntity::GetName()
{
	return m_name;
}

void PlayListDataEntity::SetPlaylistPtr(void *ptr)
{
	m_playlistptr = ptr;
}

void* PlayListDataEntity::GetPlaylistPtr()
{
	return m_playlistptr;
}

int PlayListDataEntity::GetTrackSize()
{
	return (int)m_tracks.size();
}

void PlayListDataEntity::AddTrack(MusicDataEntity *track)
{
	m_tracks.push_back(track);
}

MusicDataEntity * PlayListDataEntity::GetTrack(int index)
{
	if (index < 0 || index >= GetTrackSize())
		return NULL;

	return m_tracks[index];
}

void PlayListDataEntity::SetID(guint64 id)
{
	m_ID = id;
}

guint64 PlayListDataEntity::GetID()
{
	return m_ID;
}

int PlayListData::LoadData(plist_t root)
{
	int errCode = ERR_OK;
	char *pTitleBuf = NULL;
	PlayListDataEntity *entity = NULL;
	uint32_t nSizePlayList;
	uint32_t nTracks;

	int i, j;
	if ( !root )	
		m_entities.clear();

	nSizePlayList = plist_array_get_size(root);
	for ( i = 0; i < nSizePlayList; i++ )
	{
		plist_t playlistDict = plist_array_get_item(root, i);

		if ( !playlistDict )	continue;
		PlayListDataEntity *newPlayList = new PlayListDataEntity;

		plist_get_string_val(plist_dict_get_item(playlistDict, "title"), &pTitleBuf);
		newPlayList->SetName(pTitleBuf);

		plist_t arrayTracks = plist_dict_get_item(playlistDict, "list");
		
		nTracks = plist_array_get_size(arrayTracks);

		for ( j = 0; j < nTracks; j++ )
		{
			plist_get_string_val(plist_array_get_item(arrayTracks, j), &pTitleBuf);
			MusicDataEntity *musicData = new MusicDataEntity;
			musicData->SetFilePath(pTitleBuf);
			newPlayList->AddTrack(musicData);
		}		
		m_entities.push_back(newPlayList);
	}
	return errCode;
}

plist_t PlayListData::GetPlist()
{
	int nPlaylists = m_entities.size();
	int i,j;
	plist_t root = plist_new_array();
	for (i = 0; i < nPlaylists; i++)
	{
		plist_t playlist = plist_new_dict();
		plist_dict_insert_item(playlist, "title", plist_new_string(m_entities[i]->GetName()));

		plist_t tracklist = plist_new_array();
		for (j = 0; j < m_entities[i]->GetTrackSize(); j++)
		{
			plist_array_append_item(tracklist, plist_new_string(m_entities[i]->GetTrack(j)->GetFilePath()));
		}

		plist_dict_insert_item(playlist, "list", tracklist);
		plist_array_append_item(root, playlist);
	}
	return root;
}