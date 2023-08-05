#include "stdafx.h"
#include "root.h"
#include "BaseClasses.h"


//---------------------------------------------
//			BaseEntity CLASS
//---------------------------------------------

BaseEntity::BaseEntity(bool bCreatedFromExe)
{
	Init();
}

BaseEntity::BaseEntity(std::string key, plist_t plist)
{
	Init();
//	Load(plist);

	m_key = _strdup(key.c_str());
}

BaseEntity::~BaseEntity()
{
	Uninit();
}

BaseEntity::BaseEntity(BaseEntity &entity)
{
	Init();
	if ( entity.GetKey() )
	{
		SAFE_DELETE(m_key);
		m_key = strdup(entity.GetKey());
	}
	if ( entity.GetEntityName() )
	{
		SAFE_DELETE(m_entityName);
		m_entityName = strdup(entity.GetEntityName());
	}
}

// void BaseEntity::Load(plist_t plist)
// {
// 
// }

void BaseEntity::Init()
{
	m_key = NULL;
	m_entityName = NULL;
}

void BaseEntity::Uninit()
{
	SAFE_DELETE(m_key);
	SAFE_DELETE(m_entityName);
}

//plist_t	BaseEntity::GetPlist()
//{
//	return NULL;
//}