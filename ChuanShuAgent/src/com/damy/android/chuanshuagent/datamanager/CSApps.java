package com.damy.android.chuanshuagent.datamanager;

import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.os.Environment;
import com.damy.android.chuanshuagent.common.CSGlobal;

import java.io.*;
import java.nio.ByteBuffer;
import java.nio.channels.FileChannel;
import java.util.ArrayList;
import java.util.List;

/**
 * Created with IntelliJ IDEA.
 * User: Jun7
 * Date: 14-9-28
 * Time: 上午3:04
 * To change this template use File | Settings | File Templates.
 */
public class CSApps {
    public static final String TEMP_PATH = "/backup_apps";
    public static final String TEMP_PATH_RESTORE = "/backup_apps2";

    public static class STAppInfo {
        String szName;
        String szPath;
    }

    private static final long BUFFER_SIZE_MAX = 32768L;

    public static int getAppsCount() {
        // http://stackoverflow.com/questions/6165023/get-list-of-installed-android-applications
        int nRet = 0;
        List<ApplicationInfo> apps = CSGlobal.g_appctx.getPackageManager().getInstalledApplications(0);

        for(ApplicationInfo app : apps) {
            //checks for flags; if flagged, check if updated system app
            if((app.flags & ApplicationInfo.FLAG_UPDATED_SYSTEM_APP) == 1) {
                //it's a system app, not interested
            } else if ((app.flags & ApplicationInfo.FLAG_SYSTEM) == 1) {
                //Discard this one
                //in this case, it should be a user-installed app
            } else {
                nRet ++;
            }
        }
        return nRet;
    }

    public static ArrayList<STAppInfo> getAppInfos() {
        ArrayList<STAppInfo> stAppInfos = new ArrayList<STAppInfo>();
        List<ApplicationInfo> apps = CSGlobal.g_appctx.getPackageManager().getInstalledApplications(0);

        for(ApplicationInfo app : apps) {
            //checks for flags; if flagged, check if updated system app
            if((app.flags & ApplicationInfo.FLAG_UPDATED_SYSTEM_APP) == 1) {
                //it's a system app, not interested
            } else if ((app.flags & ApplicationInfo.FLAG_SYSTEM) == 1) {
                //Discard this one
                //in this case, it should be a user-installed app
            } else {
                STAppInfo stAppInfo = backupOneApp(app, CSGlobal.g_appctx.getPackageManager());
                if ( stAppInfo != null ) {
                    stAppInfos.add(stAppInfo);
                }
            }
        }

        return stAppInfos;
    }

    protected static STAppInfo backupOneApp(ApplicationInfo paramApplicationInfo, PackageManager paramPackageManager)
    {
        File fileApp = new File(paramApplicationInfo.sourceDir);
        File fileBackupApp;
        String szFileBackupApp;

        if ( !fileApp.exists() ) {
            return null;
        }

        String szBackupDir = Environment.getExternalStorageDirectory().getPath() + TEMP_PATH;
        File fileBackupDir = new File(szBackupDir);
        if ( !fileBackupDir.exists() ) {
            fileBackupDir.mkdir();
        }

        try {
            szFileBackupApp = paramPackageManager.getApplicationLabel(paramApplicationInfo) + "_" +
                    paramPackageManager.getPackageInfo(paramApplicationInfo.packageName, 128).versionName + ".apk";
        } catch ( PackageManager.NameNotFoundException nnfe ) {
            szFileBackupApp = paramPackageManager.getApplicationLabel(paramApplicationInfo) + ".apk";
        }

        fileBackupApp = new File(szBackupDir, szFileBackupApp);

        boolean bRet = true;
        if ( fileApp.length() != fileBackupApp.length() ) { // if fileBackupApp does not exist, its length will be 0.
            bRet = copyFileUseChannel(fileApp, fileBackupApp);
        }
        if ( bRet ) {
            STAppInfo stAppInfo = new STAppInfo();
            stAppInfo.szName = szFileBackupApp;
            stAppInfo.szPath = szBackupDir + "/" + szFileBackupApp;

            return stAppInfo;
        } else {
            return null;
        }
    }

