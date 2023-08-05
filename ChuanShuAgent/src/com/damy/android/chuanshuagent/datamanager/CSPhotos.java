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
public class CSPhotos {
    public static class STPhotoInfo {
        String szName;
        String szCategory;
        String szPath;
    }

    public static int getPhotosCount() {
        // http://stackoverflow.com/questions/4195660/get-list-of-photo-galleries-on-android
        String[] projection = { MediaStore.MediaColumns.DATA, MediaStore.Images.Media.BUCKET_DISPLAY_NAME };

        Cursor cursor = CSGlobal.g_appctx.getContentResolver().query(MediaStore.Images.Media.EXTERNAL_CONTENT_URI,
                projection, null, null, null);

        return cursor.getCount();
    }

    public static ArrayList<STPhotoInfo> getPhotoInfos() {
        Cursor cursor = null;
        ArrayList<STPhotoInfo> photoList = null;

        try {
            ContentResolver conResolver = CSGlobal.g_appctx.getContentResolver();
            String[] projection = new String[] { MediaStore.Images.Media.DISPLAY_NAME,
                    MediaStore.Images.Media.BUCKET_DISPLAY_NAME, MediaStore.Images.Media.DATA };

            cursor = conResolver.query(MediaStore.Images.Media.EXTERNAL_CONTENT_URI, projection, null, null,
                    MediaStore.Images.Media.DEFAULT_SORT_ORDER);

            photoList = new ArrayList<STPhotoInfo>(cursor.getCount());

            if (cursor.moveToFirst()) {
                do {
                    STPhotoInfo photoInfo = new STPhotoInfo();

                    photoInfo.szName = cursor.getString(cursor.getColumnIndex(MediaStore.Images.Media.DISPLAY_NAME));
                    if (photoInfo.szName == null) {
                        photoInfo.szName = "";
                    }

                    photoInfo.szCategory = cursor.getString(cursor.getColumnIndex(MediaStore.Images.Media.BUCKET_DISPLAY_NAME));
                    if (photoInfo.szCategory == null) {
                        photoInfo.szCategory = "";
                    }

                    photoInfo.szPath = cursor.getString(cursor.getColumnIndex(MediaStore.Images.Media.DATA));
                    if (photoInfo.szPath == null) {
                        photoInfo.szPath = "";
                    }

                    photoList.add(photoInfo);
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

        return photoList;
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
