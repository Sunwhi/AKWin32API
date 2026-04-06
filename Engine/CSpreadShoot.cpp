#include "pch.h"
#include "CSpreadShoot.h"
#include "CMissileMgr.h"
#include "CMissile.h"
#include "CTimeMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CMonster.h"
#include "CObject.h"
#include "CEventMgr.h"
#include "CComponent.h"
#include "CStatComponent.h"

CSpreadShoot::CSpreadShoot(CObject* _pOwner, GROUP_TYPE _eGroup, int _iMissileCount, float _fTheta, float _fSpeed)
	: CShootComponent(_pOwner, COMP_TYPE::SHOOT),
	  m_iMissileCount{ _iMissileCount },
	  m_fTheta{ _fTheta },
	  m_fSpeed{ _fSpeed },
	  m_eMissileGroup{ _eGroup }
{
	m_pCurScene = CSceneMgr::GetInstance()->GetCurScene();
}

CSpreadShoot::~CSpreadShoot()
{
}

void CSpreadShoot::CreateMissile()
{
	if (m_eMissileGroup == GROUP_TYPE::P_MISSILE)
	{
		m_fBaseAngle = 90.f;
	}
	else if (m_eMissileGroup == GROUP_TYPE::M_MISSILE)
	{
		m_fBaseAngle = 270.f;
	}

	float fStartTheta = 0.f;
	float fFinalTheta = 0.f;

	if (m_iMissileCount % 2 == 0)
	{
		fStartTheta = m_fBaseAngle - ((m_iMissileCount - 1) * m_fTheta / 2);
	}
	else
	{
		fStartTheta = m_fBaseAngle - ((m_iMissileCount - 1) * m_fTheta / 2);
	}

	for (size_t i = 0; i < m_iMissileCount; i++)
	{
		fFinalTheta = fStartTheta + (m_fTheta * i);
		CMissile* missile = CMissileMgr::GetInstance()->GetMissile();
		missile->init(m_eMissileGroup, ((CStatComponent*)m_pOwner->GetComponent(COMP_TYPE::STAT))->GetStat().fAtt,
			m_pOwner->GetPos() + m_pOwner->GetScale() / 2, Vec2(15.f, 15.f), fFinalTheta, Vec2(), m_fSpeed);

		EvCreateObject(missile, m_eMissileGroup);
	}
}

CComponent* CSpreadShoot::Clone()
{
	return new CSpreadShoot(*this);
}

void CSpreadShoot::update()
{
	m_fAcc += fDT;

	if (m_fAcc > 1.f)
	{
		m_fAcc = 0;
		// Player 미사일이 아닐 경우에만 자동으로 미사일 생성
		if (m_eMissileGroup != GROUP_TYPE::P_MISSILE)
		{
			CreateMissile();
		}
	}
}