    protected static boolean copyFileUseChannel(File paramFeFile1, File paramFeFile2)
    {
        try {
            FileInputStream localFileInputStream = new FileInputStream(paramFeFile1);
            FileOutputStream localFileOutputStream = new FileOutputStream(paramFeFile2);
            FileChannel localFileChannel1 = localFileInputStream.getChannel();
            FileChannel localFileChannel2 = localFileOutputStream.getChannel();

            while ( localFileChannel1.size()-localFileChannel1.position() > 0 ) {
                long nSizeLeft = localFileChannel1.size()-localFileChannel1.position();
                long nBufferSize = nSizeLeft>BUFFER_SIZE_MAX ? BUFFER_SIZE_MAX : nSizeLeft;
                ByteBuffer localByteBuffer = ByteBuffer.allocateDirect((int)nBufferSize);

                localFileChannel1.read(localByteBuffer);
                localByteBuffer.flip();

                localFileChannel2.write(localByteBuffer);
                localFileChannel2.force(false);

                System.gc();
            }
        } catch ( Exception e ) {
            return false;
        }

        return true;
    }

    public static String getFilePathForRestore(String i_szFileName) {
        String szTempDir = Environment.getExternalStorageDirectory().getAbsolutePath() + TEMP_PATH_RESTORE;

        File fAlbumDir = new File(szTempDir);
        while ( fAlbumDir.exists() && !fAlbumDir.isDirectory() ) {
            szTempDir += "_";
            fAlbumDir = new File(szTempDir);
        }

        if ( fAlbumDir.exists() == false ) {
            fAlbumDir.mkdir();
        }

        String szTempFilePath = szTempDir + "/" + i_szFileName;
        return szTempFilePath;
    }

    public static void doRestore() {
        String szTempDir = Environment.getExternalStorageDirectory().getAbsolutePath() + TEMP_PATH_RESTORE;

        File fTempDir = new File(szTempDir);
        while ( !fTempDir.exists() || !fTempDir.isDirectory() ) {
            return;
        }

        // http://stackoverflow.com/questions/5279404/scan-a-file-folder-in-android-for-file-paths
        File[] files = fTempDir.listFiles();
        for (int i = 0; i < files.length; ++i) {
            String szApkPath = files[i].getAbsolutePath();
            String szCmd = String.format("pm install -r %s", szApkPath);

            try {
                Runtime.getRuntime().exec(szCmd).waitFor();
            } catch ( Exception e ) {
                e.printStackTrace();
            }
        }
    }

    public static ArrayList<String> getPackageNames() {
        ArrayList<String> arrPackageNames = new ArrayList<String>();
        List<ApplicationInfo> apps = CSGlobal.g_appctx.getPackageManager().getInstalledApplications(0);

        for(ApplicationInfo app : apps) {
            //checks for flags; if flagged, check if updated system app
            if((app.flags & ApplicationInfo.FLAG_UPDATED_SYSTEM_APP) == 1) {
                //it's a system app, not interested
            } else if ((app.flags & ApplicationInfo.FLAG_SYSTEM) == 1) {
                //Discard this one
                //in this case, it should be a user-installed app
            } else {
                arrPackageNames.add(app.packageName);
            }
        }

        return arrPackageNames;
    }

    // http://stackoverflow.com/questions/4856955/how-to-programatically-clear-application-data
    public static void erasePackageData ( String i_szPackageName ) {
        String szCmd = String.format("pm clear %s", i_szPackageName);

        try {
            Runtime.getRuntime().exec(szCmd).waitFor();
        } catch ( Exception e ) {
            e.printStackTrace();
        }
    }

    public static void uninstallPackage ( String i_szPackageName ) {
        String szCmd = String.format("pm uninstall %s", i_szPackageName);

        Process p = null;
        /*try {
            //Runtime.getRuntime().exec(szCmd).waitFor();
            p = Runtime.getRuntime().exec("su");
            DataOutputStream outs=new DataOutputStream(p.getOutputStream());
            outs.writeBytes(szCmd + "\n");
        } catch ( Exception e ) {
            e.printStackTrace();
        }*/

        try {
            // Preform su to get root privledges
            p = Runtime.getRuntime().exec("su");

            // Attempt to write a file to a root-only
            DataOutputStream os = new DataOutputStream(p.getOutputStream());
            os.writeBytes("echo \"Do I have root?\" >/system/sd/temporary.txt\n");

            // Close the terminal
            os.writeBytes("exit\n");
            os.flush();
            try {
                p.waitFor();
                if (p.exitValue() != 255) {
                    // TODO Code to run on success
                    //toastMessage("root");
                }
                else {
                    // TODO Code to run on unsuccessful
                    //toastMessage("not root");
                }
            } catch (InterruptedException e) {
                // TODO Code to run in interrupted exception
                //toastMessage("not root");
            }
        } catch (IOException e) {
            // TODO Code to run in input/output exception
            //toastMessage("not root");
        }
    }
}
