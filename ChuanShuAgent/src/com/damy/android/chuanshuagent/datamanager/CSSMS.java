package com.damy.android.chuanshuagent.datamanager;

import android.content.ContentResolver;
import android.content.ContentValues;
import android.content.Context;
import android.database.Cursor;
import android.database.sqlite.SQLiteException;
import android.net.Uri;
import android.os.Environment;
import android.util.Log;
import android.util.Xml;
import com.damy.android.chuanshuagent.common.CSGlobal;
import org.xmlpull.v1.XmlPullParser;
import org.xmlpull.v1.XmlPullParserException;
import org.xmlpull.v1.XmlSerializer;

import java.io.*;
import java.util.ArrayList;
import java.util.List;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午3:03
 * To change this template use File | Settings | File Templates.
 */
public class CSSMS {
    public static final String TEMP_FILE = "/Sms.xml";
    public static final String TEMP_FILE_RESTORE = "/Sms2.xml";

    public static final String SMS_URI_ALL = "content://sms/";
    private static FileOutputStream outStream = null;
    private static XmlSerializer serializer;

    private static FileInputStream inStream = null;
    private static XmlPullParser xmlParser;
    // We don't use namespaces
    private static final String ns = null;

    public static class SmsData {
        public String address;
        public String person;
        public String date;
        public String protocol;
        public String read;
        public String status;
        public String type;
        public String reply_path_present;
        public String body;
        public String locked;
        public String error_code;
        public String seen;
        
        public static final String ADDRESS = "address";
        public static final String PERSON = "person";
        public static final String DATE = "date";
        public static final String PROTOCOL = "protocol";
        public static final String READ = "read";
        public static final String STATUS = "status";
        public static final String TYPE = "type";
        public static final String REPLY_PATH_PRESENT = "reply_path_present";
        public static final String BODY = "body";
        public static final String LOCKED = "locked";
        public static final String ERROR_CODE = "error_code";
        public static final String SEEN = "seen";

        private SmsData(String address, String person, String date, String protocol, String read, String status,
                        String type, String reply_path_present, String body, String locked, String error_code, String seen)
        {
            this.address = address;
            this.person = person;
            this.date = date;
            this.protocol = protocol;
            this.read = read;
            this.status = status;
            this.type = type;
            this.reply_path_present = reply_path_present;
            this.body = body;
            this.locked = locked;
            this.error_code = error_code;
            this.seen = seen;
        }
    }

    public static int getSmsCount() {
        // http://stackoverflow.com/questions/3718687/get-number-of-unread-sms
        int nRet;
        final Uri SMS_INBOX = Uri.parse("content://sms/inbox");

        Cursor c = CSGlobal.g_appctx.getContentResolver().query(SMS_INBOX, null, null, null, null);
        if ( c == null ) { // Samsung SM-T210 (Android Pad)
            return 0;
        }

        nRet = c.getCount();
        c.deactivate();

        return nRet;
    }

