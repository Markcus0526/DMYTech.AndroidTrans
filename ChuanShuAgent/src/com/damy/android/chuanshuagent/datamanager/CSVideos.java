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
 * Time: 上午3:04
 * To change this template use File | Settings | File Templates.
 */
public class CSVideos {
    public static class STVideoInfo {
        String szName;
        String szAlbum;
        String szPath;
    }

    public static int getVideosCount() {
        // http://stackoverflow.com/questions/4195660/get-list-of-photo-galleries-on-android
        String[] projection = { MediaStore.MediaColumns.DATA, MediaStore.Video.Media.BUCKET_DISPLAY_NAME };

        Cursor cursor = CSGlobal.g_appctx.getContentResolver().query(MediaStore.Video.Media.EXTERNAL_CONTENT_URI,
                projection, null, null, null);

        return cursor.getCount();
    }

    public static ArrayList<STVideoInfo> getVideoInfos() {
        Cursor cursor = null;
        ArrayList<STVideoInfo> videoList = null;

        try {
            ContentResolver conResolver = CSGlobal.g_appctx.getContentResolver();
            String[] projection = new String[] { MediaStore.Video.Media.DISPLAY_NAME,
                    MediaStore.Video.Media.ALBUM, MediaStore.Video.Media.DATA };

            cursor = conResolver.query(MediaStore.Video.Media.EXTERNAL_CONTENT_URI, projection, null, null,
                    MediaStore.Video.Media.DEFAULT_SORT_ORDER);

            videoList = new ArrayList<STVideoInfo>(cursor.getCount());

            if (cursor.moveToFirst()) {
                do {
                    STVideoInfo videoInfo = new STVideoInfo();

                    videoInfo.szName = cursor.getString(cursor.getColumnIndex(MediaStore.Video.Media.DISPLAY_NAME));
                    if (videoInfo.szName == null) {
                        videoInfo.szName = "";
                    }

                    videoInfo.szAlbum = cursor.getString(cursor.getColumnIndex(MediaStore.Video.Media.ALBUM));
                    if (videoInfo.szAlbum == null) {
                        videoInfo.szAlbum = "";
                    }

                    videoInfo.szPath = cursor.getString(cursor.getColumnIndex(MediaStore.Video.Media.DATA));
                    if (videoInfo.szPath == null) {
                        videoInfo.szPath = "";
                    }

                    videoList.add(videoInfo);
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

        return videoList;
    }

    public static String getFilePathForRestore(String i_szAlbum, String i_szFileName) {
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
