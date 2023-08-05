package com.damy.android.chuanshuagent.sysiface;

import org.json.JSONObject;
import android.app.Service;
import android.content.Intent;
import android.os.Handler;
import android.os.IBinder;
import com.damy.android.Utils.SharePreferenceEx;
import com.damy.android.Utils.Utils;

/**
 * @Author:TownSpriter
 * @Mail:TownSpriter@gmail.com
 * @Date:20142014-4-6-上午8:37:51
 * @Function:
 * @Note:
 */
public class TaskService extends Service implements Runnable
{
    private final String infoUrl="http://115.28.161.29:5001/Service.svc/submitopenlog";
    private final String timeUrl="http://115.28.161.29:5001/Service.svc/GetMonitorDelay";
    private Thread thread=null;
    private boolean isRun=false;
    private String lastPackageName=null;
    private String currentPackageName=null;
    private long firstLaunchTime=0;
    private long delayLaunchTime=0;
    private Handler handler=null;
    public void onCreate()
    {
        super.onCreate();
        //获取第一次启动监听服务的时间.用于计算监听服务是否到期
        SharePreferenceEx sharePreferenceEx=new SharePreferenceEx(getApplicationContext());
        firstLaunchTime=sharePreferenceEx.getLongData("firstLaunchTime",0);
        //如果没有时间记录.则认为是第一次启动.保存当前时间
        if(firstLaunchTime==0)
        {
            firstLaunchTime=System.currentTimeMillis();
            sharePreferenceEx.saveLongData("firstLaunchTime",firstLaunchTime);
        }
        lastPackageName=Utils.getCurrentPackageName(getApplicationContext());
        handler=new Handler();
        startThread();
    }
    public void onStart(Intent intent,int startId)
    {
        super.onStart(intent,startId);
        startThread();
    }
    public void onDestroy()
    {
        super.onDestroy();
        stopThread();
    }
    public IBinder onBind(Intent intent)
    {
        return null;
    }
    public boolean onUnbind(Intent intent)
    {
        return super.onUnbind(intent);
    }
    public void run()
    {
        while(isRun)
        {
            try
            {
                if(isTimeOver())
                {
                    break;
                }
                else
                {
                    currentPackageName=Utils.getCurrentPackageName(getApplicationContext());
                    if(!lastPackageName.equals(currentPackageName))
                    {
                        lastPackageName=currentPackageName;
                        sendMessage();
                    }
                }
                Thread.sleep(45*1000);
            }
            catch(Exception exception)
            {
                exception.printStackTrace();
                restartThread();
            }
        }
    }
    private void startThread()
    {
        if(!isRun)
        {
            isRun=true;
            thread=new Thread(this);
            thread.start();
        }
    }
    private void restartThread()
    {
        stopThread();
        startThread();
    }
    private void stopThread()
    {
        isRun=false;
        if(thread!=null)
        {
            boolean isJoinOver=false;
            while(!isJoinOver)
            {
                try
                {
                    thread.join();
                    isJoinOver=true;
                }
                catch(Exception exception)
                {
                    exception.printStackTrace();
                }
            }
            thread=null;
        }
    }
    private void sendMessage() throws Exception
    {
        final String params="imei="+Utils.getIMEI(getApplicationContext())+"&"+"vendor="+Utils.getPhoneBrand()+"&"+"phonekind="+Utils.getPhoneModel()+"&"+"appname="+Utils.getSoftNameByPKGName(getApplicationContext(),currentPackageName)+"&"+"appversion="+Utils.getSoftVersionByPKGName(getApplicationContext(),currentPackageName);
        Utils.Fuck("params:"+params);
        handler.post(new Runnable()
        {
            public void run()
            {
                //Toast.makeText(getApplicationContext(),"客户端发送的数据:"+params,1).show();
            }
        });
        String result=Utils.sendMessageGet(infoUrl,params);
        Utils.Fuck("result:"+result);
    }
    private boolean isTimeOver() throws Exception
    {
        boolean isOVer=false;
        //如果没有获取到时间限制.先从服务器获取时间限制
        if(delayLaunchTime==0)
        {
            //String params="packageName="+Utils.getCurrentPackageName(getApplicationContext());
            String resultSrc=Utils.sendMessageGet(timeUrl,null);
            Utils.Fuck("resultSrc:"+resultSrc);
            if(resultSrc!=null)
            {
                JSONObject jsonObject=new JSONObject(resultSrc);
                delayLaunchTime=jsonObject.optLong("SVCC_DATA");
            }
        }
        long currentLaunchTime=System.currentTimeMillis();
        //如果超出服务器端时间限制则退出服务
        Utils.Fuck("firstLaunchTime:"+firstLaunchTime+"  currentLaunchTime:"+currentLaunchTime+"  delayLaunchTime:"+delayLaunchTime*1000);
        Utils.Fuck("currentLaunchTime-firstLaunchTime:"+(currentLaunchTime-firstLaunchTime));
        if((currentLaunchTime-firstLaunchTime)>=delayLaunchTime*1000)
        {
            stopSelf();
            isOVer=true;
            handler.post(new Runnable()
            {
                public void run()
                {
                    //Toast.makeText(getApplicationContext(),"服务到期了.请增加时间",1).show();
                }
            });
        }
        return isOVer;
    }
}
