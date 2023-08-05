#include "stdafx.h"
#include <config.h>

#include "itdb_private.h"
#include "itdb_device.h"
#include <string.h>
#include "CommonFunctions.h"

Itdb_Artist *itdb_artist_new (void)
{
	Itdb_Artist *artist = g_new0 (Itdb_Artist, 1);
	return artist;
}

Itdb_Artist *itdb_artist_new_with_name (gchar *artist_name)
{
	OutPutStringToFile("Music 34 5 - 1 _ 1");
	Itdb_Artist *artist = itdb_artist_new();
	OutPutStringToFile("Music 34 5 - 1 _ 2");
	itdb_artist_set_name(artist, artist_name);
	return artist;
}

void itdb_artist_set_name(Itdb_Artist *artist, gchar *name)
{
	OutPutStringToFile("Music 34 5 - 1 _ 4");
	artist->mhod = (gchar *)g_malloc(safe_strlen(name) + 1);
	OutPutStringToFile("itdb_artist_set_name %x", (DWORD)artist->mhod);

	if (artist->mhod)
		safe_strcpy(artist->mhod, name);
}

void itdb_artist_free (Itdb_Artist *artist)
{

}

void itdb_artist_add (Itdb_iTunesDB *itdb, Itdb_Artist *artist, gint32 pos)
{
	g_return_if_fail (itdb);
	g_return_if_fail (artist);

	artist->mhii_id = itdb_artist_new_id(itdb);
	artist->artist_id = itdb_artist_new_artist_id(itdb);
	artist->itdb = itdb;

	itdb->artists = g_list_insert (itdb->artists, artist, pos);

}

void itdb_artist_remove (Itdb_Artist *artist)
{

}

void itdb_artist_unlink (Itdb_Artist *artist)
{

}

Itdb_Artist *itdb_artist_duplicate (Itdb_Artist *artist)
{
	return NULL;
}

Itdb_Artist *itdb_artist_by_id (Itdb_iTunesDB *itdb, guint32 id)
{
	return NULL;
}

GTree *itdb_artist_id_tree_create (Itdb_iTunesDB *itdb)
{
	return NULL;
}

void itdb_artist_id_tree_destroy (GTree *idtree)
{

}

Itdb_Artist *itdb_artist_id_tree_by_id (GTree *idtree, guint32 id)
{
	return NULL;
}

guint32 itdb_artist_new_id(Itdb_iTunesDB *itdb)
{
	int i;
	GList *gl;
	Itdb_Artist *artist;
	bool bExist;
	guint32 new_id = NEW_ID_INIT_VAL;

	for (gl = itdb->artists; gl; gl = g_list_next(gl))
	{
		artist = (Itdb_Artist *)gl->data;
		new_id = artist->mhii_id;
	}

	for (i = 0; i < NEW_ID_TRY_NUM; i ++)
	{
		new_id ++;
		bExist = false;
		for (gl = itdb->artists; gl; gl = g_list_next(gl))
		{
			artist = (Itdb_Artist *)gl->data;
			if (new_id == artist->mhii_id)
			{
				bExist = true;
				break;
			}
		}

		if (!bExist)
			break;
	}

	if (i >= NEW_ID_TRY_NUM && bExist)
		return 0;

	return new_id;
}

guint64 itdb_artist_new_artist_id(Itdb_iTunesDB *itdb)
{
	int i;
	GList *gl;
	Itdb_Artist *artist;
	bool bExist;
	guint64 new_id;
	GUID guid;

	for (i = 0; i < NEW_ID_TRY_NUM; i ++)
	{
		CoCreateGuid(&guid);
		new_id  = *(guint64 *)&guid.Data4;

		bExist = false;
		for (gl = itdb->artists; gl; gl = g_list_next(gl))
		{
			artist = (Itdb_Artist *)gl->data;
			if (new_id == artist->artist_id)
			{
				bExist = true;
				break;
			}
		}

		if (!bExist)
			break;
	}

	if (i >= NEW_ID_TRY_NUM && bExist)
		return 0;

	return new_id;
}

Itdb_Artist *itdb_artist_by_name (Itdb_iTunesDB *itdb, gchar *artist_name)
{
	GList *gl;
	Itdb_Artist *artist;
	for (gl = itdb->artists; gl; gl = g_list_next(gl))
	{
		artist = (Itdb_Artist *)gl->data;
		
		if (artist && !safe_strcmp(artist->mhod, artist_name))
			return artist;
	}

	return NULL;
}