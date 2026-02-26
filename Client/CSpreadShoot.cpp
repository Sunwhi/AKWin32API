#include "pch.h"
#include "CSpreadShoot.h"
#include "CMissileMgr.h"
#include "CMissile.h"
#include "CTimeMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"

CSpreadShoot::CSpreadShoot(int _iMissileCount, float _fTheta, float _fSpeed)
	: m_iMissileCount{ _iMissileCount },
	  m_fTheta{ _fTheta },
	  m_fSpeed{ _fSpeed }
{
	m_pCurScene = CSceneMgr::GetInstance()->GetCurScene();
}

CSpreadShoot::~CSpreadShoot()
{
}

void CSpreadShoot::CreateMissile()
{
	float fStartAngle = 0.f;

	if (m_iMissileCount % 2 == 0)
	{
		fStartAngle = BASEANGLE - ((m_iMissileCount - 1) * m_fTheta / 2);
	}
	else
	{
		fStartAngle = BASEANGLE - ((m_iMissileCount - 1) * m_fTheta / 2);
	}

	for (size_t i = 0; i < m_iMissileCount; i++)
	{
		CMissile missile = CMissileMgr::GetInstance()->GetMissile();
		missile.init(m_fTheta, Vec2(), m_fSpeed);
		m_fTheta += m_fTheta;

		m_pCurScene->AddObject(&missile, GROUP_TYPE::MISSILE);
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

