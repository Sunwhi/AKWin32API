#include "pch.h"
//#include "CSpawnComponent.h"
//#include "CTimeMgr.h"
//#include "CMonsterFactory.h"
//#include "CObject.h"
//#include "CSceneMgr.h"
//#include "CScene.h"
//#include "CMonster.h"
//
//void CSpawnComponent::update()
//{
//	m_fElapsedTime += fDT;
//
//	if (m_fElapsedTime > 1.f)
//	{
//		if(m_iCurNum < m_iMaxNum)
//		{
//			m_iCurNum++;
//
//			CMonster* pMon = CMonsterFactory::CreateMonster(m_eMonType, m_pOwner->GetPos(), m_pOwner->GetScale(), m_vCenterPos);
//			//CSceneMgr::GetInstance()->GetCurScene()->AddObject(pMon, GROUP_TYPE::MONSTER);
//			EvCreateObject(pMon, GROUP_TYPE::MONSTER);
//		}
//		m_fElapsedTime = 0.f; 
//	}
//}
//
//CComponent* CSpawnComponent::Clone()
//{
//	return new CSpawnComponent(*this);
//}
//
//CSpawnComponent::CSpawnComponent(CObject* _pOwner, MON_TYPE _eType, Vec2 _vCenterPos, int _iMaxNum)
//	: CComponent(_pOwner, COMP_TYPE::SPAWN), m_eMonType{ _eType },
//	  m_fElapsedTime{ 0.f }, m_vCenterPos{ _vCenterPos },
//	  m_iCurNum{ 0 }, m_iMaxNum{_iMaxNum}
//{
//}
//
//CSpawnComponent::~CSpawnComponent()
//{
//}
