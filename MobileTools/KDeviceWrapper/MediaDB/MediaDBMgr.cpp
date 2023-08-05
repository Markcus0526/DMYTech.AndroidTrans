#include "StdAfx.h"
#include "MediaDBMgr.h"
#include "CommonFunctions.h"
#include "DllsWrapper.h"
//#include "sqliteDB\sqlite3.h"



tbl_album::tbl_album()
{
	memset(this, 0, sizeof(tbl_album));
}

tbl_album::~tbl_album()
{
	SAFE_FREE(album);
	SAFE_FREE(sort_album);
	//SAFE_FREE(grouping_key);
	SAFE_FREE(feed_url);
}

 tbl_album_artist::tbl_album_artist()
 {
 	memset(this, 0, sizeof(tbl_album_artist));
 }

 tbl_album_artist::~tbl_album_artist()
 {
	 SAFE_FREE(album_artist);
	 SAFE_FREE(sort_album_artist);
	 //SAFE_FREE(grouping_key);
 }

tbl_base_location::tbl_base_location()
{
	memset(this, 0, sizeof(tbl_base_location));
}

tbl_base_location::~tbl_base_location()
{
	SAFE_FREE(path);
}

tbl_container::tbl_container()
{
	memset(this, 0, sizeof(tbl_container));
}

tbl_container::~tbl_container()
{
	SAFE_FREE(name);
	SAFE_FREE(description);
	SAFE_FREE(filepath);
}

tbl_container_items::tbl_container_items()
{
	memset(this, 0, sizeof(tbl_container_items));
}

tbl_container_items::~tbl_container_items()
{
	SAFE_FREE(item_pid_data);
}

tbl_db_info::tbl_db_info()
{
	memset(this, 0, sizeof(tbl_db_info));
}

tbl_db_info::~tbl_db_info()
{
	SAFE_FREE(media_folder_url);
	SAFE_FREE(genius_cuid);
// 	SAFE_FREE(bib);
// 	SAFE_FREE(rib);
}

tbl_item::tbl_item()
{
	memset(this, 0, sizeof(tbl_item));
}

tbl_item::~tbl_item()
{
}

tbl_item_artist::tbl_item_artist()
{
	memset(this, 0, sizeof(tbl_item_artist));
}

tbl_item_artist::~tbl_item_artist()
{
	SAFE_FREE(item_artist);
	SAFE_FREE(sort_item_artist);
	SAFE_FREE(series_name);
	SAFE_FREE(sort_series_name);
	//SAFE_FREE(grouping_key);
}

tbl_item_extra::tbl_item_extra()
{
	memset(this, 0, sizeof(tbl_item_extra));
}

tbl_item_extra::~tbl_item_extra()
{
	SAFE_FREE(title);
	SAFE_FREE(sort_title);
	SAFE_FREE(location);
	//SAFE_FREE(integrity);
	SAFE_FREE(description);
	SAFE_FREE(comment);
	//SAFE_FREE(grouping);
}

tbl_item_stats::tbl_item_stats()
{
	memset(this, 0, sizeof(tbl_item_stats));
}

tbl_item_stats::~tbl_item_stats()
{
	SAFE_FREE(download_identifier);
}

tbl_item_store::tbl_item_store()
{
	memset(this, 0, sizeof(tbl_item_store));
}

tbl_item_store::~tbl_item_store()
{
}

tbl_genre::tbl_genre()
{
	memset(this, 0, sizeof(tbl_genre));
}

tbl_genre::~tbl_genre()
{
	SAFE_FREE(genre);
}

MediaDBMgr::MediaDBMgr(void)
{
	DoInitialize();
}

MediaDBMgr::MediaDBMgr(char *sqldbPath, bool bTotal)
{
	DoInitialize();
	LoadSqlDB(sqldbPath, bTotal);
}

MediaDBMgr::~MediaDBMgr(void)
{
	Uninitialize();
}

void MediaDBMgr::DoInitialize()
{

}

