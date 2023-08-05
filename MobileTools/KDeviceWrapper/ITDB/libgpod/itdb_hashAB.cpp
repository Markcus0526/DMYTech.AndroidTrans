/*
|  Copyright (c) 2010 Nikias Bassen <nikias@gmx.li>
| 
|  The code contained in this file is free software; you can redistribute
|  it and/or modify it under the terms of the GNU Lesser General Public
|  License as published by the Free Software Foundation; either version
|  2.1 of the License, or (at your option) any later version.
|
|  This file is distributed in the hope that it will be useful,
|  but WITHOUT ANY WARRANTY; without even the implied warranty of
|  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
|  Lesser General Public License for more details.
|
|  You should have received a copy of the GNU Lesser General Public
|  License along with this code; if not, write to the Free Software
|  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307
|  USA
|
|  iTunes and iPod are trademarks of Apple
|
|  This product is not supported/written/published by Apple!
*/

#include "stdafx.h"
#if HAVE_CONFIG_H
#include <config.h>
#endif
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "rijndael.h"

#include <glib/gstdio.h>

#include "gmodule.h"

#include "itdb_device.h"
#include "db-itunes-parser.h"
#include "itdb_private.h"
#include "sha1.h"

typedef void (*calcHashAB_t)(unsigned char target[57], const unsigned char sha1[20], const unsigned char uuid[20], const unsigned char rnd_bytes[23]);
static calcHashAB_t calc_hashAB = NULL;

static gboolean load_libhashab()
{
	gchar *path;
	GModule *handle;

	if (!g_module_supported()) {
		return FALSE;
	}
	path = g_module_build_path(NULL, "hashab");
	handle = g_module_open(path, G_MODULE_BIND_LAZY);
	g_safe_free(path);
	if (!handle) {
		return FALSE;
	}

	//if (!g_module_symbol(handle, "calcHashAB", (void**)&calc_hashAB)) {
	if (!g_module_symbol(handle, "xgen_hash_ab", (void**)&calc_hashAB)) {
		g_module_close(handle);
		//g_warning("symbol 'calcHashAB' not found");
		return FALSE;
	}
	g_module_make_resident(handle);

	printf("***** hashAB support successfully loaded *****\n");

	return TRUE;
}

static void itdb_hashAB_compute_itunesdb_sha1 (unsigned char *itdb_data, 
					       gsize itdb_len,
					       unsigned char checksum[20])
{
	guint64 backup18;
	guint64 backup58;
	guint64 backup60;
	guint32 backup68;
	gchar backup72[46];
	gchar backupAB[57];

	g_assert (itdb_len >= 0x6c);

	backup18 = *(guint64 *)(itdb_data + 0x18);
	backup58 = *(guint64 *)(itdb_data + 0x58);
	backup60 = *(guint64 *)(itdb_data + 0x60);
	backup68 = *(guint32 *)(itdb_data + 0x68);
	memcpy(backup72, itdb_data + 0x72, 46);
	memcpy(backupAB, itdb_data + 0xAB, 57);

	*(guint64 *)(itdb_data + 0x18) = 0;
	*(guint64 *)(itdb_data + 0x58) = 0;
	*(guint64 *)(itdb_data + 0x60) = 0;
	*(guint32 *)(itdb_data + 0x68) = 0;
	memset(itdb_data + 0x72, 0, 46);
	memset(itdb_data + 0xAB, 0, 57);

    memset(checksum, 0, 20);
	sha1(itdb_data, itdb_len, checksum);

	*(guint64 *)(itdb_data + 0x18) = backup18;
	*(guint64 *)(itdb_data + 0x58) = backup58;
	*(guint64 *)(itdb_data + 0x60) = backup60;
	*(guint32 *)(itdb_data + 0x68) = backup68;
	memcpy(itdb_data + 0x72, backup72, 46);
	memcpy(itdb_data + 0xAB, backupAB, 57);
}

gboolean itdb_hashAB_compute_hash_for_sha1 (const Itdb_Device *device,
					    const guchar sha1[20],
					    guchar signature[57],
					    GError **error)
{
    unsigned char uuid[21];
    unsigned char rndpart[24] = "ABCDEFGHIJKLMNOPQRSTUVW";

    if (calc_hashAB == NULL) {
	if (!load_libhashab()) {
	    g_set_error (error, 0, -1, "Unsupported checksum type");
	    return FALSE;
	}
    }

    if (!itdb_device_get_hex_uuid(device, uuid)) return FALSE;

    calc_hashAB(signature, sha1, uuid, rndpart);

    return TRUE;
}

gboolean itdb_hashAB_write_hash (const Itdb_Device *device,
				 unsigned char *itdb_data,
				 gsize itdb_len,
				 unsigned char sha1[20],
				 GError **error)
{
    MhbdHeader *header;

    if (itdb_len < 0xF4) {
	g_set_error (error, 0, -1, "iTunesDB file too small to write checksum");
	return FALSE;
    }

    header = (MhbdHeader *)itdb_data;
    header->hashing_scheme = GUINT16_FROM_LE (ITDB_CHECKSUM_HASHAB);
    itdb_hashAB_compute_itunesdb_sha1 (itdb_data, itdb_len, sha1);
    return itdb_hashAB_compute_hash_for_sha1 (device, sha1, header->hashAB, error);
}
