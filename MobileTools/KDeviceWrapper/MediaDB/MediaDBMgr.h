#ifndef _MEDIA_DBMGR_HEADER_
#define _MEDIA_DBMGR_HEADER_
#pragma once

#include <vector>
#include "tbl_data_types.h"

//Return values
#define RET_FAIL	0
#define RET_SUCCESS 1



using namespace std;
class MediaDBMgr
{
public:
	MediaDBMgr(void);
	MediaDBMgr(char *sqldbPath, bool bTotal = true);
	~MediaDBMgr(void);

	void	DoInitialize();
	void	Uninitialize();
	int		LoadSqlDB(char	*path, bool bTotal);
	int		ReadTblAlbum(sqlite3* sqlDB);
	int		ReadTblAlbumArtist(sqlite3* sqlDB);
	int		ReadTblBaseLocation(sqlite3* sqlDB);
	int		ReadTblContainer(sqlite3* sqlDB);
	int		ReadTblContainerItems(sqlite3* sqlDB);
	int		ReadTblDbInfo(sqlite3* sqlDB);
	int		ReadTblItem(sqlite3* sqlDB);
	int		ReadTblItemArtist(sqlite3* sqlDB);
	int		ReadTblItemExtra(sqlite3* sqlDB);
	int		ReadTblItemStats(sqlite3* sqlDB);
	int		ReadTblGenre(sqlite3* sqlDB);

	int		ReadTblItemStore(sqlite3* sqlDB);
	
	int64_t GetRealItemPid(int64_t item_pid);

	vector <tbl_album*>				tbl_album_list;
	vector <tbl_album_artist*>		tbl_album_artist_list;
	vector <tbl_base_location*>		tbl_base_location_list;
	vector <tbl_container*>			tbl_container_list;
	vector <tbl_container_items*>	tbl_container_items_list;
	tbl_db_info						tbl_db_info_row;
	vector <tbl_item*>				tbl_item_list;
	vector <tbl_item_artist*>		tbl_item_artist_list;
	vector <tbl_item_extra*>		tbl_item_extra_list;
	vector <tbl_item_stats*>		tbl_item_stats_list;
	vector <tbl_item_store*>		tbl_item_store_list;
	vector <tbl_genre*>				tbl_genre_list;
};

#endif /*_MEDIA_DBMGR_HEADER_*/

