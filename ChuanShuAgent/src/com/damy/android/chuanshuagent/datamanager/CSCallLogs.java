package com.damy.android.chuanshuagent.datamanager;

import android.content.ContentResolver;
import android.content.ContentValues;
import android.database.Cursor;
import android.database.sqlite.SQLiteException;
import android.net.Uri;
import android.provider.CallLog;
import android.provider.ContactsContract;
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
public class CSCallLogs {
    public static class CallLogData {
        public String number;
        public String name;
        public String type;
        public String date;
        public String duration;

        private CallLogData(String number, String name, String type, String date, String duration) {
            this.number = number;
            this.name = name;
            this.type = type;
            this.date = date;
            this.duration = duration;
        }
    }

    public static final String TEMP_FILE = "/CallLog.xml";
    public static final String TEMP_FILE_RESTORE = "/CallLog2.xml";

    private static FileOutputStream outStream = null;
    private static XmlSerializer xmlSerializer;

    private static FileInputStream inStream = null;
    private static XmlPullParser xmlParser;
    // We don't use namespaces
    private static final String ns = null;


    public static int getCallLogsCount() {
        int nRet;

        Cursor c = CSGlobal.g_appctx.getContentResolver().query(CallLog.Calls.CONTENT_URI, null, null, null, null);
        nRet = c.getCount();
        c.deactivate();

        return nRet;
    }

