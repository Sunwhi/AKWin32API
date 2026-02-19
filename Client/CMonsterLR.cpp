#include "pch.h"
#include "CMonsterLR.h"
#include "CTimeMgr.h"
#include "CMissile.h"
#include "CSceneMgr.h"

CMonsterLR::CMonsterLR()
	: m_fMaxDistance{ 200.f },
	  m_iDir{ 1 }
{
}

CMonsterLR::~CMonsterLR()
{
}

void CMonsterLR::SetInfo(int _iDir, float _fMaxDistance)
{
	m_iDir = _iDir;
	m_fMaxDistance = _fMaxDistance;
}

void CMonsterLR::update()
{
	Vec2 vCurPos = GetPos();
	Vec2 vCenterPos = GetCenterPos();

	float fDiff = abs(vCenterPos.x - vCurPos.x) - m_fMaxDistance;
	// 최대 이동거리 넘어섰는지 확인
	if (fDiff >= 0.f)
	{
		// 방향 변경
		m_iDir *= -1;

		vCurPos.x += fDiff * m_iDir;
	}

	// 진행 방향으로 1초당 m_fSpeed만큼 이동
	vCurPos.x += GetSpeed() * m_iDir * fDT;

	SetPos(vCurPos);
	
	////////////////////////////////////////

	// 0.5초에 한번씩 발사

	static double dAcc = 0;
	dAcc += DT;

	if (dAcc > .5f)
	{
		CreateMissile();
		dAcc = 0;
	}
}

