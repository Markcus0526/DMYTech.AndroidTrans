package com.damy.android.chuanshuagent.sysiface;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;

/**
 * @Author:TownSpriter
 * @Mail:TownSpriter@gmail.com
 * @Date:2014-5-16-下午2:14:48
 * @Function:
 * @Note:
 */
public class BootReceiver extends BroadcastReceiver
{
    public void onReceive(Context context,Intent intent)
    {
        Intent intentEx=new Intent(context,TaskService.class);
        context.startService(intentEx);
    }
}
