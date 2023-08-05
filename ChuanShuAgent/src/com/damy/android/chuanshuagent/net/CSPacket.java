package com.damy.android.chuanshuagent.net;

import android.graphics.Bitmap;
import android.graphics.drawable.BitmapDrawable;
import android.os.Build;
import android.os.Environment;
import android.os.StatFs;
import android.provider.Settings;
import android.telephony.TelephonyManager;
import com.damy.android.chuanshuagent.datamanager.CSMusic;

import java.io.ByteArrayOutputStream;
import java.nio.ByteBuffer;
import java.util.ArrayList;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午2:41
 * To change this template use File | Settings | File Templates.
 */
public class CSPacket {
    public final static int PACKET_SIZE_MAX = 32768; //1500 bytes

    // packet type
    public final static byte PACKET_TYPE_REQ = 1;
    public final static byte PACKET_TYPE_RSP = 2;
    public final static byte PACKET_TYPE_NTF = 3;

    // command
    public final static byte CMD_INIT = 1;
    public final static byte CMD_WDOG = 2;
    public final static byte CMD_CCNT = 3;
    public final static byte CMD_CGDT = 4;
    public final static byte CMD_CPDT = 5;
    public final static byte CMD_LCNT = 6;
    public final static byte CMD_LGDT = 7;
    public final static byte CMD_LPDT = 8;
    public final static byte CMD_SCNT = 9;
    public final static byte CMD_SGDT = 10;
    public final static byte CMD_SPDT = 11;
    public final static byte CMD_PCNT = 12;
    public final static byte CMD_PGDT = 13;
    public final static byte CMD_PPDT = 14;
    public final static byte CMD_MCNT = 15;
    public final static byte CMD_MGDT = 16;
    public final static byte CMD_MPDT = 17;
    public final static byte CMD_VCNT = 18;
    public final static byte CMD_VGDT = 19;
    public final static byte CMD_VPDT = 20;
    public final static byte CMD_ACNT = 21;
    public final static byte CMD_AGDT = 22;
    public final static byte CMD_APDT = 23;
    public final static byte CMD_CLRD = 24;

    // header
    public short m_n2SrcPort = 0;
    public short m_n2DstPort = 0;
    public byte m_n1PktType = 0;
    public byte m_n1Cmd = 0;
    public short m_n2DataLen = 0;
    public int m_n4SeqNum = 0;
    public int m_n4Reserved1 = 0;
    public short m_n2Reserved2 = 0;
    public short m_n2Checksum = 0;
    public final static int HEADER_SIZE = 20; // bytes

    // data
    public byte[] m_data = null;

    public static CSPacket readFromByteArray(byte[] data, int datalen)
    {
        CSPacket newPacket = new CSPacket();

        if ( newPacket.fromByteArray(data, datalen) == false ) {
            return null;
        }

        return newPacket;
    }

    public boolean fromByteArray(byte[] data, int datalen)
    {
        if ( datalen < HEADER_SIZE ) {
            return false;
        }

        final ByteBuffer byteBuffer = ByteBuffer.wrap(data);

        try {
            m_n2SrcPort = byteBuffer.getShort();
            m_n2DstPort = byteBuffer.getShort();
            m_n1PktType = byteBuffer.get();
            m_n1Cmd = byteBuffer.get();
            m_n2DataLen = byteBuffer.getShort();
            m_n4SeqNum = byteBuffer.getInt();
            m_n4Reserved1 = byteBuffer.getInt();
            m_n2Reserved2 = byteBuffer.getShort();
            m_n2Checksum = byteBuffer.getShort();

            if ( datalen < HEADER_SIZE + m_n2DataLen ) {
                return false;
            }

            m_data = new byte[m_n2DataLen];
            for ( int i=0; i<m_n2DataLen; i++ ) {
                m_data[i] = byteBuffer.get();
            }

            if ( checksum() == false ) {
                return false;
            }
        } catch ( Exception e ) {
            e.printStackTrace();

            return false;
        }

        return true;
    }