void MediaDBMgr::Uninitialize()
{
	SAFE_VECTOR_DELETE(tbl_album_list);
	SAFE_VECTOR_DELETE(tbl_album_artist_list);
	SAFE_VECTOR_DELETE(tbl_base_location_list);
	SAFE_VECTOR_DELETE(tbl_container_list);
	SAFE_VECTOR_DELETE(tbl_container_items_list);
	SAFE_VECTOR_DELETE(tbl_item_list);
	SAFE_VECTOR_DELETE(tbl_item_artist_list);
	SAFE_VECTOR_DELETE(tbl_item_extra_list);
	SAFE_VECTOR_DELETE(tbl_item_stats_list);

	SAFE_VECTOR_DELETE(tbl_item_store_list);
	SAFE_VECTOR_DELETE(tbl_genre_list);
}

int	MediaDBMgr::LoadSqlDB(char	*sqlDB, bool bTotal)
{
	sqlite3 *myDb = NULL;

	if (g_pDllsWrapper->sqlite3_open(sqlDB, &myDb) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		if (bTotal && ReadTblAlbum(myDb) != RET_SUCCESS)
 			return RET_FAIL;
 
 		if (bTotal && ReadTblAlbumArtist(myDb) != RET_SUCCESS)
 			return RET_FAIL;
 
 		if (bTotal && ReadTblBaseLocation(myDb) != RET_SUCCESS)
 			return RET_FAIL;
 
 		if (bTotal && ReadTblContainer(myDb) != RET_SUCCESS)
 			return RET_FAIL;
 
 		if (bTotal && ReadTblContainerItems(myDb) != RET_SUCCESS)
 			return RET_FAIL;
 
 		if (bTotal && ReadTblDbInfo(myDb) != RET_SUCCESS)
 			return RET_FAIL;

		if (ReadTblItem(myDb) != RET_SUCCESS)
			return RET_FAIL;

		if (bTotal && ReadTblItemArtist(myDb) != RET_SUCCESS)
			return RET_FAIL;

		if (ReadTblItemExtra(myDb) != RET_SUCCESS)
			return RET_FAIL;

		if (bTotal && ReadTblItemStats(myDb) != RET_SUCCESS)
			return RET_FAIL;

		if ( bTotal )
		{
			ReadTblGenre(myDb);

			ReadTblItemStore(myDb);
		}

	}
	g_pDllsWrapper->sqlite3_close(myDb);

	return RET_SUCCESS;
}

int64_t MediaDBMgr::GetRealItemPid(int64_t item_pid)
{
	if ( tbl_item_store_list.size() > 0 )
	{
		for( int i = 0; i < tbl_item_store_list.size(); i++ )
		{
			if ( tbl_item_store_list[i]->item_pid == item_pid )
				return tbl_item_store_list[i]->sync_id;
		}
	}
	return item_pid;
}

