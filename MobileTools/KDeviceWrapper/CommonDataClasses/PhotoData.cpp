

#include "stdafx.h"
#include "PhotoData.h"
#include "CommonFunctions.h"

#define DEVPHOTO_PATH_LEN	100

CUuid::CUuid()
{
	m_uuid[0] = NULL;
	memset(m_bptuuid, 0, UUID_BYTE_SIZE);
}

CUuid::CUuid(char *pBuf)
{
	if (pBuf != NULL)
	{
		safe_strcpy(m_uuid, pBuf);
		setbptr(m_uuid);
	}
	else
	{
		m_uuid[0] = 0;
		memset(m_bptuuid, 0, UUID_BYTE_SIZE);
	}
}

CUuid::CUuid(BYTE *pBuf)
{
	if (pBuf != NULL)
	{
		sprintf(m_uuid, "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X",
				pBuf[0], pBuf[1], pBuf[2], pBuf[3], 
				pBuf[4], pBuf[5], pBuf[6], pBuf[7], 
				pBuf[8], pBuf[9], pBuf[10], pBuf[11],
				pBuf[12], pBuf[13], pBuf[14], pBuf[15]);
		memcpy(m_bptuuid, pBuf, UUID_BYTE_SIZE);
	}
	else
	{
		m_uuid[0] = 0;
		memset(m_bptuuid, 0, UUID_BYTE_SIZE);
	}
}

bool CUuid::operator == (const CUuid& uuid) const
{
	return (safe_strcmp(m_uuid, uuid.get()) == 0);
}

bool CUuid::operator == (BYTE *pbtUuid) 
{
	if ( !memcmp(m_bptuuid, pbtUuid, UUID_BYTE_SIZE) )	return true;
	else	return false;
}

bool CUuid::operator != (const CUuid& uuid) const
{
	return !(*this == uuid);
}

CUuid::CUuid(const CUuid& uuid)
{
	if (uuid.get() != NULL)
	{
		safe_strcpy(m_uuid, uuid.get());
		setbptr(m_uuid);
	}
	else
	{
		m_uuid[0] = NULL;
		memset(m_bptuuid, 0, UUID_BYTE_SIZE);
	}
}

CUuid::~CUuid()
{
	uninit();
}

const CUuid& CUuid::operator = (const CUuid& uuid)
{
	if (uuid.get() != NULL)
	{
		uninit();
		safe_strcpy(m_uuid, uuid.get());
		setbptr(m_uuid);
	}

	return *this;
}

void CUuid::uninit()
{
	m_uuid[0] = 0;
	memset(m_bptuuid, 0, UUID_BYTE_SIZE);	
}

bool CUuid::isValid() const
{
	int len = safe_strlen(m_uuid);
	for (int i = 0; i < len; i++)
	{
		if (len != '0' || len != '-')
			return true;
	}

	return false;
}

plist_t CUuid::getPlist() const
{
	return plist_new_string(m_uuid);
}

void CUuid::loadData(plist_t node)
{
	if (node == NULL)
		return;

	uninit();
	char *pStr = NULL;
	plist_get_string_val(node, &pStr);
	if ( pStr ) 
	{
		safe_strcpy(m_uuid, pStr);
		free(pStr);
	}

	setbptr(m_uuid);
}

void CUuid::setbptr(char * pBuf)
{
#if 0
	if (pBuf == NULL)
		return;

	int nBytePtr = 0, nCharPtr = 0;
	int nLen = safe_strlen(pBuf);
	memset(m_bptuuid, 0, UUID_BYTE_SIZE);
	while (nCharPtr < nLen)
	{
		if (pBuf[nCharPtr] == '-')
		{
			nCharPtr++;
			continue;
		}

		m_bptuuid[nBytePtr] = pBuf[nCharPtr];
		nCharPtr++;
		nBytePtr++;
	}
#else
	if ( pBuf == NULL || safe_strlen(pBuf) != UUID_SIZE )
	{
		memset(m_bptuuid, 0, UUID_BYTE_SIZE);
		return;
	}
	
	sscanf_s(pBuf, "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X", 
		&m_bptuuid[0], &m_bptuuid[1], &m_bptuuid[2], &m_bptuuid[3],
		&m_bptuuid[4], &m_bptuuid[5], &m_bptuuid[6], &m_bptuuid[7],
		&m_bptuuid[8], &m_bptuuid[9], &m_bptuuid[10], &m_bptuuid[11],
		&m_bptuuid[12]
		, &m_bptuuid[13], &m_bptuuid[14], &m_bptuuid[15], UUID_BYTE_SIZE);
#endif
}