    public byte[] toByteArray() {
        byte[] pktdata = new byte[HEADER_SIZE+m_n2DataLen];
        ByteBuffer byteBuffer = ByteBuffer.wrap(pktdata);

        byteBuffer.putShort(m_n2SrcPort);
        byteBuffer.putShort(m_n2DstPort);
        byteBuffer.put(m_n1PktType);
        byteBuffer.put(m_n1Cmd);
        byteBuffer.putShort(m_n2DataLen);
        byteBuffer.putInt(m_n4SeqNum);
        byteBuffer.putInt(m_n4Reserved1);
        byteBuffer.putShort(m_n2Reserved2);
        byteBuffer.putShort(m_n2Checksum);
        for ( int i=0; i<m_n2DataLen; i++ ) {
            byteBuffer.put(m_data[i]);
        }

        return pktdata;
    }

    public boolean checksum () {
        int n4CheckSum = 0;

        // header
        n4CheckSum += m_n2SrcPort;
        n4CheckSum += m_n2DstPort;
        n4CheckSum += (m_n1PktType<<8) + m_n1Cmd;
        n4CheckSum += m_n2DataLen;
        n4CheckSum += ((m_n4SeqNum>>16)&0xffff) + (m_n4SeqNum&0xffff);
        n4CheckSum += ((m_n4Reserved1>>16)&0xffff) + (m_n4Reserved1&0xffff);
        n4CheckSum += m_n2Reserved2;

        // data
        int nDataLen = m_n2DataLen;
        ByteBuffer byteBuffer = ByteBuffer.wrap(m_data);
        while ( nDataLen > 1 ) {
            n4CheckSum += byteBuffer.getShort();
            nDataLen -= 2;
        }

        if ( nDataLen > 0 ) {
            n4CheckSum += byteBuffer.get();
        }

        // shrink into 2 bytes
        while ( (n4CheckSum>>16) > 0 ) {
            n4CheckSum = (n4CheckSum>>16) + (n4CheckSum&0xffff);
        }

        // invert
        m_n2Checksum = (short)~n4CheckSum;

        return true;
    }

    public static class CcntRspData {
        public byte m_n1RetCode = 0;
        public byte m_n1ContactsCount2 = 0;
        public short m_n2ContactsCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class CgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public final static byte DATA_TYPE_VCF = 1;

