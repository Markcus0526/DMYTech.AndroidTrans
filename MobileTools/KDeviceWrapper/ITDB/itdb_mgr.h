#ifndef _ITDB_MANAGER_HEADER_
#define _ITDB_MANAGER_HEADER_
using namespace std;

#include <vector>

#include "db-artwork-parser.h"
#include "itdb_device.h"
#include "itdb_private.h"
#include "itdb_zlib.h"
#include "itdb_plist.h"
#include "DllsWrapper.h"
#include "Bk_Rs_Def.h"
#include "PlayListData.h"
// enum ErrType
// {
// 	RET_SUCCESS = 0,
// 	RET_FAIL = -1,
// };

#define RET_FAIL	1
#define RET_SUCCESS 0

typedef struct tagAddTrackSynPlistInfo
{
	guint64		mainplist_id;
	guint64		itdb_id;
	guint32		revision;

	std::vector <Itdb_Album *>		newAlbums;
	std::vector <Itdb_Artist *>		newArtists;
	std::vector <Itdb_Track *>		newTracks;
	Itdb_Playlist					*ext_playlist;
}AddTrackSynPlistInfo;

typedef struct tagAddPlaylistInfo
{
	std::vector <guint64>		ids;
	std::vector <gchar *>		names;
}AddPlaylistInfo;

typedef struct tagUpdatePlaylistSyncPlistInfo
{
	guint64		mainplist_id;
	guint64		itdb_id;
	guint32		revision;

	std::vector <Itdb_Track *>	tracks;
	Itdb_Playlist				*ext_playlist;
}UpdatePlaylistSyncPlistInfo;

typedef DWORD (__cdecl *GetHashKeyFunc)(const void *a1, const void *a2, unsigned int a3, void* a4);


class CMobileDeviceWrapper;
class ItdbManager
{
public:
	ItdbManager(CMobileDeviceWrapper *pDevWrapper);
	~ItdbManager();

	ERROR_DEVIO	ReadItdb();
	int ParseItdb(char* pCompress, int nlen);
	int DeleteTrack(std::vector<Itdb_Track *>tracks, std::vector<TrackIDsInfo *> *trackIDsInfo);
	int AddTrack(bool bDefault, vector<char *>& filePaths, char *strIBDPath, vector<TRACK_HEADER*> arrMediaData, AddTrackSynPlistInfo *plistInfo, vector<Itdb_Track *> *newTracks = NULL);
	int DeletePlaylist(Itdb_Playlist *playlist);
	int AddPlaylist(Itdb_Playlist *playlist);
	int AddPlayLists(PlayListData *pPlayListData, AddPlaylistInfo *playlistInfo);
	int GetTracksByPaths(PlayListDataEntity* playlistEntity, std::vector<Itdb_Track*>& tracks);
	int MoveTracksToPlaylist(std::vector<Itdb_Track *> &tracks, Itdb_Playlist *playlist);
	int DeleteTracksFromPlaylist(std::vector<Itdb_Track *> tracks, Itdb_Playlist *playlist);
	int WriteItdb();
	bool GetHashKey(const void *a1, const void *a2, unsigned int a3, void* a4);

	bool GetNewTrackFilePath(char *srcFileExt, char **filePath);

	bool MakeMediaDirAndFilePath(char *str_iTunes_Control_Node, char *strType, char **pStrDir, char **pStrFile, bool bMusicOrRingTone);

	guint64	GetItdbID();
	guint64 GetMainPlaylistID();
	int FreeItdb();
private:


public:
	CMobileDeviceWrapper *m_pDevWrapper;
	Itdb_iTunesDB *m_pItdb;

	FImport m_fimp;

	glong	m_all_mhsds[MAX_MHSD_NUM];
	gint8	m_mhsd_num;

	GList *m_tracks;
	GList *m_playlists;
	guint32 m_version;
	guint64 m_id;
	gint32 m_tzoffset;
	/* reserved for future use */
	gint32 m_reserved_int2;
	Itdb_iTunesDB_Private *m_priv;
	gpointer m_reserved2;
	/* below is for use by application */
	guint64 m_usertype;
	gpointer m_userdata;

	static GetHashKeyFunc m_FunchashKey;
	//static 
};

#endif /*_ITDB_MANAGER_HEADER_*/