void CUuid::set(char *pBuf)
{
	if (pBuf == NULL)
		return;

	uninit();

	safe_strcpy(m_uuid, pBuf);

	setbptr(pBuf);
	
}

void CUuid::set(BYTE *pBuf)
{
	if (pBuf == NULL)
		return;

	uninit();

	memcpy(m_bptuuid, pBuf, UUID_BYTE_SIZE);
	sprintf(m_uuid, "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X",
			pBuf[0], pBuf[1], pBuf[2], pBuf[3], 
			pBuf[4], pBuf[5], pBuf[6], pBuf[7], 
			pBuf[8], pBuf[9], pBuf[10], pBuf[11],
			pBuf[12], pBuf[13], pBuf[14], pBuf[15]);
}

const char* CUuid::get() const
{
	return m_uuid;
}

char* CUuid::get()
{
	return m_uuid;
}

BYTE* CUuid::getbptr()
{
	return m_bptuuid;
}

/* ========== Photo Entity =========== */
PhotoEntity::PhotoEntity()
{
	m_pk = 0;
	m_kind = 0;
	m_width = 0;
	m_height = 0;
	m_orientation = 0;
	m_thumbindex = 0;
	m_additionalattr = 0;
	m_bRestoreUsing = 0;

	memset(m_directory, 0, MAX_PATH);
	memset(m_filename, 0, MAX_PATH);
//	memset(m_title, 0, MAX_PATH);

	m_modifDate = 0;
}

PhotoEntity::~PhotoEntity() {}

const PhotoEntity& PhotoEntity::operator = (const PhotoEntity& org)
{
	m_pk = org.m_pk;
	m_kind = org.m_kind;
	m_width = org.m_width;
	m_height = org.m_height;
	m_orientation = org.m_orientation;
	m_thumbindex = org.m_thumbindex;
	m_additionalattr = org.m_additionalattr;

	safe_strcpy(m_directory, org.m_directory);
	safe_strcpy(m_filename, org.m_filename);
//	safe_strcpy(m_title, org.m_title);

	m_uuid = org.m_uuid;

	m_modifDate = org.m_modifDate;

	return *this;
}

void PhotoEntity::setPK(int pk)
{
	m_pk = pk;
}

int PhotoEntity::getPK() const
{
	return m_pk;
}

void PhotoEntity::setKind(int kind)
{
	m_kind = kind;
}

int PhotoEntity::getKind() const
{
	return m_kind;
}

void PhotoEntity::setWidth(int width)
{
	m_width = width;
}

int PhotoEntity::getWidth() const
{
	return m_width;
}

void PhotoEntity::setHeight(int height)
{
	m_height = height;
}

int PhotoEntity::getHeight() const
{
	return m_height;
}

void PhotoEntity::setOrientation(int orientation)
{
	m_orientation = orientation;
}

int PhotoEntity::getOrientation() const
{
	return m_orientation;
}

void PhotoEntity::setThumbIndex(int thumbindex)
{
	m_thumbindex = thumbindex;
}

int PhotoEntity::getThumbIndex() const
{
	return m_thumbindex;
}

void PhotoEntity::setAdditionalAttr(int additionalattr)
{
	m_additionalattr = additionalattr;
}

int PhotoEntity::getAdditionalAttr() const
{
	return m_additionalattr;
}

void PhotoEntity::setDirectory(char *dir)
{
	if (dir == NULL)
		return;

	safe_strcpy(m_directory, dir);
}

char* PhotoEntity::getDirectory()
{
	return m_directory;
}

const char* PhotoEntity::getDirectory() const
{
	return m_directory;
}

void PhotoEntity::setFilePosAndSize(FILE *fp, uint64 pos, DWORD size)
{
	m_fp = fp;
	m_offset = pos;
	m_fsize = size;
}

