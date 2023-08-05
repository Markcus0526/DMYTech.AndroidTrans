package com.damy.android.chuanshuagent.datamanager;

import android.content.ContentResolver;
import android.database.Cursor;
import android.database.sqlite.SQLiteException;
import android.net.Uri;
import android.os.Environment;
import android.provider.MediaStore;
import android.util.Log;
import com.damy.android.chuanshuagent.common.CSGlobal;

import java.io.File;
import java.util.ArrayList;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午3:03
 * To change this template use File | Settings | File Templates.
 */
public class CSMusic {
    public static class STMusicInfo {
        public final static int TYPE_ALARM = 1;
        public final static int TYPE_MUSIC = 2;
        public final static int TYPE_NOTIFICATION = 3;
        public final static int TYPE_PODCAST = 4;
        public final static int TYPE_RINGTONE = 5;

        String szName;
        String szAlbum;
        int nType;
        String szPath;
    }
    
    public static int getMusicCount() {
        // http://stackoverflow.com/questions/4195660/get-list-of-photo-galleries-on-android
        String[] projection = { MediaStore.MediaColumns.DATA, MediaStore.Audio.Media.DISPLAY_NAME };

        Cursor cursor = CSGlobal.g_appctx.getContentResolver().query(MediaStore.Audio.Media.EXTERNAL_CONTENT_URI, 
                projection, null, null, null);

        return cursor.getCount();
    }

    public static ArrayList<STMusicInfo> getMusicInfos() {
        Cursor cursor = null;
        ArrayList<STMusicInfo> musicList = null;

        try {
            ContentResolver conResolver = CSGlobal.g_appctx.getContentResolver();
            String[] projection = new String[] { MediaStore.Audio.Media.DISPLAY_NAME,
                    MediaStore.Audio.Media.ALBUM, MediaStore.Audio.Media.IS_ALARM,
                    MediaStore.Audio.Media.IS_MUSIC, MediaStore.Audio.Media.IS_NOTIFICATION,
                    MediaStore.Audio.Media.IS_PODCAST, MediaStore.Audio.Media.IS_RINGTONE,
                    MediaStore.Audio.Media.DATA };

            cursor = conResolver.query(MediaStore.Audio.Media.EXTERNAL_CONTENT_URI, projection, null, null,
                    MediaStore.Audio.Media.DEFAULT_SORT_ORDER);

            musicList = new ArrayList<STMusicInfo>(cursor.getCount());

            if (cursor.moveToFirst()) {
                do {
                    STMusicInfo musicInfo = new STMusicInfo();

                    musicInfo.szName = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.DISPLAY_NAME));
                    if (musicInfo.szName == null) {
                        musicInfo.szName = "";
                    }

                    musicInfo.szAlbum = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.ALBUM));
                    if (musicInfo.szAlbum == null) {
                        musicInfo.szAlbum = "";
                    }

                    musicInfo.szPath = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.DATA));
                    if (musicInfo.szPath == null) {
                        musicInfo.szPath = "";
                    }

                    do {
                        int nColIndex = cursor.getColumnIndex(MediaStore.Audio.Media.IS_ALARM);

                        String szType = cursor.getString(nColIndex);
                        if ( szType != null && szType.compareTo("1") == 0 ) {
                            musicInfo.nType = STMusicInfo.TYPE_ALARM;
                            break;
                        }

                        szType = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.IS_MUSIC));
                        if ( szType != null && szType.compareTo("1") == 0 ) {
                            musicInfo.nType = STMusicInfo.TYPE_MUSIC;
                            break;
                        }

                        szType = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.IS_NOTIFICATION));
                        if ( szType != null && szType.compareTo("1") == 0 ) {
                            musicInfo.nType = STMusicInfo.TYPE_NOTIFICATION;
                            break;
                        }

                        szType = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.IS_PODCAST));
                        if ( szType != null && szType.compareTo("1") == 0 ) {
                            musicInfo.nType = STMusicInfo.TYPE_PODCAST;
                            break;
                        }

                        szType = cursor.getString(cursor.getColumnIndex(MediaStore.Audio.Media.IS_RINGTONE));
                        if ( szType != null && szType.compareTo("1") == 0 ) {
                            musicInfo.nType = STMusicInfo.TYPE_RINGTONE;
                            break;
                        }
                    } while ( false );

                    musicList.add(musicInfo);
                } while (cursor.moveToNext());
            } else {
                return null;
            }
        } catch (SQLiteException ex) {
            ex.printStackTrace();
            Log.d("SQLiteException:", ex.getMessage());
        } finally {
            if(cursor != null) {
                cursor.close();//手动关闭cursor，及时回收
            }
        }

        return musicList;
    }

    public static String getFilePathForRestore(int i_nType, String i_szAlbum, String i_szFileName) {
        String szAlbumDir = Environment.getExternalStorageDirectory().getAbsolutePath() + "/" + i_szAlbum;

        File fAlbumDir = new File(szAlbumDir);
        while ( fAlbumDir.exists() && !fAlbumDir.isDirectory() ) {
            szAlbumDir += "_";
            fAlbumDir = new File(szAlbumDir);
        }

        if ( fAlbumDir.exists() == false ) {
            fAlbumDir.mkdir();
        }

        String szTempFilePath = szAlbumDir + "/" + i_szFileName;
        return szTempFilePath;
    }
}
