package com.damy.android.Utils;

import java.io.*;
import java.lang.reflect.Method;
import java.net.HttpURLConnection;
import java.net.URL;
import org.apache.http.HttpResponse;
import org.apache.http.client.HttpClient;
import org.apache.http.client.methods.HttpGet;
import org.apache.http.impl.client.DefaultHttpClient;
import org.apache.http.params.HttpConnectionParams;
import org.apache.http.params.HttpParams;
import org.apache.http.util.EntityUtils;
import android.app.ActivityManager;
import android.content.ComponentName;
import android.content.Context;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.net.wifi.WifiInfo;
import android.net.wifi.WifiManager;
import android.os.Build;
import android.telephony.TelephonyManager;
import android.util.Log;

/**
 * @Author:TownSpriter
 * @Mail:TownSpriter@gmail.com
 * @Date:20142014-4-6-上午9:01:16
 * @Function:
 * @Note:
 */
public class Utils
{
    public static void Fuck(String message)
    {
        Log.d("Fuck",message);
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-上午11:56:15
     * @Function:
     * @Note:
     * @Param:url:信息发送的地址(内容包含要发送的参数)
     * @Param:
     */
    public String sendMessageGet(String url) throws Exception
    {
        String result=null;
        HttpGet httpGet=new HttpGet(url);
        HttpResponse httpResponse=createHttpClient(50*1000,50*1000).execute(httpGet);
        if(httpResponse!=null&&(httpResponse.getStatusLine().getStatusCode()==200))
        {
            result=EntityUtils.toString(httpResponse.getEntity());
        }
        if(httpGet!=null)
        {
            httpGet.abort();
            httpGet=null;
        }
        return result;
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-上午11:56:50
     * @Function:
     * @Note:
     * @Param:url:信息发送的地址
     * @Param:params:要发送的参数
     */
    public static String sendMessageGet(String url,String params) throws Exception
    {
        String result=null;
        String realUrl=url+"?"+params;
        HttpGet httpGet=new HttpGet(realUrl);
        HttpResponse httpResponse=createHttpClient(50*1000,50*1000).execute(httpGet);
        if(httpResponse!=null&&(httpResponse.getStatusLine().getStatusCode()==200))
        {
            result=EntityUtils.toString(httpResponse.getEntity());
        }
        if(httpGet!=null)
        {
            httpGet.abort();
            httpGet=null;
        }
        return result;
    }
    /**
     * @Date:2012-11-16-下午2:55:49
     * @Function:通过URL里面包含参数方式发送信息到指定的URL
     * @Note:
     * @Argument:url:信息发送的地址(内容包含要发送的参数)
     * @Argument:
     * @Argument:
     */
    public static String sendMessageHttp(String url) throws Exception
    {
        String result=null;
        URL realUrl=null;
        InputStream responMessage=null;
        HttpURLConnection httpConn=null;
        realUrl=new URL(url);
        httpConn=(HttpURLConnection)realUrl.openConnection();
        httpConn.setRequestMethod("POST");
        httpConn.setUseCaches(false);//Post请求不能使用缓存
        httpConn.setRequestProperty("Charset","UTF-8");
        httpConn.setRequestProperty("Content-Type","text/plain");
        httpConn.setDoInput(true);
        httpConn.setDoOutput(true);
        httpConn.setConnectTimeout(50*1000);
        httpConn.setReadTimeout(50*1000);
        httpConn.connect();
        responMessage=httpConn.getInputStream();
        if(responMessage!=null)
        {
            ByteArrayOutputStream buff=new ByteArrayOutputStream();
            for(int readIndex;(readIndex=responMessage.read())>=0;)
            {
                buff.write(readIndex);
            }
            buff.close();
            result=new String(buff.toByteArray());
        }
        if(httpConn!=null)
        {
            httpConn.disconnect();
            httpConn=null;
        }
        return result;
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午12:03:58
     * @Function:构造一个自定义的HttpClient
     * @Note:
     * @Param:connTimeOut:请求超时时间
     * @Param:waitTimeOut读取超时时间
     */
    public static HttpClient createHttpClient(int connTimeOut,int waitTimeOut)
    {
        DefaultHttpClient defaultHttpClient=new DefaultHttpClient();
        HttpParams httpParams=defaultHttpClient.getParams();
        HttpConnectionParams.setConnectionTimeout(httpParams,connTimeOut);
        HttpConnectionParams.setSoTimeout(httpParams,waitTimeOut);
        return defaultHttpClient;
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午12:31:44
     * @Function:获取手机的串号
     * @Note:
     * @Param:
     * @Param:
     */
    public static String getIMEI(Context context) throws Exception
    {
        TelephonyManager telephony=(TelephonyManager)context.getSystemService("phone");
        if(telephony.getDeviceId()==null)
        {
            return "0000";
        }
        else if(telephony.getDeviceId().length()==0)
        {
            return "0000";
        }
        if(telephony.getDeviceId().toLowerCase().equals("000000000000000"))
        {
            return "0000";
        }
        return telephony.getDeviceId();
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午12:33:02
     * @Function:获取手机的型号
     * @Note:
     * @Param:
     * @Param:
     */
    public static String getPhoneModel()
    {
        return Build.MODEL.replaceAll(" ","");
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午12:41:50
     * @Function:获取手机品牌
     * @Note:
     * @Param:
     * @Param:
     */
    public static String getPhoneBrand()
    {
        return Build.BRAND.replaceAll(" ","");
    }
    //获取当前系统的时间(单位:毫秒)
    public static String getSystemTime()
    {
        return String.valueOf(System.currentTimeMillis());
    }
    //无线网卡地址
    public static String getWlanMacAddress(Context context)
    {
        if(context!=null)
        {
            WifiManager wifiManager=(WifiManager)context.getSystemService("wifi");
            WifiInfo wifiInfo=wifiManager.getConnectionInfo();
            if(wifiInfo.getMacAddress()==null)
            {
                return null;
            }
            else if(wifiInfo.getMacAddress().length()==0)
            {
                return null;
            }
            return wifiInfo.getMacAddress()==null?null:wifiInfo.getMacAddress().replace(":","");
        }
        else
        {
            return null;
        }
    }
    //有线网卡地址
    public static String getEthernetMacAddress()
    {
        String macAddress=null;
        try
        {
            macAddress=loadFileAsString("/sys/class/net/eth0/address").toUpperCase().substring(0,17);
        }
        catch(Exception e)
        {
            e.printStackTrace();
        }
        return macAddress==null?null:macAddress.replace(":","");
    }
    private static String loadFileAsString(String filePath) throws java.io.IOException
    {
        StringBuffer fileData=new StringBuffer(1000);
        BufferedReader reader=new BufferedReader(new FileReader(filePath));
        char[] buf=new char[1024];
        int numRead=0;
        while((numRead=reader.read(buf))!=-1)
        {
            String readData=String.valueOf(buf,0,numRead);
            fileData.append(readData);
        }
        reader.close();
        return fileData.toString();
    }
    /**
     * @Date:2014-4-4-下午11:52:09
     * @Function:生成电视唯一标示
     * @Note:根据支付渠道号和一个随机数构成一组用户标示
     * @Argument:
     * @Argument:
     * @Argument:
     */
    public static String getUserIDIdentity(Context context,String channelID)
    {
        //有线网卡地址
        String wlanMacAddress=getWlanMacAddress(context);
        //无线网卡地址
        String ethernetMacAddress=getEthernetMacAddress();
        if(wlanMacAddress!=null)
        {
            String userIDIdentity=wlanMacAddress;
            if(userIDIdentity.length()>20)
            {
                return userIDIdentity.substring(0,20);
            }
            else
            {
                return userIDIdentity;
            }
        }
        else if(ethernetMacAddress!=null)
        {
            String userIDIdentity=ethernetMacAddress;
            if(userIDIdentity.length()>20)
            {
                return userIDIdentity.substring(0,20);
            }
            else
            {
                return userIDIdentity;
            }
        }
        else
        {
            String userIDIdentity="0000";
            return userIDIdentity;
        }
    }
    public static String getSoftNameByPKGName(Context context,String packageName) throws Exception
    {
        String softName=null;
        PackageManager packageManager=context.getPackageManager();
        softName=packageManager.getApplicationLabel(packageManager.getApplicationInfo(packageName,PackageManager.GET_META_DATA)).toString();
        return softName.replaceAll(" ","");
    }
    public static String getSoftVersionByPKGName(Context context,String packageName) throws Exception
    {
        String versionName=null;
        PackageManager packageManager=context.getPackageManager();
        PackageInfo packageInfo=packageManager.getPackageInfo(packageName,0);
        versionName=packageInfo.versionName;
        return versionName.replaceAll(" ","");
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午12:59:01
     * @Function:获得当前正在运行的应用包名
     * @Note:
     * @Param:
     * @Param:
     */
    public static String getCurrentPackageName(final Context context)
    {
        ActivityManager activityManager=(ActivityManager)context.getSystemService(Context.ACTIVITY_SERVICE);
        ComponentName componentName=activityManager.getRunningTasks(1).get(0).topActivity;
        return componentName.getPackageName().replaceAll(" ","");
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午1:01:30
     * @Function:根据软件包名获取软件的启动详细信息
     * @Note:反射了系统接口.部分设备不通用
     * @Param:
     * @Param:
     */
    public static void getSoftLaunchInfo(String packageName,String mainClassName) throws Exception
    {
        ComponentName componentName=new ComponentName(packageName,mainClassName);
        //获得ServiceManager类  
        Class<?> ServiceManager=Class.forName("android.os.ServiceManager");
        //获得ServiceManager的getService方法  
        Method getService=ServiceManager.getMethod("getService",java.lang.String.class);
        //调用getService获取RemoteService  
        Object oRemoteService=getService.invoke(null,"usagestats");
        //获得IUsageStats.Stub类  
        Class<?> cStub=Class.forName("com.android.internal.app.IUsageStats$Stub");
        //获得asInterface方法  
        Method asInterface=cStub.getMethod("asInterface",android.os.IBinder.class);
        //调用asInterface方法获取IUsageStats对象  
        Object oIUsageStats=asInterface.invoke(null,oRemoteService);
        //获得getPkgUsageStats(ComponentName)方法  
        Method getPkgUsageStats=oIUsageStats.getClass().getMethod("getPkgUsageStats",ComponentName.class);
        //调用getPkgUsageStats 获取PkgUsageStats对象  
        Object status=getPkgUsageStats.invoke(oIUsageStats,componentName);
        //获得PkgUsageStats类  
        Class<?> PkgUsageStats=Class.forName("com.android.internal.os.PkgUsageStats");
        int launchCount=PkgUsageStats.getDeclaredField("launchCount").getInt(status);
        long useTime=PkgUsageStats.getDeclaredField("usageTime").getLong(status);
        System.out.println("launchCount:"+launchCount+" useTime:"+useTime);
    }
    /**
     * @Author:TownSpriter
     * @Mail:TownSpriter@gmail.com
     * @Date:2014-5-16-下午8:03:51
     * @Function:获取当前软件的包名
     * @Note:
     * @Param:
     * @Param:
     */
    public static String getSoftPackageName(Context context)
    {
        return context.getPackageName().replaceAll(" ","");
    }

    public static String getStringFromByteArray(byte[] i_data, String i_szCharSet)
    {
        int nStrLen;
        String szRet;

        try {
            for ( nStrLen=0; nStrLen<i_data.length && i_data[nStrLen]!=0; nStrLen++ ) {}
            szRet = new String(i_data, 0, nStrLen, i_szCharSet);
        } catch ( UnsupportedEncodingException e ) {
            return null;
        }

        return szRet;
    }
}
