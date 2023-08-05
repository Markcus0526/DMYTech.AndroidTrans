#include "stdafx.h"
#include "itdb_mgr.h"
#include "MobileDeviceWrapper.h"
#include "zlib.h"
#include <glib/gi18n-lib.h>
#include "sha1.h"
#include "resource.h"
#include "DllsWrapper.h"
#include "CommonFunctions.h"
#include "CommonData.h"
GetHashKeyFunc ItdbManager::m_FunchashKey = NULL;

ItdbManager::ItdbManager(CMobileDeviceWrapper *pDevWrapper)
{
	m_pDevWrapper = pDevWrapper;

	if ( !m_FunchashKey )
		m_FunchashKey = (GetHashKeyFunc)(g_pDllsWrapper->m_offsetItoolsCode + 0x501FF0);

	m_pItdb = new Itdb_iTunesDB();
	m_pItdb->priv = new Itdb_iTunesDB_Private();
	memset(&m_fimp, 0, sizeof(FImport));
}

ItdbManager::~ItdbManager()
{
	GList *gl;
	int i;
	Itdb_Playlist *playlist;
	Itdb_Track *track;
	Itdb_Artist *artist;
	Itdb_Album *album;

	SAFE_DELETE(m_pItdb);
	if (!m_pItdb)
		return;

	////free playlist memory allocations
	//for (gl = m_pItdb->playlists; gl; gl = g_list_next(gl))
	//{
	//	playlist = (Itdb_Playlist *)gl->data;

	//	for (i = 0; i < MAX_MHOD_NUM; i ++)
	//		g_safe_free(playlist->mhod[i]);

	//	SAFE_DELETE(playlist);
	//}

	////free tracks memory allocations
	//for (gl = m_pItdb->tracks; gl; gl = g_list_next(gl))
	//{
	//	track = (Itdb_Track *)gl->data;

	//	SAFE_DELETE(track->priv);
	//	SAFE_DELETE(track);
	//}

	////free artist memory allocations
	//for (gl = m_pItdb->artists; gl; gl = g_list_next(gl))
	//{
	//	artist = (Itdb_Artist *)gl->data;
	//	//SAFE_FREE(artist->mhii);
	//}

	////free album memory allocations
	//for (gl = m_pItdb->albums; gl; gl = g_list_next(gl))
	//{
	//	album = (Itdb_Album *)gl->data;
	//	//SAFE_FREE(album->mhia);
	//}

	//SAFE_FREE(m_fimp.fcontents->contents);
	//SAFE_DELETE(m_pItdb->priv);
	SAFE_DELETE(m_pItdb);
}

ERROR_DEVIO	ItdbManager::ReadItdb()
{
	ERROR_DEVIO retCode = {ERR_OK, kAMDSuccess};

	COND_RETURN_ERRCODE (!m_pDevWrapper, ERR_START_SERVICE);

	char *pCompress = NULL;
	int nLen = 0;

#if 1
#if 0
	nLen = GetFP(NULL_ITCDB, (void**)&pCompress);
	m_pDevWrapper->WriteContentToDeviceFile(NULL, pCompress, nLen, "/iTunes_Control/iTunes/iTunesCDB");
#else
	retCode = m_pDevWrapper->ReadFileContentFromDevice("/iTunes_Control/iTunes/iTunesCDB", (void **)&pCompress, &nLen);
#endif
	if ( retCode.afcError == kAMDNotFoundError || !nLen )
	{
		nLen = GetFP(NULL_ITCDB, (void**)&pCompress);
		retCode.mainError = ERR_OK;
	}
	else if ( retCode.mainError )
	{
		return retCode;
	}
	
	//SetFP("C:\\temp1\\itunesCDB1", pCompress, n)
#else

	FILE *_fp = utf8_fopen("C:\\1", "rb");
	fseek(_fp, 0, SEEK_END);
	nLen = ftell(_fp);
	fseek(_fp, 0, SEEK_SET);

	pCompress = (gchar *)malloc(nLen);
	fread(pCompress, 1, nLen, _fp);

#endif

	ParseItdb(pCompress, nLen);

	return retCode;
}