void PhotoEntity::setFileName(char *filename)
{
	if (filename == NULL)
		return;

	safe_strcpy(m_filename, filename);
}

char* PhotoEntity::getFileName()
{
	return m_filename;
}

const char* PhotoEntity::getFileName() const
{
	return m_filename;
}

// void PhotoEntity::setTitle(char *title)
// {
// 	if (title == NULL)
// 		return;
// 
// 	safe_strcpy(m_title, title);
// }
// 
// char* PhotoEntity::getTitle()
// {
// 	return m_title;
// }
// 
// const char* PhotoEntity::getTitle() const
// {
// 	return m_title;
// }

void PhotoEntity::setUUID(const CUuid& uuid)
{
	m_uuid = uuid;
}

CUuid& PhotoEntity::getUUID()
{
	return m_uuid;
}

const CUuid& PhotoEntity::getUUID() const
{
	return m_uuid;
}

void PhotoEntity::setModifDate(uint64_t modif_date)
{
	m_modifDate = modif_date;
}

uint64_t PhotoEntity::getModifDate() const
{
	return m_modifDate;
}

plist_t PhotoEntity::getPlist() const
{
	if (m_directory == NULL || m_filename == NULL)
		return NULL;

	plist_t rootNode = plist_new_dict();

	plist_dict_insert_item(rootNode, "pk", plist_new_uint(m_pk));
	plist_dict_insert_item(rootNode, "kind", plist_new_uint(m_kind));
	plist_dict_insert_item(rootNode, "width", plist_new_uint(m_width));
	plist_dict_insert_item(rootNode, "height", plist_new_uint(m_height));
	plist_dict_insert_item(rootNode, "orientation", plist_new_uint(m_orientation));
	plist_dict_insert_item(rootNode, "thumbindex", plist_new_uint(m_thumbindex));
	plist_dict_insert_item(rootNode, "additionalattr", plist_new_uint(m_additionalattr));
	plist_dict_insert_item(rootNode, "directory", plist_new_string(m_directory));
	plist_dict_insert_item(rootNode, "filename", plist_new_string(m_filename));
//	plist_dict_insert_item(rootNode, "title", plist_new_string(m_title));
	plist_dict_insert_item(rootNode, "uuid", m_uuid.getPlist());
	plist_dict_insert_item(rootNode, "modificationDate", plist_new_uint(m_modifDate));

	return rootNode;
}

bool PhotoEntity::Load(plist_t root)
{
	char *pBuf = NULL;
	if (root == NULL)
		return false;

	plist_t child = plist_dict_get_item(root, "pk");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_pk);

	child = plist_dict_get_item(root, "kind");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_kind);

	child = plist_dict_get_item(root, "width");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_width);

	child = plist_dict_get_item(root, "height");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_height);

	child = plist_dict_get_item(root, "orientation");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_orientation);

	child = plist_dict_get_item(root, "thumbindex");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_thumbindex);

	child = plist_dict_get_item(root, "additionalattr");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_additionalattr);

	child = plist_dict_get_item(root, "directory");
	if (child == NULL)
		return false;

	plist_get_string_val(child, (char**)&m_directory);

	child = plist_dict_get_item(root, "filename");
	if (child == NULL)
		return false;

	plist_get_string_val(child, (char**)&m_filename);

// 	child = plist_dict_get_item(root, "title");
// 	if (child == NULL)
// 		return false;
// 
// 	plist_get_string_val(child, &pBuf);
// 	safe_strcpy(m_title, pBuf);
// 	SAFE_FREE(pBuf);

	child = plist_dict_get_item(root, "uuid");
	if (child == NULL)
		return false;

	plist_get_string_val(child, &pBuf);
	m_uuid.set(pBuf);
	SAFE_FREE(pBuf);

	child = plist_dict_get_item(root, "modificationDate");
	if (child == NULL)
		return false;

	plist_get_uint_val(child, (uint64_t*)&m_modifDate);

	return true;
}
/* ====================================================================================== */


/* ============================      Album Entity class       =========================== */
AlbumEntity::AlbumEntity()
{
	m_pk = 0;
	m_cachedcount = 0;
	m_cachedvideoscount = 0;
	m_kind = 0;
	memset(m_title, 0, MAX_PATH);
}

