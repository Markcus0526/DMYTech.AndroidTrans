package com.damy.android.chuanshuagent.common;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午2:02
 * To change this template use File | Settings | File Templates.
 */
public class CSEnumHelper {
    // sequence number
    public final static int ISN = 1; // Initial Start Number
    public final static int FEN = 10000000; // Final End Number

    // contacts data type
    public final static byte CONTACTS_TYPE_VCF = 1;

    // call log data type
    public final static byte CALLLOG_TYPE_XML = 1;

    // sms data type
    public final static byte SMS_TYPE_XML = 1;

    // return codes
    public final static byte RET_SUCCESS = 0;
    public final static byte RET_FAIL_NORMAL = 1;

    // watchdog interval
    public final static int WATCHDOG_INTERVAL = 5; // seconds
}
