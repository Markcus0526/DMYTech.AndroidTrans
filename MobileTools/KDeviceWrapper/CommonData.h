#ifndef _COMMON_DATA_HEADER_
#define _COMMON_DATA_HEADER_

//macros
//#define SAFE_DELETE(p)			if(p) {delete p; p = NULL;}
//File type enum
typedef enum tagFileTypeEnum
{
	FILE_TYPE_NONE,
	FILE_TYPE_DIR,
	FILE_TYPE_LINK,

}FileTypeEnum;

#define NULLSTR		"NULL"
#define EMPTYSTR	""
#define UPCOMMA		"\'"

//path definitions
#define APPDATA_STR				"APPDATA"
#define APP_PATH				"\\MobileTools"
#define TEMP_PATH				"\\temp"
#define BACKUP_PATH				"\\backup"
#define EXTRACT_PATH			"\\extract"
#define ITUNES_BACKUP_PATH		"\\Apple Computer\\MobileSync\\Backup"

//string constants
#define IOS_INSTALLATION_PROXY			"com.apple.mobile.installation_proxy"
#define IOS_SPRINGBOARD_PROXY			"com.apple.springboardservices"
#define IOS_SERVICE_NOTIFIC_PROXY	"com.apple.mobile.notification_proxy"
#define AMD_NOTIFY_NAME			"com.apple.itunes-client.syncCancelRequest"
#define ATC_SERVICE_NAME		"com.apple.atc"
#define AFC_SERVICE_NAME		"com.apple.afc"
#define AFC_SERVICE2_NAME		"com.apple.afc2"

//Device Property Names
#define DEVICE_NAME_PROP		"DeviceName"
#define DEVICE_CLASS_PROP		"DeviceClass"
#define MODEL_NUM_PROP			"ModelNumber"
#define PHONE_NUM_PROP			"PhoneNumber"
#define PRODUCT_TYPE_PROP		"ProductType"
#define BUILD_VER_PROP			"BuildVersion"
#define WIFI_ADDR_PROP			"WiFiAddress"
#define BLUETOOTH_ADDR_PORP		"BlueToothAddress"
#define UNI_DEVID_PROP			"UniqueDeviceID"
#define SN_PROP					"SerialNumber"
#define PRODUCT_VER_PROP		"ProductVersion"

//AFC Key Strings
#define AFC_MODEL_KEY			"Model"
#define AFC_TOTALBYTES_KEY		"FSTotalBytes"
#define AFC_FREEBYTES_KEY		"FSFreeBytes"

//Device Model Names
//Connection status string
#define DEVICE_CONNECTED_STR	"Connected"
#define DEVICE_DISCONNECTED_STR	"Disconnected"

#define NULL_ITCDB				"MediaData.dll"

#define MOBILE_APP_NAME			"PcComm.ipa"
//#define MOBILE_APP_BUNDLEID		"RobisonRC-E004PcComm"
#define MOBILE_APP_BUNDLEID		"RobisonRC-001PcComm"

#define DEVICE_VERSION_5	5
#define DEVICE_VERSION_6	6
#define DEVICE_VERSION_7	7

#define RESTORE_MUSIC		1
#define RESTORE_VIDEO		2
#define RESTORE_PLAYLIST	4

struct VcfData
{
	char* vcfField;
	void* vcfValue;
	void* vcfType;
	VcfData* nextNode;
};

typedef struct tagDevModel{
	const char *	physicalname;
	DWORD			devtype;
	const char *	displayname;
} IOSDEVMODEL;

struct LANGANDCODEPAGE {
	WORD wLanguage;
	WORD wCodePage;
} ;

#define DEVKIND_COUNT					29
extern const IOSDEVMODEL devlists[DEVKIND_COUNT];	


#define IDEVICE_UPDATE_WAIT_TIME		3000
#define	IPHONE4_UPDATE_WAIT_TIME		2500
#define	IPHONE5_UPDATE_WAIT_TIME		1500
#define IPAD_MINI_UPDATE_WAIT_TIME		5000

#endif /*_COMMON_DATA_HEADER_*/