int MediaDBMgr::ReadTblItemStore(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col = 0;

	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, "SELECT item_pid, sync_id from item_store", -1, &stmt, 0) != SQLITE_OK)
		return RET_FAIL;

	while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
	{
		col = 0;
		tbl_item_store *record = new tbl_item_store();
		record->item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
		record->sync_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
		tbl_item_store_list.push_back(record);
	}
	SAFE_sqlite_finalize(stmt);
	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblAlbum(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		album_pid,\
		album,\
		sort_album,\
		album_artist_pid,\
		representative_item_pid,\
		grouping_key,\
		cloud_status,\
		artwork_cache_id,\
		user_rating,\
		all_compilations,\
		feed_url,\
		season_number\
		from album"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{		
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_album *record = new tbl_album();
			record->album_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->sort_album = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->album_artist_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->representative_item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->grouping_key = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);
			record->cloud_status = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->artwork_cache_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->user_rating = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->all_compilations = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->feed_url = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->season_number = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_album_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblAlbumArtist(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT\
		album_artist_pid,\
		album_artist,\
		sort_album_artist,\
		grouping_key,\
		cloud_status,\
		artwork_cache_id,\
		representative_item_pid\
		from album_artist"
		 , -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_album_artist *record = new tbl_album_artist;
			record->album_artist_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_artist = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->sort_album_artist = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->grouping_key = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);
			record->cloud_status = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->artwork_cache_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->representative_item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_album_artist_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblBaseLocation(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, "SELECT base_location_id, path from base_location", -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_base_location *record = new tbl_base_location;
			record->base_location_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->path = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			tbl_base_location_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblContainer(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT\
		container_pid,\
		distinguished_kind,\
		date_created,\
		date_modified,\
		name,\
		name_order,\
		parent_pid,\
		workout_template_id,\
		is_hidden,\
		description,\
		smart_evaluation_order,\
		smart_is_folder,\
		smart_is_dynamic,\
		smart_is_filtered,\
		smart_is_genius,\
		smart_enabled_only,\
		smart_is_limited,\
		smart_limit_kind,\
		smart_limit_order,\
		smart_limit_value,\
		smart_reverse_limit_order,\
		smart_criteria,\
		play_order,\
		is_reversed,\
		album_field_order,\
		repeat_mode,\
		shuffle_items,\
		has_been_shuffled,\
		filepath,\
		is_saveable,\
		is_src_remote,\
		is_ignored_syncing,\
		container_type,\
		is_container_type_active_target,\
		orig_date_modified,\
		store_cloud_id,\
		has_cloud_play_order\
		from container"
			, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_container *record = new tbl_container;
			record->container_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->distinguished_kind = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->date_created = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->date_modified = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->name = _strdup((const char*)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->name_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->parent_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->workout_template_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->is_hidden = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->description = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->smart_evaluation_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_is_folder = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_is_dynamic = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_is_filtered = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_is_genius = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_enabled_only = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_is_limited = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_limit_kind = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_limit_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_limit_value = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_reverse_limit_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->smart_criteria = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);
			record->play_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->is_reversed = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_field_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->repeat_mode = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->shuffle_items = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->has_been_shuffled = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->filepath = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->is_saveable = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->is_src_remote = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->is_ignored_syncing = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->container_type = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->is_container_type_active_target = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->orig_date_modified = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->store_cloud_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->has_cloud_play_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_container_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblContainerItems(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col, i;
	void *item_data;
	int items_len;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, "SELECT container_items.container_pid, container_items.item_pid_data, length(container_items.item_pid_data) as data_len from container_items", -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_container_items *record = new tbl_container_items;
			memset(record, 0, sizeof(tbl_container_items));
			record->container_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			item_data = (void *)g_pDllsWrapper->sqlite3_column_text(stmt, col++);
			items_len = g_pDllsWrapper->sqlite3_column_int(stmt, col++);

			SAFE_FREE(record->item_pid_data);
			record->item_pid_data = (int64_t*)malloc(items_len);
			record->nItemPidDatas = items_len / 8;
			memset(record->item_pid_data, 0, sizeof(items_len));

			for(i = 0; i < items_len; i+=8)
				record->item_pid_data[i / 8] = *(int64_t*)((char *)item_data + i);
			tbl_container_items_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblDbInfo(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT db_pid, primary_container_pid, media_folder_url, audio_language, subtitle_language, genius_cuid, bib, rib \
		from db_info"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		tbl_db_info_row.db_pid = 1434453673235;
		tbl_db_info_row.primary_container_pid = 223456345346;
		tbl_db_info_row.media_folder_url = NULL;
		tbl_db_info_row.audio_language = -1;
		tbl_db_info_row.subtitle_language = -1;
		tbl_db_info_row.genius_cuid = NULL;
		tbl_db_info_row.bib = NULL;
		tbl_db_info_row.rib = NULL;

		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_db_info_row.db_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_db_info_row.primary_container_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_db_info_row.media_folder_url = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			tbl_db_info_row.audio_language = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_db_info_row.subtitle_language = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_db_info_row.genius_cuid = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			tbl_db_info_row.bib = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);
			tbl_db_info_row.rib = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);
		}
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblItem(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		item_pid,\
		media_type,\
		title_order,\
		title_order_section,\
		item_artist_pid,\
		item_artist_order,\
		item_artist_order_section,\
		series_name_order,\
		series_name_order_section,\
		album_pid,\
		album_order,\
		album_order_section,\
		album_artist_pid,\
		album_artist_order,\
		album_artist_order_section,\
		composer_pid,\
		composer_order,\
		composer_order_section,\
		genre_id,\
		genre_order,\
		genre_order_section,\
		disc_number,\
		track_number,\
		episode_sort_id,\
		base_location_id,\
		exclude_from_shuffle\
		from item"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_item *record = new tbl_item;
			record->item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->media_type = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->title_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->title_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->item_artist_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->item_artist_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->item_artist_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->series_name_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->series_name_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_artist_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_artist_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->album_artist_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->composer_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->composer_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->composer_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->genre_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->genre_order = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->genre_order_section = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->disc_number = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->track_number = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->episode_sort_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->base_location_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->exclude_from_shuffle = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_item_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblItemArtist(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT\
		item_artist_pid,\
		item_artist,\
		sort_item_artist,\
		series_name,\
		sort_series_name,\
		grouping_key,\
		cloud_status,\
		representative_item_pid\
		from item_artist"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_item_artist *record = new tbl_item_artist;
			record->item_artist_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->item_artist = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->sort_item_artist = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->series_name = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->sort_series_name = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));
			record->grouping_key = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);
			record->cloud_status = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->representative_item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_item_artist_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblItemExtra(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT \
		item_pid,\
		title,\
		sort_title,\
		artwork_cache_id,\
		total_time_ms,\
		year,\
		location,\
		file_size,\
		integrity,\
		is_compilation,\
		is_audible_audio_book,\
		date_created,\
		date_modified,\
		media_kind,\
		content_rating,\
		content_rating_level,\
		is_user_disabled,\
		bpm,\
		genius_id,\
		description,\
		comment,\
		grouping,\
		pending_genius_checksum \
		from item_extra"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_item_extra *record = new tbl_item_extra;
			record->item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);			
			record->title = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));					
			record->sort_title = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));				
			record->artwork_cache_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);		
			record->total_time_ms = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);			
			record->year = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);					
			record->location = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));				
			record->file_size = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);				
			record->integrity = (void *)g_pDllsWrapper->sqlite3_column_blob(stmt, col++);				
			record->is_compilation = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);			
			record->is_audible_audio_book	 = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->date_created = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);			
			record->date_modified = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);			
			record->media_kind = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);				
			record->content_rating = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);			
			record->content_rating_level = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);	
			record->is_user_disabled = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);		
			record->bpm = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);						
			record->genius_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);				
			record->description = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));				
			record->comment = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));					
			record->grouping = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));				
			record->pending_genius_checksum = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			tbl_item_extra_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int	MediaDBMgr::ReadTblItemStats(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT\
		item_pid,\
		has_been_played,\
		date_played,\
		play_count_user,\
		play_count_recent,\
		skip_count_user,\
		skip_count_recent,\
		bookmark_time_ms,\
		user_rating,\
		hidden,\
		download_identifier\
		from item_stats"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_item_stats *record = new tbl_item_stats;

			record->item_pid = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->has_been_played = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->date_played = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->play_count_user = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->play_count_recent = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->skip_count_user = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->skip_count_recent = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->bookmark_time_ms = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->user_rating = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->hidden = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->download_identifier = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));

			tbl_item_stats_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}

	return RET_SUCCESS;
}

int		MediaDBMgr::ReadTblGenre(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT\
		genre_id,\
		genre\
		from genre"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			tbl_genre *record = new tbl_genre;

			record->genre_id = g_pDllsWrapper->sqlite3_column_int64(stmt, col++);
			record->genre = _strdup((const char *)g_pDllsWrapper->sqlite3_column_text(stmt, col++));

			tbl_genre_list.push_back(record);
		}
		SAFE_sqlite_finalize(stmt);
	}
	return RET_SUCCESS;
}