AlbumEntity::~AlbumEntity() 
{
	m_arrPhotos.clear();
}

void AlbumEntity::setPK(int pk)
{
	m_pk = pk;
}

int AlbumEntity::getPK() const
{
	return m_pk;
}

void AlbumEntity::setCachedCount(int cached_count)
{
	m_cachedcount = cached_count;
}

int AlbumEntity::getCachedCount() const
{
	return m_cachedcount;
}

unsigned int AlbumEntity::getPhotosCount() const
{
	return (unsigned int)m_arrPhotos.size();
}

void AlbumEntity::setVideoCount(int video_count)
{
	m_cachedvideoscount = video_count;
}

int AlbumEntity::getVideoCount() const
{
	return m_cachedvideoscount;
}

void AlbumEntity::setKind(int kind)
{
	m_kind = kind;
}

int AlbumEntity::getKind() const
{
	return m_kind;
}

void AlbumEntity::setTitle(char *title)
{
	if (title == NULL)
		return;

	safe_strcpy(m_title, title);
}

char* AlbumEntity::getTitle()
{
	return m_title;
}

const char* AlbumEntity::getTitle() const
{
	return m_title;
}

void AlbumEntity::setUuid(const CUuid& uuid)
{
	m_uuid = uuid;
}

CUuid& AlbumEntity::getUuid()
{
	return m_uuid;
}

const CUuid& AlbumEntity::getUuid() const
{
	return m_uuid;
}

void AlbumEntity::AddPhoto(const CUuid& info)
{
	m_arrPhotos.push_back(info);
}

bool AlbumEntity::InsertPhoto(uint32_t index, const CUuid& info)
{
	if (index < 0 || index >= m_arrPhotos.size())
		return false;

	m_arrPhotos.insert(m_arrPhotos.begin() + index, info);
	return true;
}

CUuid& AlbumEntity::GetPhoto(int inIndex)
{
	return m_arrPhotos[inIndex];
}

const CUuid& AlbumEntity::GetPhoto(int inIndex) const
{
	return m_arrPhotos[inIndex];
}

bool AlbumEntity::DeletePhoto(int inIndex)
{
	if (inIndex < 0 || inIndex >= (int)m_arrPhotos.size())
		return false;

	m_arrPhotos.erase(m_arrPhotos.begin() + inIndex);
	m_cachedcount = m_cachedvideoscount + m_arrPhotos.size();
	return true;
}

bool AlbumEntity::DeleteAllPhotos()
{
	m_arrPhotos.clear();
	m_cachedcount = m_cachedvideoscount;
	return true;
}

bool AlbumEntity::IsContain(const CUuid& uuid)
{
#if 0
	bool bContain = false;

	for (uint32_t i = 0; i < m_arrPhotos.size(); i++)
	{
		if (m_arrPhotos[i] == uuid)
		{
			bContain = true;
			break;
		}
	}

	return bContain;
#else
	vector<CUuid>::iterator iter = find(m_arrPhotos.begin(), m_arrPhotos.end(), uuid);
	return iter != m_arrPhotos.end();
#endif
}

plist_t AlbumEntity::getPlist() const
{
	plist_t rootNode = plist_new_dict();

	plist_dict_insert_item(rootNode, "primary key", plist_new_uint(m_pk));
	plist_dict_insert_item(rootNode, "cached count", plist_new_uint(m_cachedcount));
	plist_dict_insert_item(rootNode, "cached video count", plist_new_uint(m_cachedvideoscount));
	plist_dict_insert_item(rootNode, "kind", plist_new_uint(m_kind));
	plist_dict_insert_item(rootNode, "title", plist_new_string(m_title));
	plist_dict_insert_item(rootNode, "uuid", m_uuid.getPlist());

	plist_t photoArray = plist_new_array();
	for (uint32_t i = 0; i < m_arrPhotos.size(); i++)
	{
		plist_t childNode = m_arrPhotos[i].getPlist();
		if (childNode == NULL)
			continue;
		plist_array_append_item(photoArray, childNode);
	}
	plist_dict_insert_item(rootNode, "photo uuids", photoArray);

	return rootNode;
}

