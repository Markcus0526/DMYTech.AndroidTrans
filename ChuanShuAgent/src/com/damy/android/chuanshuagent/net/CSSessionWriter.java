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
public class CSSessionWriter extends Thread implements Runnable {
    Socket m_socket; // session socket
    boolean m_bRun = true; // the flag that indicates this thread is in running now.

    public static LinkedBlockingQueue<CSPacket> g_writeQueue = new LinkedBlockingQueue<CSPacket>(100);

    public CSSessionWriter(Socket i_acceptedSocket) {
        m_socket = i_acceptedSocket;
    }

    public void tryExitThread() {
        m_bRun = false;
    }

    @Override
    public void run() {
        super.run();

        DataOutputStream ostream = null;

        // get I/O stream handles
        try {
            ostream = new DataOutputStream(m_socket.getOutputStream());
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
                // send a packet
                if ( g_writeQueue.isEmpty() == false ) {
                    byte[] data = g_writeQueue.take().toByteArray();
                    ostream.write ( data );
                    ostream.flush();
                    Log.d("XXX", String.format("Sent %d", data.length));
                } else {
                    Thread.sleep(10); // milliseconds
                }
            } catch ( Exception e ) {
                Log.d("XXX", String.format("Exception: %s", e.getMessage()));
                m_bRun = false;
                break;
            }
        }

        // finalize
        try {
            ostream.close();
            m_socket.close();
        } catch ( Exception e ) {
            Log.d("XXX", String.format("Exception on close: %s", e.getMessage()));
        }
    }
}