    // http://www.linuxidc.com/Linux/2011-10/45651.htm
    //public static void smsExport() {
    private static void xmlStart() {
        /*String path = Environment.getExternalStorageDirectory().getPath() + "/exportSms";
        File file = new File(path);
        if (!file.exists()) {
            file.mkdirs();
        }

        File file2 = new File(path, "message.xml");*/
        String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE;
        File file2 = new File(szTempFilePath);

        try {
            outStream = new FileOutputStream(file2);
            serializer = Xml.newSerializer();
            serializer.setOutput(outStream, "UTF-8");
            serializer.startDocument("UTF-8", true);
            serializer.startTag(null, "sms");
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public static String doBackup() throws Exception {
        xmlStart();

        Cursor cursor = null;
        try {
            ContentResolver conResolver = CSGlobal.g_appctx.getContentResolver();
            String[] projection = new String[] { SmsData.ADDRESS, SmsData.PERSON, SmsData.DATE, SmsData.PROTOCOL,
                    SmsData.READ, SmsData.STATUS, SmsData.TYPE, SmsData.REPLY_PATH_PRESENT,
                    SmsData.BODY,SmsData.LOCKED,SmsData.ERROR_CODE, SmsData.SEEN }; // type=1是收件箱，==2是发件箱;read=0表示未读，read=1表示读过，seen=0表示未读，seen=1表示读过
            Uri uri = Uri.parse(SMS_URI_ALL);
            cursor = conResolver.query(uri, projection, null, null, "_id asc");
            if (cursor.moveToFirst()) {                    // 查看数据库sms表得知 subject和service_center始终是null所以这里就不获取它们的数据了。
                String address;
                String person;
                String date;
                String protocol;
                String read;
                String status;
                String type;
                String reply_path_present;
                String body;
                String locked;
                String error_code;
                String seen;

                do { // 如果address == null，xml文件中是不会生成该属性的,为了保证解析时，属性能够根据索引一一对应，必须要保证所有的item标记的属性数量和顺序是一致的
                    address = cursor.getString(cursor.getColumnIndex(SmsData.ADDRESS));
                    if (address == null) {
                        address = "";
                    }

                    person = cursor.getString(cursor.getColumnIndex(SmsData.PERSON));
                    if (person == null) {
                        person = "";
                    }

                    date = cursor.getString(cursor.getColumnIndex(SmsData.DATE));
                    if (date == null) {
                        date = "";
                    }

                    protocol = cursor.getString(cursor.getColumnIndex(SmsData.PROTOCOL));
                    if (protocol == null) {// 为了便于xml解析
                        protocol = "";
                    }

                    read = cursor.getString(cursor.getColumnIndex(SmsData.READ));
                    if (read == null) {
                        read = "";
                    }

                    status = cursor.getString(cursor.getColumnIndex(SmsData.STATUS));
                    if (status == null) {
                        status = "";
                    }

                    type = cursor.getString(cursor.getColumnIndex(SmsData.TYPE));
                    if (type == null) {
                        type = "";
                    }

                    reply_path_present = cursor.getString(cursor.getColumnIndex(SmsData.REPLY_PATH_PRESENT));
                    if (reply_path_present == null) {// 为了便于XML解析
                        reply_path_present = "";
                    }

                    body = cursor.getString(cursor.getColumnIndex(SmsData.BODY));
                    if (body == null) {
                        body = "";
                    }

                    locked = cursor.getString(cursor.getColumnIndex(SmsData.LOCKED));
                    if (locked == null) {
                        locked = "";
                    }

                    error_code = cursor.getString(cursor.getColumnIndex(SmsData.ERROR_CODE));
                    if (error_code == null) {
                        error_code = "";
                    }

                    seen = cursor.getString(cursor.getColumnIndex(SmsData.SEEN));
                    if (seen == null) {
                        seen = "";
                    }

                    // 生成xml子标记
                    // 开始标记
                    serializer.startTag(null, "item");

                    // 加入属性
                    serializer.attribute(null, SmsData.ADDRESS, address);
                    serializer.attribute(null, SmsData.PERSON, person);
                    serializer.attribute(null, SmsData.DATE, date);
                    serializer.attribute(null, SmsData.PROTOCOL, protocol);
                    serializer.attribute(null, SmsData.READ, read);
                    serializer.attribute(null, SmsData.STATUS, status);
                    serializer.attribute(null, SmsData.TYPE, type);
                    serializer.attribute(null, SmsData.REPLY_PATH_PRESENT, reply_path_present);
                    serializer.attribute(null, SmsData.BODY, body);
                    serializer.attribute(null, SmsData.LOCKED, locked);
                    serializer.attribute(null, SmsData.ERROR_CODE, error_code);
                    serializer.attribute(null, SmsData.SEEN, seen);

                    // 结束标记
                    serializer.endTag(null, "item");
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

        serializer.endTag(null, "sms");
        serializer.endDocument();
        outStream.flush();
        outStream.close();

        String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE;
        return szTempFilePath;
    }

    public static String getFilePathForRestore() {
        String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE_RESTORE;

        return szTempFilePath;
    }

    public static void insertPlaceholderCall(ContentResolver contentResolver, SmsData smsInfo) {
        ContentValues values = new ContentValues();

        values.put(SmsData.ADDRESS, smsInfo.address);
        values.put(SmsData.PERSON, smsInfo.person);
        values.put(SmsData.DATE, smsInfo.date);
        values.put(SmsData.PROTOCOL, smsInfo.protocol);
        values.put(SmsData.READ, smsInfo.read);
        values.put(SmsData.STATUS, smsInfo.status);
        values.put(SmsData.TYPE, smsInfo.type);
        values.put(SmsData.REPLY_PATH_PRESENT, smsInfo.reply_path_present);
        values.put(SmsData.BODY, smsInfo.body);
        values.put(SmsData.LOCKED, smsInfo.locked);
        values.put(SmsData.ERROR_CODE, smsInfo.error_code);
        values.put(SmsData.SEEN, smsInfo.seen);

        Uri uri = Uri.parse(SMS_URI_ALL);
        contentResolver.insert(uri, values);
    }

    public static void doRestore() {
        String szTempPath = getFilePathForRestore();

        File fXmlFile = new File(szTempPath);
        while ( !fXmlFile.exists() || !fXmlFile.isFile() ) {
            return;
        }

        try {
            inStream = new FileInputStream(fXmlFile);

            List<SmsData> smsData = parse(inStream);
            for ( int i=0; i<smsData.size(); i++ ) {
                insertPlaceholderCall(CSGlobal.g_appctx.getContentResolver(), smsData.get(i));
            }
        } catch ( Exception e ) {
            e.printStackTrace();
        }
    }

    // http://developer.android.com/training/basics/network-ops/xml.html
    private static List parse(InputStream in) throws XmlPullParserException, IOException {
        try {
            XmlPullParser parser = Xml.newPullParser();
            parser.setFeature(XmlPullParser.FEATURE_PROCESS_NAMESPACES, false);
            parser.setInput(in, null);
            parser.nextTag();
            return readFeed(parser);
        } finally {
            in.close();
        }
    }

    private static List readFeed(XmlPullParser parser) throws XmlPullParserException, IOException {
        List entries = new ArrayList();

        parser.require(XmlPullParser.START_TAG, ns, "sms");
        while (parser.next() != XmlPullParser.END_TAG) {
            if (parser.getEventType() != XmlPullParser.START_TAG) {
                continue;
            }
            String name = parser.getName();
            // Starts by looking for the CallLogData tag
            if (name.equals("item")) {
                entries.add(readSmsData(parser));
            } else {
                skip(parser);
            }
        }
        return entries;
    }

    // Parses the contents of an CallLogData. If it encounters a title, summary, or link tag, hands them off
    // to their respective "read" methods for processing. Otherwise, skips the tag.
    private static SmsData readSmsData(XmlPullParser parser) throws XmlPullParserException, IOException {
        parser.require(XmlPullParser.START_TAG, ns, "item");

        String address = parser.getAttributeValue(ns, SmsData.ADDRESS);
        String person = parser.getAttributeValue(ns, SmsData.PERSON);
        String date = parser.getAttributeValue(ns, SmsData.DATE);
        String protocol = parser.getAttributeValue(ns, SmsData.PROTOCOL);
        String read = parser.getAttributeValue(ns, SmsData.READ);
        String status = parser.getAttributeValue(ns, SmsData.STATUS);
        String type = parser.getAttributeValue(ns, SmsData.TYPE);
        String reply_path_present = parser.getAttributeValue(ns, SmsData.REPLY_PATH_PRESENT);
        String body = parser.getAttributeValue(ns, SmsData.BODY);
        String locked = parser.getAttributeValue(ns, SmsData.LOCKED);
        String error_code = parser.getAttributeValue(ns, SmsData.ERROR_CODE);
        String seen = parser.getAttributeValue(ns, SmsData.SEEN);

        parser.next();

        return new SmsData(address, person, date, protocol, read, status, type, reply_path_present, body, locked,
                error_code, seen);
    }

    // Processes name tags in the feed.
    private static String readField(XmlPullParser parser, String fieldName) throws IOException, XmlPullParserException {
        parser.require(XmlPullParser.START_TAG, ns, fieldName);
        String fieldValue = readText(parser);
        parser.require(XmlPullParser.END_TAG, ns, fieldName);
        return fieldValue;
    }

    // For the tags title and summary, extracts their text values.
    private static String readText(XmlPullParser parser) throws IOException, XmlPullParserException {
        String result = "";
        if (parser.next() == XmlPullParser.TEXT) {
            result = parser.getText();
            parser.nextTag();
        }
        return result;
    }

    private static void skip(XmlPullParser parser) throws XmlPullParserException, IOException {
        if (parser.getEventType() != XmlPullParser.START_TAG) {
            throw new IllegalStateException();
        }
        int depth = 1;
        while (depth != 0) {
            switch (parser.next()) {
                case XmlPullParser.END_TAG:
                    depth--;
                    break;
                case XmlPullParser.START_TAG:
                    depth++;
                    break;
            }
        }
    }

    public static void doErase() {
        Uri uri = Uri.parse(SMS_URI_ALL);
        CSGlobal.g_appctx.getContentResolver().delete(uri, null, null);
    }
}
