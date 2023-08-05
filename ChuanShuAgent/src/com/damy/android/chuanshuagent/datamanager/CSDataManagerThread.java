package com.damy.android.chuanshuagent.datamanager;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.net.Uri;
import android.provider.MediaStore;
import android.util.Log;
import com.damy.android.Utils.Utils;
import com.damy.android.chuanshuagent.net.CSPacket;
import com.damy.android.chuanshuagent.net.CSSessionReader;
import com.damy.android.chuanshuagent.net.CSSessionWriter;

import java.io.*;
import java.nio.ByteBuffer;
import java.util.ArrayList;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 下午12:52
 * To change this template use File | Settings | File Templates.
 */
public class CSDataManagerThread extends Thread implements Runnable {
    public boolean m_bRun = true;
    public Activity m_activity;

    public CSDataManagerThread(Activity activity) {
        m_activity = activity;
    }
    public void copyBytes ( byte[] dstBytes, byte[] srcBytes ) {
        if ( srcBytes == null ) {
            return;
        }

        int srcCount = srcBytes.length;
        if ( dstBytes == null ) {
            dstBytes = new byte[srcCount];
        }

        int dstCount = dstBytes.length;
        for ( int i=0; i<dstCount; i++ ) {
            if ( i < srcCount ) {
                dstBytes[i] = srcBytes[i];
            } else {
                dstBytes[i] = 0;
            }
        }
    }

