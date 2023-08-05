package com.damy.android.chuanshuagent.net;

import android.util.Log;

import java.io.*;
import java.net.Socket;
import java.nio.ByteBuffer;
import java.util.ArrayList;
import java.util.concurrent.BlockingQueue;
import java.util.concurrent.LinkedBlockingQueue;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午2:36
 * To change this template use File | Settings | File Templates.
 */
public class CSSessionReader extends Thread implements Runnable {
    Socket m_socket; // session socket
    boolean m_bRun = true; // the flag that indicates this thread is in running now.

    public static LinkedBlockingQueue<CSPacket> g_readQueue = new LinkedBlockingQueue<CSPacket>(100);

    ByteBuffer m_rcvBuffer;
    static final int RECV_BUFFER_SIZE = 409600;//51200;
    int m_rcvBufDataLen = 0;

    public CSSessionReader(Socket i_acceptedSocket) {
        m_socket = i_acceptedSocket;

        m_rcvBuffer = ByteBuffer.allocateDirect(RECV_BUFFER_SIZE);
    }

    public void tryExitThread() {
        m_bRun = false;
    }

    @Override
    public void run() {
        super.run();

        DataInputStream istream = null;
        int nBytesRead = 0;
        byte[] buf = new byte[CSPacket.PACKET_SIZE_MAX];

        // get I/O stream handles
        try {
            istream = new DataInputStream(m_socket.getInputStream());

        } catch ( IOException e ) {
            m_bRun = false;
        }

        // receiver/sender loop
        while ( m_bRun == true ) {
            if ( m_socket==null || m_socket.isClosed() ) {
                m_bRun = false;
                Log.d("XXX", "Socket has been closed.");
                break;
            }

            try {
                // clear the buffer
                for ( int i=0; i<buf.length; i++ ) {
                    buf[i] = 0;
                }

                // receive a packet
                try {
                    nBytesRead = istream.read(buf);
                    if ( nBytesRead > 0 ) {
                        m_rcvBuffer.put(buf, 0, nBytesRead);
                        m_rcvBufDataLen += nBytesRead;
                    }
                } catch ( IOException e ) {
                    Log.d("XXX", "Socket has been broken.");
                    m_bRun = false;
                }

                while ( m_rcvBufDataLen >= CSPacket.HEADER_SIZE ) {
                    CSPacket newPacket = CSPacket.readFromByteArray(m_rcvBuffer.array(), m_rcvBufDataLen);

                    if ( newPacket != null ) {
                        g_readQueue.put ( newPacket );

                        int nParsedBytes = CSPacket.HEADER_SIZE + newPacket.m_n2DataLen;
                        if ( nParsedBytes < 0 ) {
                            Log.d("XXX", "Before exception 1");
                        }
                        m_rcvBuffer.position(nParsedBytes);
                        m_rcvBuffer.compact(); // position becomes to 0
                        m_rcvBufDataLen -= nParsedBytes;
                        if ( m_rcvBufDataLen < 0 ) {
                            Log.d("XXX", "Before exception 2");
                        }
                        m_rcvBuffer.position(m_rcvBufDataLen);
                    } else {
                        break;
                        //m_rcvBuffer.clear();
                        //m_rcvBuffer.position(0);
                        //m_rcvBufDataLen = 0;
                    }
                }
            } catch ( Exception e ) {
                Log.d("XXX", String.format("Exception: %s", e.getMessage()));
                m_bRun = false;
                break;
            }
        }

        // finalize
        try {
            istream.close();
            m_socket.close();
        } catch ( Exception e ) {
            Log.d("XXX", String.format("Exception on close: %s", e.getMessage()));
        }
    }
}
