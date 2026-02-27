#include "pch.h"
#include "CSpreadShoot.h"
#include "CMissileMgr.h"
#include "CMissile.h"
#include "CTimeMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CMonster.h"
#include "CObject.h"

CSpreadShoot::CSpreadShoot(CObject* _pObj, GROUP_TYPE _eGroup, int _iMissileCount, float _fTheta, float _fSpeed)
	: m_iMissileCount{ _iMissileCount },
	  m_fTheta{ _fTheta },
	  m_fSpeed{ _fSpeed },
	  m_pShooter{ _pObj },
	  m_eGroup{ _eGroup }
{
	m_pCurScene = CSceneMgr::GetInstance()->GetCurScene();
}

CSpreadShoot::~CSpreadShoot()
{
}

void CSpreadShoot::CreateMissile()
{
	float fStartTheta = 0.f;
	float fFinalTheta = 0.f;

	if (m_iMissileCount % 2 == 0)
	{
		fStartTheta = BASEANGLE - ((m_iMissileCount - 1) * m_fTheta / 2);
	}
	else
	{
		fStartTheta = BASEANGLE - ((m_iMissileCount - 1) * m_fTheta / 2);
	}

	for (size_t i = 0; i < m_iMissileCount; i++)
	{
		fFinalTheta = fStartTheta + (m_fTheta * i);
		CMissile& missile = CMissileMgr::GetInstance()->GetMissile();
		missile.init(m_pShooter->GetPos() + m_pShooter->GetScale() / 2, Vec2(15.f,15.f), fFinalTheta, Vec2(), m_fSpeed);

		m_pCurScene->AddObject(&missile, m_eGroup);
	}
}

void CSpreadShoot::update()
{
	m_fAcc += fDT;

	if (m_fAcc > 1.f)
	{
		m_fAcc = 0;
		CreateMissile();
	}
}





