#include "pch.h"
#include "CMonsterCircle.h"
#include "CTimeMgr.h"

CMonsterCircle::CMonsterCircle()
	:m_fRadius{75.f},
	m_fTime{ 0 },
	m_dAcc{ 0 },
	m_bClockWise{true},
	m_fOverAngle{ 0 }
{
}
//32, 168, 48
CMonsterCircle::~CMonsterCircle()
{
}

void CMonsterCircle::update()
{
	Vec2 vCurPos = GetPos();
	Vec2 vCenterPos = GetCenterPos();
	
	float fCircleXPos = 0;
	float fCircleYPos = 0;

	float fTime = GetTime();
	fTime += fDT;


	float angle = fTime * GetSpeed();
	if (m_fOverAngle != 0)
	{
		angle += m_fOverAngle;
		m_fOverAngle = 0;
	}

	if (angle > 360.f)
	{
		m_fOverAngle = angle - 360.f;
		fTime = 0;
	}
	SetTime(fTime);


	if (!m_bClockWise)
	{
		angle *= -1;
	}

	fCircleXPos = m_fRadius * (float)cos(angle * PI / 180);
	fCircleYPos = m_fRadius * (float)sin(angle * PI / 180);

	vCurPos.x = vCenterPos.x + fCircleXPos;
	vCurPos.y = vCenterPos.y + fCircleYPos;

	SetPos(vCurPos);

	/// 미사일 발사
	m_dAcc += DT;

	if (m_dAcc > 0.5f)
	{
		CreateMissile();
		m_dAcc = 0;
	}
}