int ItdbManager::FreeItdb()
{
	SAFE_FREE(m_pItdb);
	SAFE_FREE(m_fimp.fcontents);
	memset(&m_fimp, 0, sizeof(FImport));
	return 0;
}

int ItdbManager::ParseItdb(char* pCompress, int nlen)
{
	COND_RETURN(!pCompress || !nlen, ERR_INVALID_PACKET);

	memset(&m_fimp, 0, sizeof(FImport));
	m_fimp.fcontents = (FContents*)g_malloc(sizeof(FContents));
	memset(m_fimp.fcontents, 0, sizeof(FContents));

	m_pItdb = (Itdb_iTunesDB*)malloc(sizeof(Itdb_iTunesDB));
	m_fimp.fcontents->contents = (gchar*)pCompress;
	m_fimp.fcontents->length = nlen;
	m_fimp.itdb = m_pItdb;

	memset(m_fimp.itdb, 0, sizeof(Itdb_iTunesDB));

	m_fimp.itdb->priv = (_Itdb_iTunesDB_Private*)g_malloc(sizeof(_Itdb_iTunesDB_Private));
	memset(m_fimp.itdb->priv, 0, sizeof(_Itdb_iTunesDB_Private));

	m_fimp.itdb->device = (Itdb_Device*)g_malloc(sizeof(Itdb_Device));
	memset(m_fimp.itdb->device, 0, sizeof(Itdb_Device));


	itdb_zlib_check_decompress_fimp(&m_fimp);

	parse_fimp(&m_fimp, 0);

#if 0
	FILE *fp = utf8_fopen("C:\\1_decomp", "wb");
	fwrite(m_buf, 1, m_bufLen, fp);
	SAFE_FCLOSE(fp);
#endif
	//WriteItdb();
	return ERR_OK;
}

int ItdbManager::DeleteTrack(std::vector<Itdb_Track *>tracks, std::vector<TrackIDsInfo *> *trackIDsInfo)
{
	int i;
	Itdb_Track *track;
	std::vector<TrackIDsInfo *> trackIDs;
	TrackIDsInfo *trackIDInfo;

	//if (!trackIDsInfo)
	//	return ERR_INVALID_PARAM;

	for (i = 0; i < (int)tracks.size(); i ++)
	{
		track  = tracks[i];
		trackIDInfo = new TrackIDsInfo();
		
		//delete playlist
		itdb_delete_track_from_all_playlist(m_pItdb, track, trackIDInfo->playlist_ids, &trackIDInfo->playlists_num);

		//delete artist
		if (track->priv && track->priv->artist_id)
			itdb_delete_artist(m_pItdb, track, &trackIDInfo->artist_id);

		//delete album
		if (track->priv && track->priv->album_id)
			itdb_delete_album(m_pItdb, track, &trackIDInfo->album_id);			

		trackIDInfo->track_id = track->dbid;

		trackIDs.push_back(trackIDInfo);

		m_pItdb->tracks = myRemoveGList(m_pItdb->tracks, track);
		SAFE_DELETE(track->priv);
		SAFE_DELETE(track);
	}

	if ( trackIDsInfo )
		*trackIDsInfo = trackIDs;
	return RET_SUCCESS;
}

//int ItdbManager::AddTrack(bool bDefault, vector<char *>& filePaths, char *strIBDPath, vector<TRACK_HEADER*> arrMediaData, AddTrackSynPlistInfo *plistInfo, vector<Itdb_Track *> *newTracks = NULL);