bool AlbumEntity::Load(plist_t root)
{
	if (root == NULL)
		return false;

	char *pBuf = NULL;
	plist_t child = plist_dict_get_item(root, "primary key"), grandChild = NULL;
	if (child == NULL)
		return false;
	plist_get_uint_val(child, (uint64_t*)&m_pk);

	child = plist_dict_get_item(root, "cached count");
	if (child == NULL)
		return false;
	plist_get_uint_val(child, (uint64_t*)&m_cachedcount);

	child = plist_dict_get_item(root, "cached video count");
	if (child == NULL)
		return false;
	plist_get_uint_val(child, (uint64_t*)&m_cachedvideoscount);

	child = plist_dict_get_item(root, "kind");
	if (child == NULL)
		return false;
	plist_get_uint_val(child, (uint64_t*)&m_kind);

	child = plist_dict_get_item(root, "title");
	if (child == NULL)
		return false;

	memset(m_title, 0, sizeof(m_title));
	char *ptmpbuf = NULL;
	plist_get_string_val(child, &ptmpbuf);
	safe_strcpy(m_title, ptmpbuf);

	child = plist_dict_get_item(root, "uuid");
	if (child == NULL)
		return false;
	m_uuid.loadData(child);

	child = plist_dict_get_item(root, "photo uuids");
	if (child == NULL)
		return false;
	uint32_t nSize = plist_array_get_size(child);
	for (uint32_t i = 0; i < nSize; i++)
	{
		grandChild = plist_array_get_item(child, i);

		SAFE_DELETE(pBuf)

		plist_get_string_val(grandChild, &pBuf);
		if (pBuf == NULL)
			continue;
		m_arrPhotos.push_back(CUuid(pBuf));
	}

	return true;
}
/* ====================================================================================== */


/* =============================     Photo Data class     =============================== */
PhotoData::PhotoData()
{

}

PhotoData::~PhotoData()
{

}

void PhotoData::Init()
{

}

void PhotoData::Uninit()
{

}

void PhotoData::AddEntity(plist_t plist)
{

}

bool PhotoData::LoadData(plist_t rootNode)
{
	if (rootNode == NULL)
		return false;

	bool bSuccess = false;

	plist_t photo_list = plist_dict_get_item(rootNode, "Photos");
	plist_t album_list = plist_dict_get_item(rootNode, "Albums");

	uint32_t nSize = 0;

	if (photo_list == NULL || album_list == NULL)
	{
		bSuccess = false;
	}
	else
	{
		if (plist_get_node_type(photo_list) != PLIST_ARRAY)
			bSuccess = false;
		else
		{
			nSize = plist_array_get_size(photo_list);
			for (uint32_t i = 0; i < nSize; i++)
			{
				PhotoEntity photoEntity;
				photoEntity.Load(plist_array_get_item(photo_list, i));
				m_arrPhotos.push_back(photoEntity);
			}

			if (plist_get_node_type(album_list) != PLIST_ARRAY)
				bSuccess = false;
			else
			{
				nSize = plist_array_get_size(album_list);
				for (uint32_t i = 0; i < nSize; i++)
				{
					AlbumEntity albumEntity;
					albumEntity.Load(plist_array_get_item(album_list, i));
					m_arrAlbums.push_back(albumEntity);
				}
			}
		}
	}

	return bSuccess;
}

plist_t PhotoData::getPlist()
{
	plist_t rootNode = plist_new_dict();


	if (!m_arrPhotos.empty())
	{
		plist_t childNode = plist_new_array();
		for (uint32_t i = 0; i < m_arrPhotos.size(); i++)
		{
			plist_array_append_item(childNode, m_arrPhotos[i].getPlist());
		}
		plist_dict_insert_item(rootNode, "Photos", childNode);
	}

	if (!m_arrAlbums.empty())
	{
		plist_t childNode = plist_new_array();
		for (uint32_t i = 0; i < m_arrAlbums.size(); i++)
		{
			plist_array_append_item(childNode, m_arrAlbums[i].getPlist());
		}
		plist_dict_insert_item(rootNode, "Albums", childNode);
	}


	return rootNode;
}

uint32_t PhotoData::getCount() const
{
	return m_arrPhotos.size();
}


/* ====================================================================================== */