    // http://www.linuxidc.com/Linux/2011-10/45651.htm
    //public static void smsExport() {
    public static void xmlStart() {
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
            xmlSerializer = Xml.newSerializer();
            xmlSerializer.setOutput(outStream, "UTF-8");
            xmlSerializer.startDocument("UTF-8", true);
            xmlSerializer.startTag(null, "calllog");
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public static String doBackup() throws Exception {
        xmlStart();

        Cursor cursor = null;
        try {
            ContentResolver conResolver = CSGlobal.g_appctx.getContentResolver();
            String[] projection = new String[] { CallLog.Calls.NUMBER, CallLog.Calls.CACHED_NAME,
                    CallLog.Calls.TYPE, CallLog.Calls.DATE, CallLog.Calls.DURATION };

            cursor = conResolver.query(CallLog.Calls.CONTENT_URI, projection, null, null, CallLog.Calls.DEFAULT_SORT_ORDER);
            if (cursor.moveToFirst()) {
                String number;
                String cached_name;
                String type;
                String date;
                String duration;

                do {
                    number = cursor.getString(cursor.getColumnIndex(CallLog.Calls.NUMBER));
                    if (number == null) {
                        number = "";
                    }

                    cached_name = cursor.getString(cursor.getColumnIndex(CallLog.Calls.CACHED_NAME));
                    if (cached_name== null) {
                        cached_name = "";
                    }

                    type = cursor.getString(cursor.getColumnIndex(CallLog.Calls.TYPE));
                    if (type == null) {
                        type = "";
                    }

                    date = cursor.getString(cursor.getColumnIndex(CallLog.Calls.DATE));
                    if (date == null) {
                        date = "";
                    }

                    duration = cursor.getString(cursor.getColumnIndex(CallLog.Calls.DURATION));
                    if (duration == null) {
                        duration = "";
                    }

                    // 生成xml子标记
                    // 开始标记
                    xmlSerializer.startTag(null, "item");

                    // 加入属性
                    xmlSerializer.attribute(null, CallLog.Calls.NUMBER, number);
                    xmlSerializer.attribute(null, CallLog.Calls.CACHED_NAME, cached_name);
                    xmlSerializer.attribute(null, CallLog.Calls.TYPE, type);
                    xmlSerializer.attribute(null, CallLog.Calls.DATE, date);
                    xmlSerializer.attribute(null, CallLog.Calls.DURATION, duration);

                    // 结束标记
                    xmlSerializer.endTag(null, "item");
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

        xmlSerializer.endTag(null, "calllog");
        xmlSerializer.endDocument();
        outStream.flush();
        outStream.close();

        String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE;
        return szTempFilePath;
    }

    // http://stackoverflow.com/questions/3166039/android-adding-number-to-call-logs
    public static void insertPlaceholderCall(ContentResolver contentResolver, CallLogData callLogInfo) {
        ContentValues values = new ContentValues();
        values.put(CallLog.Calls.NUMBER, callLogInfo.number);
        values.put(CallLog.Calls.DATE, callLogInfo.date);
        values.put(CallLog.Calls.DURATION, callLogInfo.duration);
        values.put(CallLog.Calls.TYPE, callLogInfo.type); //CallLog.Calls.OUTGOING_TYPE
        values.put(CallLog.Calls.NEW, 1);
        values.put(CallLog.Calls.CACHED_NAME, callLogInfo.name);
        values.put(CallLog.Calls.CACHED_NUMBER_TYPE, 0);
        values.put(CallLog.Calls.CACHED_NUMBER_LABEL, "");

        contentResolver.insert(CallLog.Calls.CONTENT_URI, values);
    }

    // http://www.linuxidc.com/Linux/2011-11/46385.htm

    public static String getFilePathForRestore() {
        String szTempFilePath = CSGlobal.g_appctx.getCacheDir().getAbsolutePath() + TEMP_FILE_RESTORE;

        return szTempFilePath;
    }

    public static void doRestore() {
        String szTempPath = getFilePathForRestore();

        File fXmlFile = new File(szTempPath);
        while ( !fXmlFile.exists() || !fXmlFile.isFile() ) {
            return;
        }

        try {
            inStream = new FileInputStream(fXmlFile);

            List<CallLogData> callLogsData = parse(inStream);
            for ( int i=0; i<callLogsData.size(); i++ ) {
                insertPlaceholderCall(CSGlobal.g_appctx.getContentResolver(), callLogsData.get(i));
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

        parser.require(XmlPullParser.START_TAG, ns, "calllog");
        while (parser.next() != XmlPullParser.END_TAG) {
            if (parser.getEventType() != XmlPullParser.START_TAG) {
                continue;
            }
            String name = parser.getName();
            // Starts by looking for the CallLogData tag
            if (name.equals("item")) {
                entries.add(readCallLogData(parser));
            } else {
                skip(parser);
            }
        }
        return entries;
    }

    // Parses the contents of an CallLogData. If it encounters a title, summary, or link tag, hands them off
// to their respective "read" methods for processing. Otherwise, skips the tag.
    private static CallLogData readCallLogData(XmlPullParser parser) throws XmlPullParserException, IOException {
        parser.require(XmlPullParser.START_TAG, ns, "item");

        String number = parser.getAttributeValue(ns, "number");
        String name = parser.getAttributeValue(ns, "name");
        String type = parser.getAttributeValue(ns, "type");
        String date = parser.getAttributeValue(ns, "date");
        String duration = parser.getAttributeValue(ns, "duration");

        parser.next();

        /*
        while (parser.next() != XmlPullParser.END_TAG) {
            if (parser.getEventType() != XmlPullParser.START_TAG) {
                continue;
            }
            String field = parser.getName();
            if (field.equals("number")) {
                number = readNumber(parser);
            } else if (field.equals("name")) {
                name = readName(parser);
            } else if (field.equals("type")) {
                type = readType(parser);
            } else if (field.equals("date")) {
                date = readDate(parser);
            } else if (field.equals("duration")) {
                duration = readDuration(parser);
            } else {
                skip(parser);
            }
        }*/
        return new CallLogData(number, name, type, date, duration);
    }

    // Processes number tags in the feed.
    private static String readNumber(XmlPullParser parser) throws IOException, XmlPullParserException {
        parser.require(XmlPullParser.START_TAG, ns, "number");
        String number = readText(parser);
        parser.require(XmlPullParser.END_TAG, ns, "number");
        return number;
    }

    // Processes name tags in the feed.
    private static String readName(XmlPullParser parser) throws IOException, XmlPullParserException {
        parser.require(XmlPullParser.START_TAG, ns, "name");
        String name = readText(parser);
        parser.require(XmlPullParser.END_TAG, ns, "name");
        return name;
    }

    // Processes type tags in the feed.
    private static String readType(XmlPullParser parser) throws IOException, XmlPullParserException {
        parser.require(XmlPullParser.START_TAG, ns, "type");
        String type = readText(parser);
        parser.require(XmlPullParser.END_TAG, ns, "type");
        return type;
    }

    // Processes date tags in the feed.
    private static String readDate(XmlPullParser parser) throws IOException, XmlPullParserException {
        parser.require(XmlPullParser.START_TAG, ns, "date");
        String date = readText(parser);
        parser.require(XmlPullParser.END_TAG, ns, "date");
        return date;
    }

    // Processes duration tags in the feed.
    private static String readDuration(XmlPullParser parser) throws IOException, XmlPullParserException {
        parser.require(XmlPullParser.START_TAG, ns, "duration");
        String duration = readText(parser);
        parser.require(XmlPullParser.END_TAG, ns, "duration");
        return duration;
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
        CSGlobal.g_appctx.getContentResolver().delete(CallLog.Calls.CONTENT_URI, null, null);
    }
}
