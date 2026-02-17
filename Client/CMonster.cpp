#include "pch.h"
#include "CMonster.h"
#include "CTimeMgr.h"

CMonster::CMonster()
	: m_vCenterPos{ Vec2(640.f , .0f)},
	  m_fSpeed{ 100.f },
	  m_fMaxDistance{200.f},
	  m_iDir{1}
{
}

CMonster::~CMonster()
{
}

void CMonster::update()
{
	Vec2 vCurPos = GetPos();

	float fDiff = abs(m_vCenterPos.x - vCurPos.x) - m_fMaxDistance;
	// 최대 이동거리 넘어섰는지 확인
	if (fDiff >= 0.f)
	{
		// 방향 변경
		m_iDir *= -1;

		vCurPos.x += fDiff * m_iDir;
	}

	// 진행 방향으로 1초당 m_fSpeed만큼 이동
	vCurPos.x += m_fSpeed * m_iDir * fDT;

	SetPos(vCurPos);
}