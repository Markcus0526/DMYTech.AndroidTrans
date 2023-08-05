package com.damy.android.chuanshuagent.net;

import java.net.ServerSocket;
import java.net.Socket;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午2:36
 * To change this template use File | Settings | File Templates.
 */
public class CSRequestReceiverThread extends Thread implements Runnable {
    // listen port
    public final static int LISTENING_PORT = 25047;

    CSSessionReader m_sessionReader = null;
    CSSessionWriter m_sessionWriter = null;

    public static interface OnAcceptListener {
        void onAccept();
    }
    OnAcceptListener m_onAcceptListener = null;

    private boolean m_bRun = true;
    ServerSocket m_socket = null;

    public void stopThread()
    {
        m_bRun = false;
    }

    @Override
    public void run() {
        super.run();

        try {
            m_socket = new ServerSocket(LISTENING_PORT);

            while ( m_bRun ) {
                Socket socketSession = m_socket.accept();

                CSSessionReader.g_readQueue.clear();
                CSSessionWriter.g_writeQueue.clear();

                if ( m_sessionReader != null ) {
                    m_sessionReader.tryExitThread();
                    try {
                        m_sessionReader.join(2000);
                    } catch ( InterruptedException e ) {
                        e.printStackTrace();
                    }
                }

                m_sessionReader = new CSSessionReader(socketSession);
                m_sessionReader.start();

                if ( m_sessionWriter != null ) {
                    m_sessionWriter.tryExitThread();
                    try {
                        m_sessionWriter.join(2000);
                    } catch ( InterruptedException e ) {
                        e.printStackTrace();
                    }
                }

                m_sessionWriter = new CSSessionWriter(socketSession);
                m_sessionWriter.start();

                if ( m_onAcceptListener != null ) {
                    m_onAcceptListener.onAccept();
                }
            }
        } catch ( Exception e ) {
            e.printStackTrace();
        }
    }

    public void setOnAcceptListener (OnAcceptListener i_onAcceptListener) {
        m_onAcceptListener = i_onAcceptListener;
    }
}
