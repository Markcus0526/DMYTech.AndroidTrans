#ifndef _CAMERA_HEADER_
#define _CAMERA_HEADER_

#include <vector>
#include "plist\plist++.h"
#include <algorithm>
#include "root.h"

using namespace std;


//---------------------------------------------
//			CameraData CLASS
//---------------------------------------------

class __declspec(dllexport) CameraEntity
{
public:
	CameraEntity();
	~CameraEntity();

	CameraEntity& operator = (CameraEntity& org);


	void setFileName(char *fName);
	char* getFileName();
	void setFullPath(char *dir);
	char* getFullPath();
	void setExtStr(char *extstr);
	char* getExtStr();
	void setSize(char *ssize);
	char* getSize();
	void setTime(char *strTime);
	char* getTime();
public:
	char	*filename;
	char	*directory;
	char	*extStr;
	char	*strTime;
	char	*strSize;
};



class __declspec(dllexport) CameraData
{
public:
	CameraData();
	~CameraData();

	void		Init();
	void		Uninit();
	void		AddEntity(CameraEntity *camFile);
	bool		LoadData(plist_t rootNode);
	char*		GetFullPath(char* IN filename);
	uint32_t	getCount() ;

	vector<CameraEntity*> m_arrEntities;


};

int DELTE_CAMERA_ROLL_XP(std::vector<wchar_t *> &itemNames, CameraData *camData);
int DELTE_CAMERA_ROLL_WIN78(std::vector<wchar_t *> &itemNames, char *deviceSerial);

#define EXT_MOVIE	"Movie"

#endif /*_CAMERA_HEADER_*/
