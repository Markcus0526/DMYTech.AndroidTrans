#include "StdAfx.h"
#include "RecordingDBMgr.h"
#include "CommonFunctions.h"
#include "DllsWrapper.h"
#include "VoiceMemoData.h"
//#include "sqliteDB\sqlite3.h"

#define SAFE_VECTOR_DELETE(x) \
	for (int i = 0; i < (int)x.size(); i ++ ) \
		delete x[i];	\
	x.clear();


RecordingDBMgr::RecordingDBMgr(void)
{
	DoInitialize();
}

RecordingDBMgr::RecordingDBMgr(char *sqldbPath)
{
	DoInitialize();
	LoadSqlDB(sqldbPath);
}

RecordingDBMgr::~RecordingDBMgr(void)
{
	Uninitialize();
}

void RecordingDBMgr::DoInitialize()
{

}

void RecordingDBMgr::Uninitialize()
{
	SAFE_VECTOR_DELETE(tbl_album_list);
}

int	RecordingDBMgr::LoadSqlDB(char	*sqlDB)
{
	sqlite3 *myDb = NULL;

	if (g_pDllsWrapper->sqlite3_open(sqlDB, &myDb) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		if (ReadTblAlbum(myDb) != RET_SUCCESS)
 			return RET_FAIL;
	}
	g_pDllsWrapper->sqlite3_close(myDb);

	return RET_SUCCESS;
}

int	RecordingDBMgr::ReadTblAlbum(sqlite3* sqlDB)
{
	sqlite3_stmt *stmt = NULL;
	int col;
	if (g_pDllsWrapper->sqlite3_prepare(sqlDB, 
		"SELECT Z_PK, Z_ENT, Z_OPT, ZLABELPRESET, ZDATE, ZDURATION, ZPATH, ZCUSTOMLABEL FROM ZRECORDING"
		, -1, &stmt, 0) != SQLITE_OK)
	{
		return RET_FAIL;
	}
	else
	{
		
		while(g_pDllsWrapper->sqlite3_step(stmt) == SQLITE_ROW)
		{	
			col = 0;
			VoiceMemoDataEntity *vmEntity = new VoiceMemoDataEntity;
			
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // Z_PK
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // Z_ENT
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // Z_OPT
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // ZLABELPRESET
			g_pDllsWrapper->sqlite3_column_int(stmt, col++); // ZDATE
			vmEntity->SetDuration((int)g_pDllsWrapper->sqlite3_column_int(stmt, col++)); // ZDURATION
			vmEntity->SetFilePath((char*)g_pDllsWrapper->sqlite3_column_text(stmt, col++)); // ZPATH
			vmEntity->SetName((char*)g_pDllsWrapper->sqlite3_column_text(stmt, col++)); // ZCUSTOMLABEL			
		}
		g_pDllsWrapper->sqlite3_finalize(stmt);
	}

	return RET_SUCCESS;
}




