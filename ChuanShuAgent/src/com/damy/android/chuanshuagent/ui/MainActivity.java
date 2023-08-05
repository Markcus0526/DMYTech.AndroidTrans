/*
 *											 Packet Structure
 *
 *			-------------------------------------------------------------------------------------------------
 *		   |	Packet Length (4 Bytes)	|	Packet Type (4 Bytes)	|			Packet Data(Variable)  		 |			
 *			-------------------------------------------------------------------------------------------------
 *
 *		  
 */

package com.damy.android.chuanshuagent.ui;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.net.Socket;
import java.util.Timer;
import java.util.TimerTask;
import java.util.concurrent.ArrayBlockingQueue;
import java.util.concurrent.ThreadPoolExecutor;
import java.util.concurrent.TimeUnit;

import android.content.Intent;
import android.media.AudioManager;
import android.media.MediaPlayer;
import android.os.Bundle;
import android.os.Environment;
import android.os.Handler;
import android.os.Message;
import android.util.Log;
import android.view.KeyEvent;
import android.widget.ImageView;
import android.annotation.SuppressLint;
import android.app.Activity;
import android.widget.TextView;
import com.damy.android.chuanshuagent.R;
import com.damy.android.chuanshuagent.common.CSGlobal;
import com.damy.android.chuanshuagent.datamanager.CSDataManagerThread;
import com.damy.android.chuanshuagent.net.CSRequestReceiverThread;
import com.damy.android.chuanshuagent.sysiface.TaskService;

public class MainActivity extends Activity {

    ThreadPoolExecutor m_threadPool;
    CSRequestReceiverThread m_requestReceiverThread;
    CSDataManagerThread m_dataManagerThread;

	//private SendMessageHandler mMainHandler = null;

	private ImageView imgConnectState = null;
    private TextView lblDeviceNum = null;
    private static MediaPlayer m_CompletedAlarmSoundPlayer = null;
    private AudioManager audioManager;

    private int m_nConnected = 0;
    public int m_nDeviceNum = 0;

    private static boolean m_bStartAlarm = false;
    private static Timer timer = new Timer();
    private static final int TIMER_CYCLE = 200; 	// ms

    private void InitComponent(Bundle savedInstanceState)
    {
        imgConnectState = (ImageView) findViewById(R.id.imgConnectState);
        lblDeviceNum = (TextView) findViewById(R.id.lblDeviceNum);

        if (savedInstanceState != null)
        {
            m_nDeviceNum = savedInstanceState.getInt("DeviceNum");
            m_nConnected = savedInstanceState.getInt("IsConnected");

            if (m_nDeviceNum > 0)
                lblDeviceNum.setText(Integer.toString(m_nDeviceNum));
            if (m_nConnected == 0)
                imgConnectState.setImageResource(R.drawable.disconnect);
            else
                imgConnectState.setImageResource(R.drawable.connect);
        }

        return ;
    }

    public void onSaveInstanceState(Bundle bundle)
    {
        bundle.putInt("DeviceNum", m_nDeviceNum);
        bundle.putInt("IsConnected", m_nConnected);

        super.onSaveInstanceState(bundle);
    }

    public void onRestoreInstanceState(Bundle savedInstanceState)
    {
        super.onRestoreInstanceState(savedInstanceState);

        m_nConnected = savedInstanceState.getInt("IsConnected");
        m_nDeviceNum = savedInstanceState.getInt("DeviceNum");
    }