        public byte m_n1RetCode = 0;
        public byte m_n1DataType = DATA_TYPE_VCF;
        public short m_n2Reserved = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 12;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class CpdtReqData {
        public final static byte DATA_TYPE_VCF = 1;

        public byte m_n1Reserved1 = 0;
        public byte m_n1DataType = DATA_TYPE_VCF;
        public short m_n2Reserved2 = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 12;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class CpdtRspData {
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 8;
    }

    public static class ScntRspData {
        public byte m_n1RetCode = 0;
        public byte m_nSmsCount2 = 0;
        public short m_nSmsCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class SgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public final static byte DATA_TYPE_XML = 1;

        public byte m_n1RetCode = RET_CODE_SUCCESS;
        public byte m_n1DataType = DATA_TYPE_XML;
        public short m_n2Reserved = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 12;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class SpdtReqData {
        public final static byte DATA_TYPE_XML = 1;

        public byte m_n1Reserved1 = 0;
        public byte m_n1DataType = DATA_TYPE_XML;
        public short m_n2Reserved2 = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 12;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class SpdtRspData {
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 8;
    }

    public static class LcntRspData {
        public byte m_n1RetCode = 0;
        public byte m_nCallLogsCount2 = 0;
        public short m_nCallLogsCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class LgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public final static byte DATA_TYPE_XML = 1;

        public byte m_n1RetCode = RET_CODE_SUCCESS;
        public byte m_n1DataType = DATA_TYPE_XML;
        public short m_n2Reserved = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 12;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class LpdtReqData {
        public final static byte DATA_TYPE_XML = 1;

        public byte m_n1Reserved1 = 0;
        public byte m_n1DataType = DATA_TYPE_XML;
        public short m_n2Reserved2 = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 12;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class LpdtRspData {
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 8;
    }

    public static class PcntRspData {
        public byte m_n1RetCode = 0;
        public byte m_nPhotosCount2 = 0;
        public short m_nPhotosCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class PgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public byte m_n1RetCode = RET_CODE_SUCCESS;
        public byte m_n1Reserved1 = 0;
        public short m_n2Reserved2 = 0;
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szCategory = new byte[32]; // 32 bytes
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 308;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class PpdtReqData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szCategory = new byte[32]; // 32 bytes
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 304;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class PpdtRspData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 16;
    }

    public static class McntRspData {
        public byte m_n1RetCode = 0;
        public byte m_nMusicCount2 = 0;
        public short m_nMusicCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class MgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public final static byte TYPE_ALARM = CSMusic.STMusicInfo.TYPE_ALARM;
        public final static byte TYPE_MUSIC = CSMusic.STMusicInfo.TYPE_MUSIC;
        public final static byte TYPE_NOTIFICATION = CSMusic.STMusicInfo.TYPE_NOTIFICATION;
        public final static byte TYPE_PODCAST = CSMusic.STMusicInfo.TYPE_PODCAST;
        public final static byte TYPE_RINGTONE = CSMusic.STMusicInfo.TYPE_RINGTONE;

        public byte m_n1RetCode = RET_CODE_SUCCESS;
        public byte m_n1Type = 0;
        public short m_n2Reserved = 0;
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szAlbum = new byte[32]; // 32 bytes
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 308;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class MpdtReqData {
        public final static byte TYPE_ALARM = CSMusic.STMusicInfo.TYPE_ALARM;
        public final static byte TYPE_MUSIC = CSMusic.STMusicInfo.TYPE_MUSIC;
        public final static byte TYPE_NOTIFICATION = CSMusic.STMusicInfo.TYPE_NOTIFICATION;
        public final static byte TYPE_PODCAST = CSMusic.STMusicInfo.TYPE_PODCAST;
        public final static byte TYPE_RINGTONE = CSMusic.STMusicInfo.TYPE_RINGTONE;

        public byte m_n1Reserved1 = 0;
        public byte m_n1Type = 0;
        public short m_n2Reserved2 = 0;
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szAlbum = new byte[32]; // 32 bytes
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 308;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class MpdtRspData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 16;
    }

    public static class VcntRspData {
        public byte m_n1RetCode = 0;
        public byte m_nVideosCount2 = 0;
        public short m_nVideosCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class VgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public byte m_n1RetCode = RET_CODE_SUCCESS;
        public byte m_n1Reserved1 = 0;
        public short m_n2Reserved2 = 0;
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szAlbum = new byte[32]; // 32 bytes
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 308;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class VpdtReqData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szAlbum = new byte[32]; // 32 bytes
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 304;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class VpdtRspData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 16;
    }

    public static class AcntRspData {
        public byte m_n1RetCode = 0;
        public byte m_nAppsCount2 = 0;
        public short m_nAppsCount1 = 0;

        public int getSize() {
            return 4;
        }
    }

    public static class AgdtRspData {
        public final static byte RET_CODE_SUCCESS = 0;
        public final static byte RET_CODE_FAILED = 1;

        public byte m_n1RetCode = RET_CODE_SUCCESS;
        public byte m_n1Reserved1 = 0;
        public short m_n2Reserved2 = 0;
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 276;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class ApdtReqData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public byte[] m_szFileName = new byte[256]; // 256 bytes
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;
        public byte[] m_data = null;

        public final static int MIN_DATA_SIZE = 272;
        public int getSize() {
            if ( m_data != null ) {
                return (MIN_DATA_SIZE+m_data.length);
            } else {
                return MIN_DATA_SIZE;
            }
        }
    }

    public static class ApdtRspData {
        public int m_n4CurFileNo = 0;
        public int m_n4TotalFileCount = 0;
        public int m_n4CurPacketNo = 0;
        public int m_n4TotalPacketCount = 0;

        public final static int MIN_DATA_SIZE = 16;
    }

    public static class ClrdRspData {
        public final static byte ERASE_ITEM_APPS = 1;
        public final static byte ERASE_ITEM_MUSIC_VIDEOS = 2;
        public final static byte ERASE_ITEM_PHOTOS = 3;
        public final static byte ERASE_ITEM_SYSTEM_DATA = 4;
        public final static byte ERASE_ITEM_OTHERS = 5;

        public byte m_n1RetCode = 0;
        public byte m_n1EraseItem = 0;
        public byte m_n1Progress = 0;
        public byte m_n1Reserved = 0;

        public final static int MIN_DATA_SIZE = 4;
    }
}
