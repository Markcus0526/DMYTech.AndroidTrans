package com.damy.android.Utils;

import android.content.Context;
import android.content.SharedPreferences;
import android.content.SharedPreferences.Editor;

public class SharePreferenceEx
{
    private final String systemStoreName="PaymentSDKReal";
    private SharedPreferences preferences=null;
    private Editor editor=null;
    public SharePreferenceEx(Context context)
    {
        preferences=context.getSharedPreferences(systemStoreName,0);
        editor=preferences.edit();
    }
    public boolean remove(String key)
    {
        return editor.remove(key).commit();
    }
    public boolean clearAll()
    {
        return editor.clear().commit();
    }
    public boolean saveIntData(String key,int value)
    {
        return editor.putInt(key,value).commit();
    }
    public int getIntData(String key,int defValue)
    {
        return preferences.getInt(key,defValue);
    }
    public boolean saveFloatData(String key,float value)
    {
        return editor.putFloat(key,value).commit();
    }
    public float getFloatData(String key,float defValue)
    {
        return preferences.getFloat(key,defValue);
    }
    public boolean saveLongData(String key,long value)
    {
        return editor.putLong(key,value).commit();
    }
    public long getLongData(String key,long defValue)
    {
        return preferences.getLong(key,defValue);
    }
    public boolean saveBooleanData(String key,boolean value)
    {
        return editor.putBoolean(key,value).commit();
    }
    public boolean getBooleanData(String key,boolean defValue)
    {
        return preferences.getBoolean(key,defValue);
    }
    public boolean saveStringData(String key,String value)
    {
        return editor.putString(key,value).commit();
    }
    public String getStringData(String key,String defValue)
    {
        return preferences.getString(key,defValue);
    }
}
