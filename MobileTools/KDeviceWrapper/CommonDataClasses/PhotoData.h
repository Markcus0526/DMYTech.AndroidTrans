#ifndef _PHOTO_HEADER_
#define _PHOTO_HEADER_

#include <vector>
#include "plist\plist++.h"
#include <algorithm>
#include "root.h"

using namespace std;


//---------------------------------------------
//			PhotoData CLASS
//---------------------------------------------


/*
typedef struct __declspec(dllexport) tagAlbumInfo
{
	int					Z_PK;
	int					ZCACHEDCOUNT;
	int					ZCACHEDPHOTOSCOUNT;
	int					ZCACHEDVIDEOSCOUNT;
	int					ZKIND;

	int					title_len;
	char				ZTITLE[MAX_PATH];

	int					uuid_size;
	char				ZUUID[MAX_UUID_SIZE];

	vector<PhotoInfo>	arrPhotos;

	tagAlbumInfo()
	{
		Z_PK = 0;
		ZCACHEDCOUNT = 0;
		ZCACHEDPHOTOSCOUNT = 0;
		ZCACHEDVIDEOSCOUNT = 0;
		ZKIND = 0;

		title_len = uuid_size = 0;
		memset(ZTITLE, 0, MAX_PATH);
		memset(ZUUID, 0, MAX_UUID_SIZE);
	}


}AlbumInfo, ALBUMINFO;
*/

class __declspec(dllexport) CUuid
{
public:
	CUuid();
	CUuid(char *pBuf);
	CUuid(BYTE *pBuf);
	CUuid(const CUuid& uuid);
	~CUuid();

	const CUuid& operator = (const CUuid& uuid);
	bool operator == (const CUuid& uuid) const;
	bool operator == (BYTE *pbtUuid) ;
	bool operator != (const CUuid& uuid) const;

	void		uninit();

	void		set(char *pBuf);
	void		set(BYTE *pBuf);
	const char*	get() const;
	char*		get();
	BYTE*		getbptr();

	bool		isValid() const;

	plist_t		getPlist() const;
	void		loadData(plist_t node);

private:
	void		setbptr(char * pBuf);
	char		m_uuid[UUID_SIZE + 4];
	BYTE		m_bptuuid[UUID_BYTE_SIZE + 4];
};

class __declspec(dllexport) PhotoEntity
{
public:
	PhotoEntity();
	~PhotoEntity();

	const PhotoEntity& operator = (const PhotoEntity& org);

	void			setPK(int pk);
	int				getPK() const;

	void			setKind(int kind);
	int				getKind() const;

	void			setWidth(int width);
	int				getWidth() const;

	void			setHeight(int height);
	int				getHeight() const;

	void			setOrientation(int orientation);
	int				getOrientation() const;

	void			setThumbIndex(int thumbindex);
	int				getThumbIndex() const;

	void			setAdditionalAttr(int additionalattr);
	int				getAdditionalAttr() const;

	void			setDirectory(char *dir);
	char*			getDirectory();
	const char*		getDirectory() const;

	void			setFileName(char *filename);
	char*			getFileName();
	const char*		getFileName() const;

	//void			setTitle(char *title);
	//char*			getTitle();
	//const char*		getTitle() const;

	void			setUUID(const CUuid& uuid);
	CUuid&			getUUID();
	const CUuid&	getUUID() const;

	void			setModifDate(uint64_t modif_date);
	uint64_t		getModifDate() const;

	bool			IsContain(const CUuid& uuid);

	plist_t			getPlist() const;
	bool			Load(plist_t root);

	void			setFilePosAndSize(FILE *fp, uint64 pos, DWORD size);
	void			SetUsedRestore() { m_bRestoreUsing = true; }
	bool			IsUsedRestore() { return m_bRestoreUsing; }
public:
	int				m_pk;
	int				m_kind;
	int				m_width;
	int				m_height;
	int				m_orientation;
	int				m_thumbindex;
	int				m_additionalattr;

	char			m_directory[MAX_PATH];
	char			m_filename[MAX_PATH];
	//char			m_title[MAX_PATH];
	CUuid			m_uuid;

	uint64			m_offset;
	DWORD			m_fsize;
	FILE			*m_fp;
	uint64_t		m_modifDate;
	bool			m_bRestoreUsing;
};

class __declspec(dllexport) AlbumEntity
{
public:
	AlbumEntity();
	~AlbumEntity();

	void				setPK(int pk);
	int					getPK() const;

	void				setCachedCount(int cached_count);
	int					getCachedCount() const;

	unsigned int		getPhotosCount() const;

	void				setVideoCount(int video_count);
	int					getVideoCount() const;

	void				setKind(int kind);
	int					getKind() const;

	void				setTitle(char *title);
	char*				getTitle();
	const char*			getTitle() const;

	void				setUuid(const CUuid& uuid);
	CUuid&				getUuid();
	const CUuid&		getUuid() const;

	void				AddPhoto(const CUuid& info);
	bool				InsertPhoto(uint32_t index, const CUuid& info);
	CUuid&				GetPhoto(int inIndex);
	const CUuid&		GetPhoto(int inIndex) const;
	bool				DeletePhoto(int inIndex);
	bool				DeleteAllPhotos();

	bool				IsContain(const CUuid& uuid);

	plist_t				getPlist() const;
	bool				Load(plist_t root);

private:
	int					m_pk;
	int					m_cachedcount;
	int					m_cachedvideoscount;
	int					m_kind;
	char				m_title[MAX_PATH];
	CUuid				m_uuid;

	vector<CUuid>		m_arrPhotos;
};


class __declspec(dllexport) PhotoData
{
public:
	PhotoData();
	~PhotoData();

	void		Init();
	void		Uninit();
	void		AddEntity(plist_t plist);
	bool		LoadData(plist_t rootNode);

	plist_t		getPlist();

	uint32_t	getCount() const;

	plist_t		m_plist;

	vector<PhotoEntity> m_arrPhotos;
	vector<AlbumEntity> m_arrAlbums;
};
#endif /*_PHOTO_HEADER_*/
