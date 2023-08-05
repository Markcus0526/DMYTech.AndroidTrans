#ifndef _PLAYLIST_DATA_HEADER_
#define _PLAYLIST_DATA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include "itdb.h"
#include "MusicData.h"

class PlayListDataEntity;

//---------------------------------------------
//			PlayListData CLASS
//---------------------------------------------
class __declspec(dllexport) PlayListData
{
public:
	PlayListData();
	PlayListData(Itdb_iTunesDB *pitdb);
	~PlayListData();

	void		Init();
	void		Uninit();
	void		AddEntity(Itdb_Playlist *playlist);
	void		LoadData(Itdb_iTunesDB *pitdb);
	int			LoadData(plist_t plist);
	plist_t		GetPlist();
	int			getCount() { return m_entities.size(); };

	std::vector<PlayListDataEntity *> m_entities;
};

//---------------------------------------------
//			PlayListDataEntity CLASS
//---------------------------------------------
class __declspec(dllexport) PlayListDataEntity
{
public:
	PlayListDataEntity();
	~PlayListDataEntity();

	void		Init();
	void		Uninit();

	void		SetName(char *);
	char*		GetName();
	void		SetPlaylistPtr(void *);
	void*		GetPlaylistPtr();
	int			GetTrackSize();
	void		AddTrack(MusicDataEntity *);
	MusicDataEntity *		GetTrack(int index);
	void		SetID(guint64 id);
	guint64		GetID();
private:
	char		*m_name;
	void		*m_playlistptr;
	guint64		m_ID;
	std::vector <MusicDataEntity *> m_tracks;
};
#endif /*_PLAYLIST_DATA_HEADER_*/