#include "stdafx.h"
#include <config.h>

#include "itdb_private.h"
#include "itdb_device.h"
#include <string.h>
#include "CommonFunctions.h"
#include "CommonFunctions.h"

Itdb_Album *itdb_album_new (void)
{
	Itdb_Album *album = g_new0 (Itdb_Album, 1);
	return album;
}

Itdb_Album *itdb_album_new_with_names (gchar *album_name, gchar *artist_name)
{
	Itdb_Album *album = itdb_album_new();
	itdb_album_set_album_name(album, album_name);
	itdb_album_set_artist_name(album, artist_name);
	return album;
}

void itdb_album_set_album_name(Itdb_Album *album, gchar *album_name)
{	
	album->album_name = (gchar *)g_malloc(safe_strlen(album_name) + 1);

	OutPutStringToFile("Music 34 4 -- 1: %x", (DWORD)album->album_name);
	if (album->album_name)
		safe_strcpy(album->album_name, album_name);
}

void itdb_album_set_artist_name(Itdb_Album *album, gchar *artist_name)
{
	album->album_artist = (gchar *)g_malloc(safe_strlen(artist_name) + 1);

	if (album->album_artist)
		safe_strcpy(album->album_artist, artist_name);
}

void itdb_album_free (Itdb_Album *album)
{

}

void itdb_album_add (Itdb_iTunesDB *itdb, Itdb_Album *album, gint32 pos)
{
	g_return_if_fail (itdb);
	g_return_if_fail (album);

	album->itdb = itdb;
	album->mhia_id = itdb_album_new_id(itdb);
	album->album_id = itdb_album_new_album_id(itdb);


	itdb->albums = g_list_insert (itdb->albums, album, pos);

}

void itdb_album_remove (Itdb_Album *album)
{

}

void itdb_album_unlink (Itdb_Album *album)
{

}

Itdb_Album *itdb_album_duplicate (Itdb_Album *album)
{
	return NULL;
}

Itdb_Album *itdb_album_by_id (Itdb_iTunesDB *itdb, guint32 id)
{
	return NULL;
}

Itdb_Album *itdb_album_by_names (Itdb_iTunesDB *itdb, gchar *album_name, gchar *artist_name)
{
	GList *gl;
	Itdb_Album *album;
	for (gl = itdb->albums; gl; gl = g_list_next(gl))
	{
		album = (Itdb_Album *)gl->data;
		if (!safe_strcmp(album->album_name, album_name) && !safe_strcmp(album->album_artist, artist_name))
			return album;
	}

	return NULL;
}

GTree *itdb_album_id_tree_create (Itdb_iTunesDB *itdb)
{
	return NULL;
}

void itdb_album_id_tree_destroy (GTree *idtree)
{

}

Itdb_Album *itdb_album_id_tree_by_id (GTree *idtree, guint32 id)
{
	return NULL;
}

boolean itdb_delete_album(Itdb_iTunesDB *itdb, Itdb_Track *track, guint64 *album_id)
{
	GList *gl;
	Itdb_Album *album = NULL;

	for (gl = itdb->albums; gl; gl = g_list_next(gl))
	{
		album = (Itdb_Album *)gl->data;
		if (album->mhia_id == track->priv->album_id)
			break;
	}

	if (!album)
		return FALSE;

	if (album_id)
		*album_id = album->album_id;

	itdb->albums = myRemoveGList(itdb->albums, album);

	return true;
}

guint32 itdb_album_new_id(Itdb_iTunesDB *itdb)
{
	int i;
	GList *gl;
	Itdb_Album *album;
	bool bExist;
	guint32 new_id = NEW_ID_INIT_VAL;

	for (gl = itdb->albums; gl; gl = g_list_next(gl))
	{
		album = (Itdb_Album *)gl->data;
		new_id = album->mhia_id;
	}

	for (i = 0; i < NEW_ID_TRY_NUM; i ++)
	{
		new_id ++;
		bExist = false;
		for (gl = itdb->albums; gl; gl = g_list_next(gl))
		{
			album = (Itdb_Album *)gl->data;
			if (new_id == album->mhia_id)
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

guint64 itdb_album_new_album_id(Itdb_iTunesDB *itdb)
{
	int i;
	GList *gl;
	Itdb_Album *album;
	bool bExist;
	guint64 new_id;
	GUID guid;

	for (i = 0; i < NEW_ID_TRY_NUM; i ++)
	{
		CoCreateGuid(&guid);
		new_id  = *(guint64 *)&guid.Data4;

		bExist = false;
		for (gl = itdb->albums; gl; gl = g_list_next(gl))
		{
			album = (Itdb_Album *)gl->data;
			if (new_id == album->album_id)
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