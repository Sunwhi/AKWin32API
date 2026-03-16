#include "pch.h"
#include "CGameObject.h"


CGameObject::CGameObject()
{
}

CGameObject::CGameObject(Vec2 _vPos, Vec2 _vScale)
	: CObject(_vPos, _vScale)
{
}

CGameObject::CGameObject(const CGameObject& _other)
	: CObject(_other)
{
}

CGameObject::~CGameObject()
{
}

CObject* CGameObject::CloneObj()
{
	return new CGameObject(*this);
}