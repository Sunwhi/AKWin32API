#include "pch.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CComponent.h"
#include "CUI.h"

CObject::CObject()
	: m_vPos{}, m_vScale{}, m_arrComp{},
	  m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup {},
	  m_strName{}
{
}

CObject::CObject(Vec2 _vPos, Vec2 _vScale)
	: m_vPos{ _vPos }, m_vScale{ _vScale }, 
	m_arrComp{}, m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup{},
	  m_strName{}
{
}

CObject::CObject(const CObject& _origin)
	: m_vPos{ _origin.m_vPos }, m_vScale{ _origin.m_vScale },
	m_bIsAlive{ true }, m_bPersistent{ _origin.m_bPersistent },
	m_eGroup{ _origin.m_eGroup }, m_strName{ _origin.m_strName }
{
	for (size_t i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		CComponent* pComp;
		size_t size =_origin.m_arrComp[i].size();

		if (size == 1)
		{
			pComp = _origin.m_arrComp[i][0]->Clone();
			pComp->SetOwner(this);
			AddComponent(pComp);
		}
		else if (size > 1)
		{
			vector<CComponent*> vecComp = _origin.m_arrComp[i];
			for (size_t j = 0; j < vecComp.size(); j++)
			{
				pComp = vecComp[j]->Clone();
				pComp->SetOwner(this);
				AddComponent(pComp);
			}
		}
		
	}
}

CObject::~CObject()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++) 
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			delete vecComp[j];
		}
	}
}

void CObject::AddComponent(CComponent* _pComponent)
{
	m_arrComp[(UINT)_pComponent->GetType()].push_back(_pComponent);
}

void CObject::update()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->update();
		}
	}
}

void CObject::finalupdate()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->finalupdate();
		}
	}
}

void CObject::render(HDC _dc)
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->render(_dc);
		}
	}
}

void CObject::DeleteObj()
{
	EvDeleteObject(this);
}

void CObject::OnSceneEnter()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->OnSceneEnter();
		}
	}
}