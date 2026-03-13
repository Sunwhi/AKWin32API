#include "pch.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CComponent.h"
#include "CUI.h"

CObject::CObject()
	: m_vPos{}, m_vScale{}, m_vecComponent{}, 
	  m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup {},
	  m_strName{}
{
}

CObject::CObject(Vec2 _vPos, Vec2 _vScale)
	: m_vPos{ _vPos }, m_vScale{ _vScale }, 
	  m_vecComponent{}, m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup{},
	  m_strName{}
{
}

CObject::CObject(const CObject& _origin)
	: m_vPos{ _origin.m_vPos }, m_vScale{ _origin.m_vScale },
	m_bIsAlive{ true }, m_bPersistent{ _origin.m_bPersistent },
	m_eGroup{ _origin.m_eGroup }, m_strName{ _origin.m_strName }
{
	for (size_t i = 0; i < _origin.m_vecComponent.size(); i++)
	{
		CComponent* pComp = _origin.m_vecComponent[i]->Clone();
		pComp->SetOwner(this);
		AddComponent(pComp);
	}
}

CObject::~CObject()
{
	for (int i = 0; i < m_vecComponent.size(); i++)
	{
		delete m_vecComponent[i];
	}
}

void CObject::AddComponent(CComponent* _pComponent)
{
	m_vecComponent.push_back(_pComponent);
}

void CObject::update()
{
	for (int i = 0; i < m_vecComponent.size(); i++)
	{
		m_vecComponent[i]->update();
	}
}

void CObject::finalupdate()
{
	for (size_t i = 0; i < m_vecComponent.size(); i++)
	{
		m_vecComponent[i]->finalupdate();
	}
}

void CObject::render(HDC _dc)
{
	for (int i = 0; i < m_vecComponent.size(); i++)
	{
		m_vecComponent[i]->render(_dc);
	}
}

void CObject::DeleteObj()
{
	EvDeleteObject(this);
}

void CObject::OnSceneEnter()
{
	for (size_t i = 0; i < m_vecComponent.size(); i++)
	{
		m_vecComponent[i]->OnSceneEnter();
	}
}