int ItdbManager::AddTrack(bool bDefault, vector<char *>& filePaths, char *strIBDPath, vector<TRACK_HEADER*> arrMediaData, AddTrackSynPlistInfo *plistInfo, vector<Itdb_Track *> *newTracks)
{
	char *pNewDevFilePath = NULL;
	Itdb_Track *pNewTrack = NULL;
	gchar *albumName, *artistName;
	Itdb_Album *album;
	Itdb_Artist *artist;
	int i;
	int strLen = 0;

	if (!plistInfo)
		return RET_FAIL;

	int nArrays = bDefault ? filePaths.size() : arrMediaData.size();
	plistInfo->mainplist_id = GetMainPlaylistID();
	plistInfo->itdb_id = GetItdbID();

	for ( i = 0; i < nArrays; i++ )
	{
		//add track
		char *strFileExt;
		if ( bDefault)
			strFileExt = GetFileExtPos(filePaths[i]);
		else
			strFileExt = arrMediaData[i]->type;

		if ( !strFileExt )	continue;

		if ( bDefault )
		{
			COND_RETURN ( !GetNewTrackFilePath(strFileExt, &pNewDevFilePath), ERR_START_SERVICE );	
		}
		else
		{
			pNewDevFilePath = (char*)strdup(arrMediaData[i]->path) ;
			str_replace(arrMediaData[i]->path, pNewDevFilePath, safe_strlen(pNewDevFilePath), '/', ':');

			Itdb_Track *orgTrack = itdb_exist_file(m_pItdb, pNewDevFilePath);
			if ( orgTrack )
			{
				char *pNewTrackPath = NULL;
				COND_RETURN ( !GetNewTrackFilePath(GetFileExtPos(orgTrack->ipod_path), &pNewTrackPath), ERR_START_SERVICE );

				COND_RETURN ( m_pDevWrapper->MovePath(orgTrack->ipod_path, pNewTrackPath), ERR_START_SERVICE );
				g_safe_free(orgTrack->ipod_path);
				orgTrack->ipod_path = pNewTrackPath;
			}
		}

		OutPutStringToFile("Music 34 1");

		pNewTrack = itdb_add_track(bDefault, m_pItdb, pNewDevFilePath
			, bDefault ? filePaths[i] : strIBDPath
			, bDefault ? NULL : arrMediaData[i] );
		
		OutPutStringToFile("Music 34 2");

		SAFE_FREE(pNewDevFilePath);

		OutPutStringToFile("Music 34 3");

		if ( !pNewTrack )
		{
			//MessageBoxA(NULL, "Fail Import!"
			//	, bDefault ? filePaths[i] : "Backup."
			//	, MB_OK);
			if ( bDefault)
			{
				SAFE_FREE(filePaths[i]);
				filePaths.erase(filePaths.begin() + i);
			}
			else
				arrMediaData.erase(arrMediaData.begin() + i);
			i--;
			nArrays--;
			continue;
		}
		OutPutStringToFile("Music 34 4");
		//add album
		albumName = pNewTrack->album;
		artistName = pNewTrack->albumartist ? pNewTrack->albumartist : pNewTrack->artist;
		album = itdb_album_by_names(m_pItdb, albumName, artistName);
		OutPutStringToFile("Music 34 4 -");
		if (album == NULL)
		{
			album = itdb_album_new_with_names(albumName, artistName);
			OutPutStringToFile("Music 34 4 - 1");
			itdb_album_add(m_pItdb, album, -1);
			OutPutStringToFile("Music 34 4 - 2");
			plistInfo->newAlbums.push_back(album);
		}

		OutPutStringToFile("Music 34 5");
		//add artist
		artist = itdb_artist_by_name(m_pItdb, artistName);
		if (artist == NULL)
		{
			OutPutStringToFile("Music 34 5 - 1");
			artist = itdb_artist_new_with_name(artistName);
			OutPutStringToFile("Music 34 5 - 2");
			itdb_artist_add(m_pItdb, artist, -1);
			OutPutStringToFile("Music 34 5 - 3");
			plistInfo->newArtists.push_back(artist);
		}

		//set album id and artist id to new track
		OutPutStringToFile("Music 34 6");
		pNewTrack->priv->album_id = album->mhia_id;
		pNewTrack->priv->album_pid = album->album_id;
		pNewTrack->priv->artist_id = artist->mhii_id;
		pNewTrack->priv->artist_pid = artist->artist_id;

		//add playlist
		itdb_playlist_add_track((Itdb_Playlist*)m_pItdb->main_playlist, pNewTrack, -1);
		OutPutStringToFile("Music 34 7");
		plistInfo->newTracks.push_back(pNewTrack);
		if (newTracks)
			newTracks->push_back(pNewTrack);
	}

	return RET_SUCCESS;
}

