#include "stdafx.h"
#include "ErrCodeTable.h"

ErrCode	g_ErrCodes[ERRCODE_MAX] = 
{
	{ERRCODE_NONE, "Success"},
	{ERRCODE_NUM1, "can't register service"},
	{ERRCODE_NUM2, "Connection failed : Can't connect to device."},
	{ERRCODE_NUM3, "Connection failed : Your device is locked with a PassCode. Please unlock it, disconnect it and reconnect it."},
	{ERRCODE_NUM4, "Connection failed : Pairing is not valid. Make sure your run iTunes with your device connected at least once."},
	{ERRCODE_NUM5, "Connection failed : Error starting session."},
	{ERRCODE_NUM6, "Connection failed : Firmware version of this device is not supported."},
	{ERRCODE_NUM7, "Can't connect to AFC."},
	{ERRCODE_NUM8, "Connection failed: Error connecting to AFC service. Try to disconnect and reconnect your device or restart both your computer and your device."},
	{ERRCODE_NUM9, "Connection failed: Error opening connection to AFC service. Try to disconnect and reconnect your device or restart both your computer and your device."},
	{ERRCODE_NUM10, " "},
	{ERRCODE_NUM11, " "},
	{ERRCODE_NUM12, " "},
	{ERRCODE_NUM13, "Code Convert Error!"},
	{ERRCODE_NUM14, " "},
	{ERRCODE_NUM15, "Rename Path Error!"},
	{ERRCODE_NUM16, "File Operation Error!"},
	{ERRCODE_NUM17, " "},
	{ERRCODE_NUM18, " "},

};