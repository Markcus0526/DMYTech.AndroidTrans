package com.damy.android.chuanshuagent.datamanager;

import android.app.Activity;
import android.content.ContentResolver;
import android.database.Cursor;
import android.database.sqlite.SQLiteDatabase;
import android.database.sqlite.SQLiteStatement;
import android.os.Environment;
import android.provider.ContactsContract.Contacts;
import android.provider.ContactsContract.CommonDataKinds.Email;
import android.provider.ContactsContract.CommonDataKinds.Phone;
import android.provider.ContactsContract.CommonDataKinds.Photo;
import com.damy.android.chuanshuagent.common.CSGlobal;
import vcard.io.Contact;
import vcard.io.VCardIO;

import java.io.*;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午3:02
 * To change this template use File | Settings | File Templates.
 */
public class CSContacts {
    public static final String TEMP_FILE = "/Contacts.vcf";
    public static final String TEMP_FILE_RESTORE = "/Contacts2.vcf";

    static final String SYNCDATA_TABLE_NAME = "sync";
    static final String PERSONID = "person";
    static final String SYNCID = "syncid";

    public static int getContactsCount() {
        final ContentResolver cResolver = CSGlobal.g_appctx.getContentResolver();
        final Cursor allContacts = cResolver.query(Contacts.CONTENT_URI, null, null, null, null);

        return allContacts.getCount();

        //return VCardIO.getContactsCount(CSGlobal.g_appctx);
    }

    public static String doBackup(Activity activity) {
        try {
            String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE;
            final BufferedWriter vcfBuffer = new BufferedWriter(new FileWriter(szTempFilePath));

            final ContentResolver cResolver = CSGlobal.g_appctx.getContentResolver();
            final Cursor allContacts = cResolver.query(Contacts.CONTENT_URI, null, null, null, null);

            if (allContacts == null || !allContacts.moveToFirst()) {
                //app.updateStatus("No contacts found");
                allContacts.close();
                return null;
            }


            final long maxlen = allContacts.getCount();

            // Start lengthy operation in a background thread
            //new Thread(new Runnable() {
            //    public void run() {
                    long exportStatus = 0;
                    VCardIO.DatabaseHelper mOpenHelper = new VCardIO.DatabaseHelper(CSGlobal.g_appctx);

                    //synchronized (syncMonitor) {
                    //    mAction = Action.EXPORT;
                    //    syncFileName = fileName;
                    //}

                    // showNotification();
                    SQLiteDatabase db = mOpenHelper.getWritableDatabase();
                    SQLiteStatement querySyncId = db.compileStatement("SELECT " + SYNCID + " FROM " + SYNCDATA_TABLE_NAME + " WHERE " + PERSONID + "=?");
                    SQLiteStatement queryPersonId = db.compileStatement("SELECT " + PERSONID + " FROM " + SYNCDATA_TABLE_NAME + " WHERE " + SYNCID + "=?");
                    SQLiteStatement insertSyncId = db.compileStatement("INSERT INTO  " + SYNCDATA_TABLE_NAME + " (" + PERSONID + "," + SYNCID + ") VALUES (?,?)");
                    Contact parseContact = new Contact(querySyncId, queryPersonId, insertSyncId);
                    try {
                        boolean hasNext = true;
                        do  {
                            parseContact.populate(allContacts, cResolver);
                            parseContact.writeVCard(vcfBuffer);

                            ++exportStatus;

                            // Update the progress bar
                            //app.updateProgress((int) (100 * exportStatus / maxlen));

                            hasNext = allContacts.moveToNext();
                        } while (hasNext);
                        vcfBuffer.close();
                        db.close();
                        //app.updateProgress(100);
                        //synchronized (syncMonitor) {
                        //    mAction = Action.IDLE;
                        //    //showNotification();
                        //}
                        //stopSelf();
                    } catch (IOException e) {
                        //app.updateStatus("Write error: " + e.getMessage());
                    }
            //    }
            //}).start();

            return szTempFilePath;
        } catch (IOException e) {
            //app.updateStatus("Error opening file: " + e.getMessage());
            return null;
        }
    }

    public static String getFilePathForRestore() {
        String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE_RESTORE;

        return szTempFilePath;
    }

    public static void doRestore() {
        String szTempPath = getFilePathForRestore();

        File fVcfFile = new File(szTempPath);
        while ( !fVcfFile.exists() || !fVcfFile.isFile() ) {
            return;
        }

        try {
        final BufferedReader vcfBuffer = new BufferedReader(new FileReader(fVcfFile));

        //final long maxlen = fVcfFile.length();

        // Start lengthy operation in a background thread
        //new Thread(new Runnable() {
        //    public void run() {
        //        long importStatus = 0;

        //        synchronized (syncMonitor) {
        //            mAction = Action.IMPORT;
        //            syncFileName = fileName;
        //        }

                // showNotification();
            VCardIO.DatabaseHelper mOpenHelper = new VCardIO.DatabaseHelper(CSGlobal.g_appctx);
                SQLiteDatabase db = mOpenHelper.getWritableDatabase();
                SQLiteStatement querySyncId = db.compileStatement("SELECT " + SYNCID + " FROM " + SYNCDATA_TABLE_NAME + " WHERE " + PERSONID + "=?");
                SQLiteStatement queryPersonId = db.compileStatement("SELECT " + PERSONID + " FROM " + SYNCDATA_TABLE_NAME + " WHERE " + SYNCID + "=?");
                SQLiteStatement insertSyncId = db.compileStatement("INSERT INTO  " + SYNCDATA_TABLE_NAME + " (" + PERSONID + "," + SYNCID + ") VALUES (?,?)");
                Contact parseContact = new Contact(querySyncId, queryPersonId, insertSyncId);

                try {
                    long ret = 0;
                    do  {
                        ret = parseContact.parseVCard(vcfBuffer);
                        if (ret >= 0) {
                            parseContact.addContact(CSGlobal.g_appctx, 0, true); // bReplace = trues
                            //importStatus += parseContact.getParseLen();

                            // Update the progress bar
                            //app.updateProgress((int) (100 * importStatus / maxlen));
                        }
                    } while (ret > 0);

                    db.close();
                    //app.updateProgress(100);
                    //synchronized (syncMonitor) {
                    //    mAction = Action.IDLE;
                        // showNotification();
                    //}
                    //stopSelf();
                } catch (IOException e) {
                    e.printStackTrace();
                }
            //}
        //}).start();
        } catch ( FileNotFoundException e ) {
            e.printStackTrace();
        }
    }

    public static void doErase() {
        CSGlobal.g_appctx.getContentResolver().delete(Contacts.CONTENT_URI, null, null);
    }
}