    @SuppressWarnings("static-access")
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_main);

        Intent intent=new Intent(MainActivity.this,TaskService.class);
        startService(intent);

        InitComponent(savedInstanceState);

        // store context for common use
        CSGlobal.g_appctx = getApplicationContext();

        // run communication threads
        m_threadPool = new ThreadPoolExecutor(4, 8, 10, TimeUnit.SECONDS, new ArrayBlockingQueue<Runnable>(4));

        m_requestReceiverThread = new CSRequestReceiverThread();
        m_threadPool.execute(m_requestReceiverThread);

        m_dataManagerThread = new CSDataManagerThread(MainActivity.this);
        m_threadPool.execute(m_dataManagerThread);

        /*m_CompletedAlarmSoundPlayer = new MediaPlayer();
        m_CompletedAlarmSoundPlayer = MediaPlayer.create(MainActivity.this, R.raw.install_completed_alarm);
        audioManager = (AudioManager) getSystemService(this.AUDIO_SERVICE);

        int nVolumeMaxValue = audioManager.getStreamMaxVolume(AudioManager.STREAM_MUSIC);
        audioManager.setStreamVolume(AudioManager.STREAM_MUSIC, nVolumeMaxValue/2, 0);

		serverThread.start();

        timer.schedule( new TimerTask() {
            @Override
            public void run() {
                if(m_bStartAlarm)
                {
                    try {
                        m_bStartAlarm = false;

                        if (m_CompletedAlarmSoundPlayer != null)
                            m_CompletedAlarmSoundPlayer.stop();

                        m_CompletedAlarmSoundPlayer.prepare();
                        m_CompletedAlarmSoundPlayer.start();
                    } catch (Exception e) {}

                    startCompletedAlarmActivity();
                }
            }
        }, 100, TIMER_CYCLE);*/

        Thread.UncaughtExceptionHandler mUEHandler = new Thread.UncaughtExceptionHandler() {

            @Override
            public void uncaughtException(Thread t, Throwable e) {
				/*try {
					PrintWriter pw = new PrintWriter(new OutputStreamWriter(openFileOutput(Environment.getExternalStorageDirectory() + "/" + "dump.txt", 0)));
					e.printStackTrace(pw);
					pw.flush();
					pw.close();
				} catch (FileNotFoundException e1) {
					// do nothing
				}*/

                //SelectRoomActivity.this.finish();
                Log.e("XXX", "Caught UncaughtExceptionHandler.");
                e.printStackTrace();
            }
        };

        Thread.setDefaultUncaughtExceptionHandler(mUEHandler);
	}

	/*@SuppressLint("HandlerLeak")
	class SendMessageHandler extends Handler {
		@Override
		public void handleMessage(Message msg)
        {
			super.handleMessage(msg);

			switch (msg.what) {
                case SEND_REQUEST:
                    clientThread = new TCPClientThread( (Socket) msg.obj );
                    clientThread.start();

                case SEND_CONNECT:
                    imgConnectState.setImageResource(R.drawable.connect);
                    m_nConnected = 1;
                    break;

                case SEND_DISCONNECT:
                    imgConnectState.setImageResource(R.drawable.disconnect);
                    m_nConnected = 0;
                    m_nDeviceNum = 0;
                    lblDeviceNum.setText("");
                    break;

                case SEND_DEVICENUM:
                    if (m_nDeviceNum > 0)
                    {
                        lblDeviceNum.setText(Integer.toString(m_nDeviceNum));
                    }
                    break;

                default:
                    break;
			}
		}
	}*/

    @Override
    public void onDestroy()
    {
        super.onDestroy();
        /*if (serverThread != null && serverThread.isAlive()) {
            serverThread.stopThread();
            try {
                if (serverSocket != null)
                    serverSocket.close();
                MainActivity.this.finish();
                System.exit(0);
            } catch (IOException e) {
                e.printStackTrace();
            }
        }*/
    }

	@Override
	public boolean onKeyDown(int keyCode, KeyEvent event) {
		/*if (keyCode == KeyEvent.KEYCODE_BACK) {
			if (serverThread != null && serverThread.isAlive()) {
				serverThread.stopThread();
				try {
					if (serverSocket != null)
						serverSocket.close();
                    MainActivity.this.finish();
                    System.exit(0);
				} catch (IOException e) {
					e.printStackTrace();
				}
			}
		}*/

		return super.onKeyDown(keyCode, event);
	}
	
	public static void fileSave(String strData)
	{
		File f = new File(Environment.getExternalStorageDirectory(), "Download/BunchAgent.log");
//		File f = new File(Environment.getDataDirectory(), "Download/BunchAgent.log");
		String strLog = strData + "\r\n";
		
		try {
			OutputStream os = new FileOutputStream(f, true);
			os.write(strLog.getBytes());
			os.close();
		} catch (Exception e) {
		}
		
		return;
	}

    public void startCompletedAlarmActivity()
    {
        Intent intent = new Intent(MainActivity.this, MainActivity.class);

        intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
        intent.setAction(Intent.ACTION_MAIN);
        intent.addCategory(Intent.CATEGORY_LAUNCHER);

        startActivity(intent);

        Intent alertIntent = new Intent(MainActivity.this, CompletedAlarmActivity.class);
        startActivity(alertIntent);
    }
}