    @Override
    public void run() {
        super.run();

        File tmpfile = null;
        BufferedOutputStream out = null;

        try {
            while ( m_bRun == true ) {
                CSPacket pktRecv = CSSessionReader.g_readQueue.take();
                CSPacket pktSend = null;

                switch ( pktRecv.m_n1PktType ) {
                    case CSPacket.PACKET_TYPE_REQ:
                        switch ( pktRecv.m_n1Cmd ) {
                            case CSPacket.CMD_CCNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_CCNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nContactsCount = CSContacts.getContactsCount();

                                CSPacket.CcntRspData stData = new CSPacket.CcntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_n2ContactsCount1 = (short)(nContactsCount & 0x0000ffff);
                                stData.m_n1ContactsCount2 = (byte)((nContactsCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_n1ContactsCount2);
                                byteBuffer.putShort(stData.m_n2ContactsCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending CCNT");
                                break;
                            }

                            case CSPacket.CMD_CGDT:
                            {
                                String szTempFile = CSContacts.doBackup(m_activity);

                                File file = new File(szTempFile);
                                FileInputStream istream = new FileInputStream(file);
                                if ( file.exists() ) {
                                    int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.CgdtRspData.MIN_DATA_SIZE;
                                    int nCurPacketNo = 1;
                                    int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                    while ( nCurPacketNo <= nTotalPacketCount ) {
                                        pktSend = new CSPacket();

                                        // build header
                                        pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                        pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                        pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                        pktSend.m_n1Cmd = CSPacket.CMD_CGDT;
                                        pktSend.m_n4SeqNum = 0; // see later
                                        pktSend.m_n4Reserved1 = 0;
                                        pktSend.m_n2Reserved2 = 0;

                                        CSPacket.CgdtRspData stData = new CSPacket.CgdtRspData();
                                        stData.m_n1RetCode = CSPacket.CgdtRspData.RET_CODE_SUCCESS;
                                        stData.m_n1DataType = CSPacket.CgdtRspData.DATA_TYPE_VCF;
                                        stData.m_n2Reserved = 0;
                                        stData.m_n4CurPacketNo = nCurPacketNo;
                                        stData.m_n4TotalPacketCount = nTotalPacketCount;

                                        int nAvailable = istream.available();
                                        if ( nAvailable > 0 ) {
                                            stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                            istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                        } else {
                                            break;
                                        }

                                        pktSend.m_n2DataLen = (short)stData.getSize();
                                        pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                        ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                        byteBuffer.put(stData.m_n1RetCode);
                                        byteBuffer.put(stData.m_n1DataType);
                                        byteBuffer.putShort(stData.m_n2Reserved);
                                        byteBuffer.putInt(stData.m_n4CurPacketNo);
                                        byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                        byteBuffer.put(stData.m_data);

                                        // checksum
                                        pktSend.checksum();

                                        CSSessionWriter.g_writeQueue.put(pktSend);

                                        nCurPacketNo ++;
                                    }
                                } else {
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CGDT;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    CSPacket.CgdtRspData stData = new CSPacket.CgdtRspData();
                                    stData.m_n1RetCode = CSPacket.CgdtRspData.RET_CODE_FAILED;
                                    stData.m_n1DataType = CSPacket.CgdtRspData.DATA_TYPE_VCF;
                                    stData.m_n2Reserved = 0;
                                    stData.m_n4CurPacketNo = 0;
                                    stData.m_n4TotalPacketCount = 0;
                                    stData.m_data = null;

                                    pktSend.m_n2DataLen = (short)stData.getSize();
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1DataType);
                                    byteBuffer.putShort(stData.m_n2Reserved);
                                    byteBuffer.putInt(stData.m_n4CurPacketNo);
                                    byteBuffer.putInt(stData.m_n4TotalPacketCount);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }
                                Log.d("XXX", "Sending CGDT");
                                break;
                            }

                            case CSPacket.CMD_CPDT:
                            {
                                // extract packet data
                                CSPacket.CpdtReqData stData = new CSPacket.CpdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n1Reserved1 = byteBuffer.get();
                                stData.m_n1DataType = byteBuffer.get();
                                stData.m_n2Reserved2 = byteBuffer.getShort();
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.CpdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSContacts.getFilePathForRestore());
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.close();
                                        out = null;
                                    }

                                    CSContacts.doRestore();

                                    tmpfile = null;
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_CPDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.CpdtRspData stData2 = new CSPacket.CpdtRspData();
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.CpdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_SCNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_SCNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nSmsCount = CSSMS.getSmsCount();

                                CSPacket.ScntRspData stData = new CSPacket.ScntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_nSmsCount1 = (short)(nSmsCount & 0x0000ffff);
                                stData.m_nSmsCount2 = (byte)((nSmsCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_nSmsCount2);
                                byteBuffer.putShort(stData.m_nSmsCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending SCNT");
                                break;
                            }

                            case CSPacket.CMD_SGDT:
                            {
                                String szTempFile = CSSMS.doBackup();

                                if ( szTempFile == null ) {
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_SGDT;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    CSPacket.SgdtRspData stData = new CSPacket.SgdtRspData();
                                    stData.m_n1RetCode = CSPacket.SgdtRspData.RET_CODE_FAILED;
                                    stData.m_n1DataType = CSPacket.SgdtRspData.DATA_TYPE_XML;
                                    stData.m_n2Reserved = 0;
                                    stData.m_n4CurPacketNo = 0;
                                    stData.m_n4TotalPacketCount = 0;
                                    stData.m_data = null;

                                    pktSend.m_n2DataLen = (short)stData.getSize();
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1DataType);
                                    byteBuffer.putShort(stData.m_n2Reserved);
                                    byteBuffer.putInt(stData.m_n4CurPacketNo);
                                    byteBuffer.putInt(stData.m_n4TotalPacketCount);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                } else {
                                    File file = new File(szTempFile);
                                    FileInputStream istream = new FileInputStream(file);
                                    if ( file.exists() ) {
                                        int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.SgdtRspData.MIN_DATA_SIZE;
                                        int nCurPacketNo = 1;
                                        int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                        while ( nCurPacketNo <= nTotalPacketCount ) {
                                            pktSend = new CSPacket();

                                            // build header
                                            pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                            pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                            pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                            pktSend.m_n1Cmd = CSPacket.CMD_SGDT;
                                            pktSend.m_n4SeqNum = 0; // see later
                                            pktSend.m_n4Reserved1 = 0;
                                            pktSend.m_n2Reserved2 = 0;

                                            CSPacket.SgdtRspData stData = new CSPacket.SgdtRspData();
                                            stData.m_n1RetCode = CSPacket.SgdtRspData.RET_CODE_SUCCESS;
                                            stData.m_n1DataType = CSPacket.SgdtRspData.DATA_TYPE_XML;
                                            stData.m_n2Reserved = 0;
                                            stData.m_n4CurPacketNo = nCurPacketNo;
                                            stData.m_n4TotalPacketCount = nTotalPacketCount;

                                            int nAvailable = istream.available();
                                            if ( nAvailable > 0 ) {
                                                stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                                istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                            } else {
                                                break;
                                            }

                                            pktSend.m_n2DataLen = (short)stData.getSize();
                                            pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                            ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                            byteBuffer.put(stData.m_n1RetCode);
                                            byteBuffer.put(stData.m_n1DataType);
                                            byteBuffer.putShort(stData.m_n2Reserved);
                                            byteBuffer.putInt(stData.m_n4CurPacketNo);
                                            byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                            byteBuffer.put(stData.m_data);

                                            // checksum
                                            pktSend.checksum();

                                            CSSessionWriter.g_writeQueue.put(pktSend);

                                            nCurPacketNo ++;
                                        }
                                    }
                                }

                                Log.d("XXX", "Sending SGDT");
                                break;
                            }

                            case CSPacket.CMD_SPDT:
                            {
                                // extract packet data
                                CSPacket.SpdtReqData stData = new CSPacket.SpdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n1Reserved1 = byteBuffer.get();
                                stData.m_n1DataType = byteBuffer.get();
                                stData.m_n2Reserved2 = byteBuffer.getShort();
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.SpdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSSMS.getFilePathForRestore());
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.close();
                                        out = null;
                                    }

                                    tmpfile = null;

                                    CSSMS.doRestore();
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_SPDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.SpdtRspData stData2 = new CSPacket.SpdtRspData();
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.SpdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_LCNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_LCNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nCallLogsCount = CSCallLogs.getCallLogsCount();

                                CSPacket.LcntRspData stData = new CSPacket.LcntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_nCallLogsCount1 = (short)(nCallLogsCount & 0x0000ffff);
                                stData.m_nCallLogsCount2 = (byte)((nCallLogsCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_nCallLogsCount2);
                                byteBuffer.putShort(stData.m_nCallLogsCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending LCNT");
                                break;
                            }

                            case CSPacket.CMD_LGDT:
                            {
                                String szTempFile = CSCallLogs.doBackup();

                                if ( szTempFile == null ) {
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_LGDT;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    CSPacket.LgdtRspData stData = new CSPacket.LgdtRspData();
                                    stData.m_n1RetCode = CSPacket.LgdtRspData.RET_CODE_FAILED;
                                    stData.m_n1DataType = CSPacket.LgdtRspData.DATA_TYPE_XML;
                                    stData.m_n2Reserved = 0;
                                    stData.m_n4CurPacketNo = 0;
                                    stData.m_n4TotalPacketCount = 0;
                                    stData.m_data = null;

                                    pktSend.m_n2DataLen = (short)stData.getSize();
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1DataType);
                                    byteBuffer.putShort(stData.m_n2Reserved);
                                    byteBuffer.putInt(stData.m_n4CurPacketNo);
                                    byteBuffer.putInt(stData.m_n4TotalPacketCount);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                } else {
                                    File file = new File(szTempFile);
                                    FileInputStream istream = new FileInputStream(file);
                                    if ( file.exists() ) {
                                        int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.LgdtRspData.MIN_DATA_SIZE;
                                        int nCurPacketNo = 1;
                                        int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                        while ( nCurPacketNo <= nTotalPacketCount ) {
                                            pktSend = new CSPacket();

                                            // build header
                                            pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                            pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                            pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                            pktSend.m_n1Cmd = CSPacket.CMD_LGDT;
                                            pktSend.m_n4SeqNum = 0; // see later
                                            pktSend.m_n4Reserved1 = 0;
                                            pktSend.m_n2Reserved2 = 0;

                                            CSPacket.LgdtRspData stData = new CSPacket.LgdtRspData();
                                            stData.m_n1RetCode = CSPacket.LgdtRspData.RET_CODE_SUCCESS;
                                            stData.m_n1DataType = CSPacket.LgdtRspData.DATA_TYPE_XML;
                                            stData.m_n2Reserved = 0;
                                            stData.m_n4CurPacketNo = nCurPacketNo;
                                            stData.m_n4TotalPacketCount = nTotalPacketCount;

                                            int nAvailable = istream.available();
                                            if ( nAvailable > 0 ) {
                                                stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                                istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                            } else {
                                                break;
                                            }

                                            pktSend.m_n2DataLen = (short)stData.getSize();
                                            pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                            ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                            byteBuffer.put(stData.m_n1RetCode);
                                            byteBuffer.put(stData.m_n1DataType);
                                            byteBuffer.putShort(stData.m_n2Reserved);
                                            byteBuffer.putInt(stData.m_n4CurPacketNo);
                                            byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                            byteBuffer.put(stData.m_data);

                                            // checksum
                                            pktSend.checksum();

                                            CSSessionWriter.g_writeQueue.put(pktSend);

                                            nCurPacketNo ++;
                                        }
                                    }
                                }

                                Log.d("XXX", "Sending LGDT");
                                break;
                            }

                            case CSPacket.CMD_LPDT:
                            {
                                // extract packet data
                                CSPacket.LpdtReqData stData = new CSPacket.LpdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n1Reserved1 = byteBuffer.get();
                                stData.m_n1DataType = byteBuffer.get();
                                stData.m_n2Reserved2 = byteBuffer.getShort();
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.LpdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSCallLogs.getFilePathForRestore());
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.close();
                                        out = null;
                                    }

                                    tmpfile = null;

                                    CSCallLogs.doRestore();
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_LPDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.LpdtRspData stData2 = new CSPacket.LpdtRspData();
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.LpdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_PCNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_PCNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nPhotosCount = CSPhotos.getPhotosCount();

                                CSPacket.PcntRspData stData = new CSPacket.PcntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_nPhotosCount1 = (short)(nPhotosCount & 0x0000ffff);
                                stData.m_nPhotosCount2 = (byte)((nPhotosCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_nPhotosCount2);
                                byteBuffer.putShort(stData.m_nPhotosCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending PCNT");
                                break;
                            }

                            case CSPacket.CMD_PGDT:
                            {
                                ArrayList<CSPhotos.STPhotoInfo> photoInfos = CSPhotos.getPhotoInfos();

                                if ( photoInfos == null ) {
                                    break;
                                }

                                int nPhotoCount = photoInfos.size();

                                for ( int i=0; i<nPhotoCount; i++ ) {
                                    CSPhotos.STPhotoInfo photoInfo = photoInfos.get(i);

                                    File file = new File(photoInfo.szPath);
                                    FileInputStream istream = new FileInputStream(file);
                                    if ( file.exists() ) {
                                        int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.PgdtRspData.MIN_DATA_SIZE;
                                        int nCurPacketNo = 1;
                                        int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                        while ( nCurPacketNo <= nTotalPacketCount ) {
                                            pktSend = new CSPacket();

                                            // build header
                                            pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                            pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                            pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                            pktSend.m_n1Cmd = CSPacket.CMD_PGDT;
                                            pktSend.m_n4SeqNum = 0; // see later
                                            pktSend.m_n4Reserved1 = 0;
                                            pktSend.m_n2Reserved2 = 0;

                                            CSPacket.PgdtRspData stData = new CSPacket.PgdtRspData();
                                            stData.m_n1RetCode = CSPacket.PgdtRspData.RET_CODE_SUCCESS;
                                            stData.m_n1Reserved1 = 0;
                                            stData.m_n2Reserved2 = 0;
                                            stData.m_n4CurFileNo = i+1;
                                            stData.m_n4TotalFileCount = nPhotoCount;
                                            copyBytes(stData.m_szCategory, photoInfo.szCategory.getBytes("UTF-8"));
                                            copyBytes(stData.m_szFileName, photoInfo.szName.getBytes("UTF-8"));
                                            stData.m_n4CurPacketNo = nCurPacketNo;
                                            stData.m_n4TotalPacketCount = nTotalPacketCount;

                                            int nAvailable = istream.available();
                                            if ( nAvailable > 0 ) {
                                                stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                                istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                            } else {
                                                break;
                                            }

                                            pktSend.m_n2DataLen = (short)stData.getSize();
                                            pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                            ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                            byteBuffer.put(stData.m_n1RetCode);
                                            byteBuffer.put(stData.m_n1Reserved1);
                                            byteBuffer.putShort(stData.m_n2Reserved2);
                                            byteBuffer.putInt(stData.m_n4CurFileNo);
                                            byteBuffer.putInt(stData.m_n4TotalFileCount);
                                            byteBuffer.put(stData.m_szCategory);
                                            byteBuffer.put(stData.m_szFileName);
                                            byteBuffer.putInt(stData.m_n4CurPacketNo);
                                            byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                            byteBuffer.put(stData.m_data);

                                            // checksum
                                            pktSend.checksum();

                                            CSSessionWriter.g_writeQueue.put(pktSend);

                                            nCurPacketNo ++;
                                        }
                                    } // if file exists
                                } // end of 'for'
                                break;
                            }

                            case CSPacket.CMD_PPDT:
                            {
                                // extract packet data
                                CSPacket.PpdtReqData stData = new CSPacket.PpdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n4CurFileNo = byteBuffer.getInt();
                                stData.m_n4TotalFileCount = byteBuffer.getInt();
                                byteBuffer.get(stData.m_szCategory);
                                byteBuffer.get(stData.m_szFileName);
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.PpdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                String szAlbum = Utils.getStringFromByteArray(stData.m_szCategory, "UTF-8");
                                String szFileName = Utils.getStringFromByteArray(stData.m_szFileName, "UTF-8");
                                if ( szAlbum==null || szFileName==null ) {
                                    break;
                                }

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSPhotos.getFilePathForRestore(szAlbum, szFileName));
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.close();
                                        out = null;
                                    }

                                    m_activity.getBaseContext().sendBroadcast(new Intent(Intent.ACTION_MEDIA_SCANNER_SCAN_FILE, Uri.fromFile(tmpfile)));

                                    tmpfile = null;
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_PPDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.PpdtRspData stData2 = new CSPacket.PpdtRspData();
                                stData2.m_n4CurFileNo = stData.m_n4CurFileNo;
                                stData2.m_n4TotalFileCount = stData.m_n4TotalFileCount;
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.PpdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurFileNo);
                                byteBuffer2.putInt(stData2.m_n4TotalFileCount);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_MCNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_MCNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nMusicCount = CSMusic.getMusicCount();

                                CSPacket.McntRspData stData = new CSPacket.McntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_nMusicCount1 = (short)(nMusicCount & 0x0000ffff);
                                stData.m_nMusicCount2 = (byte)((nMusicCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_nMusicCount2);
                                byteBuffer.putShort(stData.m_nMusicCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending MCNT");
                                break;
                            }

                            case CSPacket.CMD_MGDT:
                            {
                                ArrayList<CSMusic.STMusicInfo> musicInfos = CSMusic.getMusicInfos();

                                if ( musicInfos == null ) {
                                    break;
                                }

                                int nMusicCount = musicInfos.size();

                                for ( int i=0; i<nMusicCount; i++ ) {
                                    CSMusic.STMusicInfo musicInfo = musicInfos.get(i);

                                    File file = new File(musicInfo.szPath);
                                    FileInputStream istream = new FileInputStream(file);
                                    if ( file.exists() ) {
                                        int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.MgdtRspData.MIN_DATA_SIZE;
                                        int nCurPacketNo = 1;
                                        int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                        while ( nCurPacketNo <= nTotalPacketCount ) {
                                            pktSend = new CSPacket();

                                            // build header
                                            pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                            pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                            pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                            pktSend.m_n1Cmd = CSPacket.CMD_MGDT;
                                            pktSend.m_n4SeqNum = 0; // see later
                                            pktSend.m_n4Reserved1 = 0;
                                            pktSend.m_n2Reserved2 = 0;

                                            CSPacket.MgdtRspData stData = new CSPacket.MgdtRspData();
                                            stData.m_n1RetCode = CSPacket.MgdtRspData.RET_CODE_SUCCESS;
                                            stData.m_n1Type = (byte)(musicInfo.nType & 0x00ff);
                                            stData.m_n2Reserved = 0;
                                            stData.m_n4CurFileNo = i+1;
                                            stData.m_n4TotalFileCount = nMusicCount;
                                            copyBytes(stData.m_szAlbum, musicInfo.szAlbum.getBytes("UTF-8"));
                                            copyBytes(stData.m_szFileName, musicInfo.szName.getBytes("UTF-8"));
                                            stData.m_n4CurPacketNo = nCurPacketNo;
                                            stData.m_n4TotalPacketCount = nTotalPacketCount;

                                            int nAvailable = istream.available();
                                            if ( nAvailable > 0 ) {
                                                stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                                istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                            } else {
                                                break;
                                            }

                                            pktSend.m_n2DataLen = (short)stData.getSize();
                                            pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                            ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                            byteBuffer.put(stData.m_n1RetCode);
                                            byteBuffer.put(stData.m_n1Type);
                                            byteBuffer.putShort(stData.m_n2Reserved);
                                            byteBuffer.putInt(stData.m_n4CurFileNo);
                                            byteBuffer.putInt(stData.m_n4TotalFileCount);
                                            byteBuffer.put(stData.m_szAlbum);
                                            byteBuffer.put(stData.m_szFileName);
                                            byteBuffer.putInt(stData.m_n4CurPacketNo);
                                            byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                            byteBuffer.put(stData.m_data);

                                            // checksum
                                            pktSend.checksum();

                                            CSSessionWriter.g_writeQueue.put(pktSend);

                                            nCurPacketNo ++;
                                        }
                                    } // if file exists
                                } // end of 'for'
                                break;
                            }

                            case CSPacket.CMD_MPDT:
                            {
                                // extract packet data
                                CSPacket.MpdtReqData stData = new CSPacket.MpdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n1Reserved1 = byteBuffer.get();
                                stData.m_n1Type = byteBuffer.get();
                                stData.m_n2Reserved2 = byteBuffer.getShort();
                                stData.m_n4CurFileNo = byteBuffer.getInt();
                                stData.m_n4TotalFileCount = byteBuffer.getInt();
                                byteBuffer.get(stData.m_szAlbum);
                                byteBuffer.get(stData.m_szFileName);
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.MpdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                Log.d("XXX", String.format("MPDT %d/%d %d/%d", stData.m_n4CurFileNo,
                                        stData.m_n4TotalFileCount, stData.m_n4CurPacketNo, stData.m_n4TotalPacketCount));

                                String szAlbum = Utils.getStringFromByteArray(stData.m_szAlbum, "UTF-8");
                                String szFileName = Utils.getStringFromByteArray(stData.m_szFileName, "UTF-8");
                                if ( szAlbum==null || szFileName==null ) {
                                    break;
                                }

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSMusic.getFilePathForRestore(stData.m_n1Type, szAlbum, szFileName));
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.flush();
                                        out.close();
                                        out = null;
                                    }

                                    m_activity.getBaseContext().sendBroadcast(new Intent(Intent.ACTION_MEDIA_SCANNER_SCAN_FILE, Uri.fromFile(tmpfile)));

                                    tmpfile = null;
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_MPDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.MpdtRspData stData2 = new CSPacket.MpdtRspData();
                                stData2.m_n4CurFileNo = stData.m_n4CurFileNo;
                                stData2.m_n4TotalFileCount = stData.m_n4TotalFileCount;
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.MpdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurFileNo);
                                byteBuffer2.putInt(stData2.m_n4TotalFileCount);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_VCNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_VCNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nVideosCount = CSVideos.getVideosCount();

