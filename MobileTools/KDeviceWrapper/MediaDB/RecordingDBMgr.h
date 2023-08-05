#ifndef _RECORDINGDBMGR_HEADER_
#define _RECORDINGDBMGR_HEADER_
#pragma once

#include <vector>
#include "tbl_data_types.h"

//Return values
#define RET_FAIL	0
#define RET_SUCCESS 1



using namespace std;
class RecordingDBMgr
{
public:
	RecordingDBMgr(void);
	RecordingDBMgr(char *sqldbPath);
	~RecordingDBMgr(void);

	void	DoInitialize();
	void	Uninitialize();
	int		LoadSqlDB(char	*path);
	int		ReadTblAlbum(sqlite3* sqlDB);

	vector <tbl_album*>				tbl_album_list;
};

#endif /*_MEDIA_DBMGR_HEADER_*/