int ItdbManager::DeletePlaylist(Itdb_Playlist *playlist)
{
	itdb_playlist_remove(playlist);

	return RET_SUCCESS;
}

int ItdbManager::AddPlaylist(Itdb_Playlist *playlist)
{
	playlist->itdb = m_pItdb;
	itdb_playlist_add(playlist->itdb, playlist, -1);

	return RET_SUCCESS;
}

int ItdbManager::GetTracksByPaths(PlayListDataEntity* playlistEntity, std::vector<Itdb_Track*>& tracks)
{
	int i;
	GList *pComp = NULL;
	GList *totalTracks = m_pItdb->tracks;
	for ( i = 0; i < playlistEntity->GetTrackSize(); i++ )
	{
		MusicDataEntity *musicData = playlistEntity->GetTrack(i);
		
		/*int nlen = safe_strlen(musicData->GetFilePath());
		char bufCmp1[MAX_FNAME];
		str_replace(musicData->GetFilePath(), bufCmp1, nlen, '/', ':');*/

		char bufCmp2[MAX_FNAME];

		for( pComp = totalTracks; pComp; pComp = pComp->next )
		{
			Itdb_Track *pCmpTrack = (Itdb_Track*)pComp->data;
			//str_replace(pCmpTrack->ipod_path, bufCmp2, nlen, '/', ':');

			if ( compare_ipodPath(pCmpTrack->ipod_path, musicData->GetFilePath()) )
			//if ( _strcmpi(bufCmp1, bufCmp2) == 0 )
			{
				tracks.push_back(pCmpTrack);
				break;
			}
		}
	}
	return ERR_OK;
}

int ItdbManager::AddPlayLists(PlayListData *pPlayListData, AddPlaylistInfo *playlistInfo)
{
	int i;
	int nRet = ERR_OK;

	if ( !pPlayListData )	return ERR_OK;

	
	{
		for (i = 0; i < (int)pPlayListData->getCount(); i ++)
		{
			PlayListDataEntity *playlistEntity = pPlayListData->m_entities[i];
			Itdb_Playlist *playlist = new Itdb_Playlist();
			playlist->header_size = sizeof(Itdb_Playlist);
			playlist->mhod_num = 1;
			playlist->name = g_safe_strdup(playlistEntity->GetName());
			MHODData mhod;
			mhod.type = 1; //MHOD_ID_TITLE;
			mhod.data.string = g_safe_strdup(playlistEntity->GetName());
			Sleep(1000);
			mhod_to_bin(&mhod, &playlist->mhod[0], &playlist->mhod_size[0]);
			//mhod_to_bin(&mhod, playlist->mhod, playlist->mhod_size);

			AGAIN_RUN_INVALID_SOCKET(AddPlaylist(playlist))

			Sleep(1000);
			playlistEntity->SetPlaylistPtr(playlist);
			//MoveTracksToPlaylist(addTracks, playlist);
			//		addTracks.clear();

			playlistInfo->ids.push_back(playlist->id);
			playlistInfo->names.push_back(mhod.data.string);
		}
	}

	return nRet;
}

int ItdbManager::MoveTracksToPlaylist(std::vector<Itdb_Track *> &tracks, Itdb_Playlist *playlist)
{
	int i;
	int nRealMoveTracks = 0;
	
	if (tracks.size() == 0 || !playlist)
		return RET_FAIL;

	for (i = 0; i < (int)tracks.size(); i ++)
	{
		if ( itdb_playlist_add_track(playlist, tracks[i], -1) )
			nRealMoveTracks++;
	}

	return nRealMoveTracks;
}