                                CSPacket.VcntRspData stData = new CSPacket.VcntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_nVideosCount1 = (short)(nVideosCount & 0x0000ffff);
                                stData.m_nVideosCount2 = (byte)((nVideosCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_nVideosCount2);
                                byteBuffer.putShort(stData.m_nVideosCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending VCNT");
                                break;
                            }

                            case CSPacket.CMD_VGDT:
                            {
                                ArrayList<CSVideos.STVideoInfo> videoInfos = CSVideos.getVideoInfos();

                                if ( videoInfos == null ) {
                                    break;
                                }

                                int nVideoCount = videoInfos.size();

                                for ( int i=0; i<nVideoCount; i++ ) {
                                    CSVideos.STVideoInfo videoInfo = videoInfos.get(i);

                                    File file = new File(videoInfo.szPath);
                                    FileInputStream istream = new FileInputStream(file);
                                    if ( file.exists() ) {
                                        int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.VgdtRspData.MIN_DATA_SIZE;
                                        int nCurPacketNo = 1;
                                        int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                        while ( nCurPacketNo <= nTotalPacketCount ) {
                                            pktSend = new CSPacket();

                                            // build header
                                            pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                            pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                            pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                            pktSend.m_n1Cmd = CSPacket.CMD_VGDT;
                                            pktSend.m_n4SeqNum = 0; // see later
                                            pktSend.m_n4Reserved1 = 0;
                                            pktSend.m_n2Reserved2 = 0;

                                            CSPacket.VgdtRspData stData = new CSPacket.VgdtRspData();
                                            stData.m_n1RetCode = CSPacket.VgdtRspData.RET_CODE_SUCCESS;
                                            stData.m_n1Reserved1 = 0;
                                            stData.m_n2Reserved2 = 0;
                                            stData.m_n4CurFileNo = i+1;
                                            stData.m_n4TotalFileCount = nVideoCount;
                                            copyBytes(stData.m_szAlbum, videoInfo.szAlbum.getBytes("UTF-8"));
                                            copyBytes(stData.m_szFileName, videoInfo.szName.getBytes("UTF-8"));
                                            stData.m_n4CurPacketNo = nCurPacketNo;
                                            stData.m_n4TotalPacketCount = nTotalPacketCount;

                                            int nAvailable = istream.available();
                                            if ( nAvailable > 0 ) {
                                                stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                                istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                            } else {
                                                break;
                                            }

                                            pktSend.m_n2DataLen = (short)stData.getSize();
                                            pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                            ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                            byteBuffer.put(stData.m_n1RetCode);
                                            byteBuffer.put(stData.m_n1Reserved1);
                                            byteBuffer.putShort(stData.m_n2Reserved2);
                                            byteBuffer.putInt(stData.m_n4CurFileNo);
                                            byteBuffer.putInt(stData.m_n4TotalFileCount);
                                            byteBuffer.put(stData.m_szAlbum);
                                            byteBuffer.put(stData.m_szFileName);
                                            byteBuffer.putInt(stData.m_n4CurPacketNo);
                                            byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                            byteBuffer.put(stData.m_data);

                                            // checksum
                                            pktSend.checksum();

                                            CSSessionWriter.g_writeQueue.put(pktSend);

                                            nCurPacketNo ++;
                                        }
                                    } // if file exists
                                } // end of 'for'
                                break;
                            }

                            case CSPacket.CMD_VPDT:
                            {
                                // extract packet data
                                CSPacket.VpdtReqData stData = new CSPacket.VpdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n4CurFileNo = byteBuffer.getInt();
                                stData.m_n4TotalFileCount = byteBuffer.getInt();
                                byteBuffer.get(stData.m_szAlbum);
                                byteBuffer.get(stData.m_szFileName);
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.VpdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                String szAlbum = Utils.getStringFromByteArray(stData.m_szAlbum, "UTF-8");
                                String szFileName = Utils.getStringFromByteArray(stData.m_szFileName, "UTF-8");
                                if ( szAlbum==null || szFileName==null ) {
                                    break;
                                }

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSVideos.getFilePathForRestore(szAlbum, szFileName));
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.close();
                                        out = null;
                                    }

