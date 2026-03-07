#include "pch.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CComponent.h"

CObject::CObject()
	: m_vPos{}, m_vScale{}, m_vComponent{}, 
	  m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup {
}
{
}

CObject::CObject(Vec2 _vPos, Vec2 _vScale)
	: m_vPos{ _vPos }, m_vScale{ _vScale }, 
	  m_vComponent{}, m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup{}
{
}

CObject::~CObject()
{
	for (int i = 0; i < m_vComponent.size(); i++)
	{
		delete m_vComponent[i];
	}
}

void CObject::AddComponent(CComponent* _pComponent)
{
	m_vComponent.push_back(_pComponent);
}

void CObject::update()
{
	for (int i = 0; i < m_vComponent.size(); i++)
	{
		m_vComponent[i]->update();
	}
}

void CObject::finalupdate()
{
	for (size_t i = 0; i < m_vComponent.size(); i++)
	{
		m_vComponent[i]->finalupdate();
	}
}

void CObject::render(HDC _dc)
{
	for (int i = 0; i < m_vComponent.size(); i++)
	{
		m_vComponent[i]->render(_dc);
	}
}

void CObject::DeleteObj()
{
	EvDeleteObject(this);
}

void CObject::OnSceneEnter()
{
	for (size_t i = 0; i < m_vComponent.size(); i++)
	{
		m_vComponent[i]->OnSceneEnter();
	}
}