int ItdbManager::DeleteTracksFromPlaylist(std::vector<Itdb_Track *> tracks, Itdb_Playlist *playlist)
{
	int i;

	if (tracks.size() == 0 || !playlist)
		return RET_FAIL;

	for (i = 0; i < (int)tracks.size(); i ++)
		itdb_playlist_remove_track(playlist, tracks[i]);

	return RET_SUCCESS;
}

int ItdbManager::WriteItdb()
{
	return 0;
	gchar *buf = NULL;
	guint32 len;
	get_itdb_buf(this, m_fimp.fcontents->contents, m_pItdb, &buf, &len, NULL);

#if	1
	m_pDevWrapper->WriteContentToDeviceFile(NULL, buf, len, "/iTunes_Control/iTunes/iTunesCDB");
#else
	FILE *fp = utf8_fopen("C:\\1.bin", "wb");
	fwrite(buf, len, 1, fp);
	SAFE_FCLOSE(fp);
#endif

	//SAFE_FCLOSE(fp);
	//FILE *fp = utf8_fopen("C:\\1.bin", "rb");
	//fseek(fp, 0, SEEK_END);
	//int nSize = ftell(fp);
	//void *p = malloc(nSize);
	//fseek(fp, 0, SEEK_SET);
	//fread(p, 1, nSize, fp);
	//SAFE_FCLOSE(fp);

	SAFE_FREE(buf);

	return RET_SUCCESS;
}

bool ItdbManager::GetHashKey(const void *a1, const void *a2, unsigned int a3, void* a4)
{
	COND_RETURN(!a1 || !a2 || !a3 || !a4 || !m_FunchashKey, false);

	m_FunchashKey(a1, a2, a3, a4);
	return true;
}

bool ItdbManager::GetNewTrackFilePath(char *srcFileExt, char **newFilePath)
{
	char *dirPath = NULL;

	do {
		SAFE_FREE(*newFilePath);
		COND_RETURN ( !MakeMediaDirAndFilePath("/iTunes_Control/Music", srcFileExt, &dirPath, newFilePath, 1), false );
	} while( itdb_exist_file(m_pItdb, *newFilePath) );

	if ( !m_pDevWrapper->ExistDeviceDirectory(dirPath) && !m_pDevWrapper->CreateDeviceDirectory(dirPath) )
		return false;
	return true;		
}

bool ItdbManager::MakeMediaDirAndFilePath(char *str_iTunes_Control_Node, char *strType, char **pStrDir, char **pStrFile, bool bMusicOrRingTone)
{	
	COND_RETURN ( !str_iTunes_Control_Node || !strType, false )
	BYTE dirV, fv1, fv2, fv3, fv4;
	srand(GetTickCount());
	Sleep(5);	
	dirV = (BYTE)(rand() % 12);
	fv1 = rand() % 26 + 65; // + 'A'
	fv2 = rand() % 26 + 65;
	fv3 = rand() % 26 + 65;
	fv4 = rand() % 26 + 65;

	if ( pStrDir )
		*pStrDir = (char*)malloc(safe_strlen(str_iTunes_Control_Node) + 0x6);
	if ( pStrFile )
		*pStrFile = (char*)malloc(safe_strlen(str_iTunes_Control_Node) + 0x10);

	if ( bMusicOrRingTone )
	{
		if ( *pStrDir )
			sprintf(*pStrDir, "%s/F%02d", str_iTunes_Control_Node, dirV);
		if ( *pStrFile )
			sprintf(*pStrFile, "%s:F%02d:%c%c%c%c.%s", str_iTunes_Control_Node, dirV, fv1, fv2, fv3, fv4, strType);
	}
	else
	{

	}

	str_replace(*pStrFile, *pStrFile, safe_strlen(*pStrFile), '/', ':' );
	return true;
}

guint64	ItdbManager::GetItdbID()
{
	if (!m_pItdb)
		return 0;

	return m_pItdb->priv->pid;
}

guint64 ItdbManager::GetMainPlaylistID()
{
	if (!m_pItdb)
		return 0;

	//return m_pItdb->main_playlist->id;
	return m_pItdb->main_playlistid;
}