                                    m_activity.getBaseContext().sendBroadcast(new Intent(Intent.ACTION_MEDIA_SCANNER_SCAN_FILE, Uri.fromFile(tmpfile)));

                                    tmpfile = null;
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_VPDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.VpdtRspData stData2 = new CSPacket.VpdtRspData();
                                stData2.m_n4CurFileNo = stData.m_n4CurFileNo;
                                stData2.m_n4TotalFileCount = stData.m_n4TotalFileCount;
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.VpdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurFileNo);
                                byteBuffer2.putInt(stData2.m_n4TotalFileCount);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                Log.d("XXX", String.format("Sending VPDT %d/%d", stData2.m_n4CurPacketNo,
                                        stData2.m_n4TotalPacketCount));

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_ACNT:
                            {
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_ACNT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                // build data
                                int nAppsCount = CSApps.getAppsCount();

                                CSPacket.AcntRspData stData = new CSPacket.AcntRspData();
                                stData.m_n1RetCode = 0;
                                stData.m_nAppsCount1 = (short)(nAppsCount & 0x0000ffff);
                                stData.m_nAppsCount2 = (byte)((nAppsCount>>16) & 0x000000ff);

                                pktSend.m_n2DataLen = (short)stData.getSize();
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer.put(stData.m_n1RetCode);
                                byteBuffer.put(stData.m_nAppsCount2);
                                byteBuffer.putShort(stData.m_nAppsCount1);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                Log.d("XXX", "Sending ACNT");
                                break;
                            }

                            case CSPacket.CMD_AGDT:
                                ArrayList<CSApps.STAppInfo> appInfos = CSApps.getAppInfos();

                                if ( appInfos == null ) {
                                    break;
                                }

                                int nAppCount = appInfos.size();

                                for ( int i=0; i<nAppCount; i++ ) {
                                    CSApps.STAppInfo appInfo = appInfos.get(i);

                                    File file = new File(appInfo.szPath);
                                    FileInputStream istream = new FileInputStream(file);
                                    if ( file.exists() ) {
                                        int nDataSegSize = CSPacket.PACKET_SIZE_MAX-CSPacket.HEADER_SIZE- CSPacket.AgdtRspData.MIN_DATA_SIZE;
                                        int nCurPacketNo = 1;
                                        int nTotalPacketCount = (int)Math.ceil((double)file.length()/nDataSegSize);

                                        while ( nCurPacketNo <= nTotalPacketCount ) {
                                            pktSend = new CSPacket();

                                            // build header
                                            pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                            pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                            pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                            pktSend.m_n1Cmd = CSPacket.CMD_AGDT;
                                            pktSend.m_n4SeqNum = 0; // see later
                                            pktSend.m_n4Reserved1 = 0;
                                            pktSend.m_n2Reserved2 = 0;

                                            CSPacket.AgdtRspData stData = new CSPacket.AgdtRspData();
                                            stData.m_n1RetCode = CSPacket.AgdtRspData.RET_CODE_SUCCESS;
                                            stData.m_n1Reserved1 = 0;
                                            stData.m_n2Reserved2 = 0;
                                            stData.m_n4CurFileNo = i+1;
                                            stData.m_n4TotalFileCount = nAppCount;
                                            copyBytes(stData.m_szFileName, appInfo.szName.getBytes("UTF-8"));
                                            stData.m_n4CurPacketNo = nCurPacketNo;
                                            stData.m_n4TotalPacketCount = nTotalPacketCount;

                                            int nAvailable = istream.available();
                                            if ( nAvailable > 0 ) {
                                                stData.m_data = new byte[(nAvailable>nDataSegSize)?nDataSegSize:nAvailable];
                                                istream.read(stData.m_data, 0, (nAvailable>nDataSegSize)?nDataSegSize:nAvailable);
                                            } else {
                                                break;
                                            }

                                            pktSend.m_n2DataLen = (short)stData.getSize();
                                            pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                            ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                            byteBuffer.put(stData.m_n1RetCode);
                                            byteBuffer.put(stData.m_n1Reserved1);
                                            byteBuffer.putShort(stData.m_n2Reserved2);
                                            byteBuffer.putInt(stData.m_n4CurFileNo);
                                            byteBuffer.putInt(stData.m_n4TotalFileCount);
                                            byteBuffer.put(stData.m_szFileName);
                                            byteBuffer.putInt(stData.m_n4CurPacketNo);
                                            byteBuffer.putInt(stData.m_n4TotalPacketCount);
                                            byteBuffer.put(stData.m_data);

                                            // checksum
                                            pktSend.checksum();

                                            CSSessionWriter.g_writeQueue.put(pktSend);

                                            nCurPacketNo ++;
                                        }
                                    } // if file exists
                                } // end of 'for'
                                break;

                            case CSPacket.CMD_APDT:
                            {
                                // extract packet data
                                CSPacket.ApdtReqData stData = new CSPacket.ApdtReqData();
                                ByteBuffer byteBuffer = ByteBuffer.wrap(pktRecv.m_data);

                                stData.m_n4CurFileNo = byteBuffer.getInt();
                                stData.m_n4TotalFileCount = byteBuffer.getInt();
                                byteBuffer.get(stData.m_szFileName);
                                stData.m_n4CurPacketNo = byteBuffer.getInt();
                                stData.m_n4TotalPacketCount = byteBuffer.getInt();
                                stData.m_data = new byte[pktRecv.m_n2DataLen-CSPacket.ApdtReqData.MIN_DATA_SIZE];
                                byteBuffer.get(stData.m_data);

                                String szFileName = Utils.getStringFromByteArray(stData.m_szFileName, "UTF-8");
                                if ( szFileName == null ) {
                                    break;
                                }

                                // assemble data and write it into the file
                                if ( stData.m_n4CurPacketNo == 1 ) {
                                    tmpfile = new File(CSApps.getFilePathForRestore(szFileName));
                                    out = new BufferedOutputStream(new FileOutputStream(tmpfile));
                                }

                                if ( out != null ) {
                                    out.write(stData.m_data);
                                }

                                if ( stData.m_n4CurPacketNo == stData.m_n4TotalPacketCount ) {
                                    if ( out != null ) {
                                        out.close();
                                        out = null;
                                    }

                                    tmpfile = null;

                                    if ( stData.m_n4CurFileNo == stData.m_n4TotalFileCount ) {
                                        CSApps.doRestore();
                                    }
                                }

                                // --- notify to the pc part ---
                                pktSend = new CSPacket();

                                // build header
                                pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                pktSend.m_n1Cmd = CSPacket.CMD_APDT;
                                pktSend.m_n4SeqNum = 0; // see later
                                pktSend.m_n4Reserved1 = 0;
                                pktSend.m_n2Reserved2 = 0;

                                CSPacket.ApdtRspData stData2 = new CSPacket.ApdtRspData();
                                stData2.m_n4CurFileNo = stData.m_n4CurFileNo;
                                stData2.m_n4TotalFileCount = stData.m_n4TotalFileCount;
                                stData2.m_n4CurPacketNo = stData.m_n4CurPacketNo;
                                stData2.m_n4TotalPacketCount = stData.m_n4TotalPacketCount;

                                pktSend.m_n2DataLen = (short)CSPacket.ApdtRspData.MIN_DATA_SIZE;
                                pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                ByteBuffer byteBuffer2 = ByteBuffer.wrap(pktSend.m_data);
                                byteBuffer2.putInt(stData2.m_n4CurFileNo);
                                byteBuffer2.putInt(stData2.m_n4TotalFileCount);
                                byteBuffer2.putInt(stData2.m_n4CurPacketNo);
                                byteBuffer2.putInt(stData2.m_n4TotalPacketCount);

                                // checksum
                                pktSend.checksum();

                                CSSessionWriter.g_writeQueue.put(pktSend);
                                break;
                            }

                            case CSPacket.CMD_CLRD:
                            {
                                // ----------------- erase app data -----------------
                                ArrayList<String> packageNames = CSApps.getPackageNames();
                                int nAppsCount = packageNames.size();

                                for ( int i=0; i<nAppsCount; i++ ) {
                                    String packageName = packageNames.get(i);
                                    if (!packageName.equals("com.damy.android.chuanshuagent"))
                                    {
                                        CSApps.erasePackageData(packageName);
                                        CSApps.uninstallPackage(packageName);
                                        //Intent intent = new Intent(Intent.ACTION_DELETE);
                                        //intent.setData(Uri.parse(packageName));
                                        //startActivity(intent);
                                        //sleep(100, 0);
                                    }

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_APPS;
                                    stData.m_n1Progress = (byte)((i+1)*100.0/(nAppsCount));
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }

                                // ----------------- erase music and videos ------------------
                                ArrayList<CSMusic.STMusicInfo> musicInfos = CSMusic.getMusicInfos();
                                ArrayList<CSVideos.STVideoInfo> videoInfos = CSVideos.getVideoInfos();
                                int nMusicCount;
                                int nVideosCount;

                                if ( musicInfos==null ) {
                                    nMusicCount = 0;
                                } else {
                                    nMusicCount = musicInfos.size();
                                }

                                if ( videoInfos == null ) {
                                    nVideosCount = 0;
                                } else {
                                    nVideosCount = videoInfos.size();
                                }

                                for ( int i=0; i<nMusicCount; i++ ) {
                                    CSMusic.STMusicInfo musicInfo = musicInfos.get(i);

                                    File file = new File(musicInfo.szPath);
                                    file.delete();
                                    //sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_MUSIC_VIDEOS;
                                    stData.m_n1Progress = (byte)((i+1)*100.0/(nMusicCount+nVideosCount));
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }

                                for ( int i=0; i<nVideosCount; i++ ) {
                                    CSVideos.STVideoInfo videoInfo = videoInfos.get(i);

                                    File file = new File(videoInfo.szPath);
                                    file.delete();
                                    //sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_MUSIC_VIDEOS;
                                    stData.m_n1Progress = (byte)((nMusicCount+i+1)*100.0/(nMusicCount+nVideosCount));
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }


                                // -------------- erase photos -----------------
                                ArrayList<CSPhotos.STPhotoInfo> photoInfos = CSPhotos.getPhotoInfos();
                                int nPhotoCount;

                                if ( photoInfos == null ) {
                                    nPhotoCount = 0;
                                } else {
                                    nPhotoCount = photoInfos.size();
                                }

                                for ( int i=0; i<nPhotoCount; i++ ) {
                                    CSPhotos.STPhotoInfo photoInfo = photoInfos.get(i);

                                    File file = new File(photoInfo.szPath);
                                    file.delete();
                                    //sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_PHOTOS;
                                    stData.m_n1Progress = (byte)((i+1)*100.0/nPhotoCount);
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }



                                // -------------- erase private data and system settings ----------------
                                // erase contacts
                                {
                                    CSContacts.doErase();
                                    //sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_SYSTEM_DATA;
                                    stData.m_n1Progress = 33;
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }

                                // erase sms
                                {
                                    CSSMS.doErase();
                                    //sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_SYSTEM_DATA;
                                    stData.m_n1Progress = 66;
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }

                                // erase calllogs
                                {
                                    CSCallLogs.doErase();
                                    //sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_SYSTEM_DATA;
                                    stData.m_n1Progress = 100;
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }


                                // ---------------- permanently erase all data ------------------
                                {
                                    sleep(100, 0);

                                    // send packet
                                    pktSend = new CSPacket();

                                    // build header
                                    pktSend.m_n2SrcPort = pktRecv.m_n2DstPort;
                                    pktSend.m_n2DstPort = pktRecv.m_n2SrcPort;
                                    pktSend.m_n1PktType = CSPacket.PACKET_TYPE_RSP;
                                    pktSend.m_n1Cmd = CSPacket.CMD_CLRD;
                                    pktSend.m_n4SeqNum = 0; // see later
                                    pktSend.m_n4Reserved1 = 0;
                                    pktSend.m_n2Reserved2 = 0;

                                    // build data
                                    CSPacket.ClrdRspData stData = new CSPacket.ClrdRspData();
                                    stData.m_n1RetCode = 0;
                                    stData.m_n1EraseItem = CSPacket.ClrdRspData.ERASE_ITEM_OTHERS;
                                    stData.m_n1Progress = 100;
                                    stData.m_n1Reserved = 0;

                                    pktSend.m_n2DataLen = (short)CSPacket.ClrdRspData.MIN_DATA_SIZE;
                                    pktSend.m_data = new byte[pktSend.m_n2DataLen];
                                    ByteBuffer byteBuffer = ByteBuffer.wrap(pktSend.m_data);
                                    byteBuffer.put(stData.m_n1RetCode);
                                    byteBuffer.put(stData.m_n1EraseItem);
                                    byteBuffer.put(stData.m_n1Progress);
                                    byteBuffer.put(stData.m_n1Reserved);

                                    // checksum
                                    pktSend.checksum();

                                    CSSessionWriter.g_writeQueue.put(pktSend);
                                }
                                break;
                            }

                            default:
                                break;
                        }
                        break;

                    case CSPacket.PACKET_TYPE_RSP:
                        break;

                    case CSPacket.PACKET_TYPE_NTF:
                        switch ( pktRecv.m_n1Cmd ) {
                            case CSPacket.CMD_WDOG:
                                break;

                            default:
                                break;
                        }
                        break;
                }
            }
        } catch ( Exception e ) {
            e.printStackTrace();
            Log.d("XXX DataManagerThread", e.getMessage());
        }
    }
}
