#ifndef _TBL_DATA_TYPES_HEADER
#define _TBL_DATA_TYPES_HEADER

#define MAX_CONTAINER_SIZE		256

//table data structures
class tbl_album
{
public:
	tbl_album();
	~tbl_album();

	int64_t			album_pid;
	char			*album;
	char			*sort_album;
	int64_t			album_artist_pid;
	int64_t			representative_item_pid;
	void			*grouping_key;
	int64_t			cloud_status;
	int64_t			artwork_cache_id;
	int64_t			user_rating;
	int64_t			all_compilations;
	char			*feed_url;
	int64_t			season_number;
};

class tbl_album_artist
{
public:
 	tbl_album_artist();
 	~tbl_album_artist();

	int64_t			album_artist_pid;
	char			*album_artist;
	char			*sort_album_artist;
	void			*grouping_key;
	int64_t			cloud_status;
	int64_t			artwork_cache_id;
	int64_t			representative_item_pid;
};

class tbl_base_location
{
public:
	tbl_base_location();
	~tbl_base_location();

	int64_t			base_location_id;
	char			*path;
};

class tbl_container
{
public:
	tbl_container();
	~tbl_container();

	int64_t			container_pid;
	int64_t			distinguished_kind;
	int64_t			date_created;
	int64_t			date_modified;
	char			*name;
	int64_t			name_order;
	int64_t			parent_pid;
	//int64_t			media_kinds;
	int64_t			workout_template_id;
	int64_t			is_hidden;
	char			*description;
	int64_t			smart_evaluation_order;
	int64_t			smart_is_folder;
	int64_t			smart_is_dynamic;
	int64_t			smart_is_filtered;
	int64_t			smart_is_genius;
	int64_t			smart_enabled_only;
	int64_t			smart_is_limited;
	int64_t			smart_limit_kind;
	int64_t			smart_limit_order;
	int64_t			smart_limit_value;
	int64_t			smart_reverse_limit_order;
	void			*smart_criteria;
	int64_t			play_order;
	int64_t			is_reversed;
	int64_t			album_field_order;
	int64_t			repeat_mode;
	int64_t			shuffle_items;
	int64_t			has_been_shuffled;
	char			*filepath;
	int64_t			is_saveable;
	int64_t			is_src_remote;
	int64_t			is_ignored_syncing;
	int64_t			container_type;
	int64_t			is_container_type_active_target;
	int64_t			orig_date_modified;
	int64_t			store_cloud_id;
	int64_t			has_cloud_play_order;
};

class tbl_container_items
{
public:
	tbl_container_items();
	~tbl_container_items();

	int64_t			container_pid;
	int				nItemPidDatas;
	int64_t			*item_pid_data;
};

class tbl_db_info
{
public:
	tbl_db_info();
	~tbl_db_info();

	int64_t			db_pid;
	int64_t			primary_container_pid;
	char			*media_folder_url;
	int64_t			audio_language;
	int64_t			subtitle_language;
	char			*genius_cuid;
	void			*bib;
	void			*rib;
};

class tbl_item
{
public:
	tbl_item();
	~tbl_item();

	int64_t			item_pid;
	int64_t			media_type;
	int64_t			title_order;
	int64_t			title_order_section;
	int64_t			item_artist_pid;
	int64_t			item_artist_order;
	int64_t			item_artist_order_section;
	int64_t			series_name_order;
	int64_t			series_name_order_section;
	int64_t			album_pid;
	int64_t			album_order;
	int64_t			album_order_section;
	int64_t			album_artist_pid;
	int64_t			album_artist_order;
	int64_t			album_artist_order_section;
	int64_t			composer_pid;
	int64_t			composer_order;
	int64_t			composer_order_section;
	int64_t			genre_id;
	int64_t			genre_order;
	int64_t			genre_order_section;
	int64_t			disc_number;
	int64_t			track_number;
	//int64_t			location_kind_id;
	int64_t			episode_sort_id;
	//int64_t			store_link_id;
	//int64_t			category_id;
	int64_t			base_location_id;
	int64_t			exclude_from_shuffle;
};

class tbl_item_artist
{
public:
	tbl_item_artist();
	~tbl_item_artist();

	int64_t			item_artist_pid;
	char			*item_artist;
	char			*sort_item_artist;
	char			*series_name;
	char			*sort_series_name;
	void			*grouping_key;
	int64_t			cloud_status;
	int64_t			representative_item_pid;
};

class tbl_item_extra
{
public:
	tbl_item_extra();
	~tbl_item_extra();

	int64_t	item_pid				;			
	char*	title					;				
	char*	sort_title				;
	int64_t	artwork_cache_id		;
	int64_t	total_time_ms			;
	int64_t	year					;
	char*	location				;
	int64_t	file_size				;
	void*	integrity				;
	int64_t	is_compilation			;
	int64_t	is_audible_audio_book	;
	int64_t	date_created			;
	int64_t	date_modified			;
	int64_t	media_kind				;
	int64_t	content_rating			;
	int64_t	content_rating_level	;
	int64_t	is_user_disabled		;
	int64_t	bpm						;
	int64_t	genius_id				;
	char*	description				;
	char*	comment					;
	char*	grouping				;
	int64_t	pending_genius_checksum	;
};


class tbl_item_stats
{
public:
	tbl_item_stats();
	~tbl_item_stats();

	int64_t			item_pid;
	int64_t			has_been_played;
	int64_t			date_played;
	int64_t			play_count_user;
	int64_t			play_count_recent;
	//int64_t			date_skipeed;
	int64_t			skip_count_user;
	int64_t			skip_count_recent;
	int64_t			bookmark_time_ms;
	int64_t			user_rating;
	int64_t			hidden;
	//int64_t			is_downloading;
	char			*download_identifier;
};

class tbl_genre
{
public:
	tbl_genre();
	~tbl_genre();

	int64_t			genre_id;
	char			*genre;
};


class tbl_item_store
{
public:
	tbl_item_store();
	~tbl_item_store();

	int64_t			item_pid;
	int64_t			sync_id;
};

#endif /*_TBL_DATA_TYPES_HEADER*/
