#include "pch.h"
#include "CCircleComponent.h"
#include "CMonster.h"
#include "CTimeMgr.h"

CCircleComponent::CCircleComponent(float _Radius)
	: m_fTime{ 0 },
	  m_fRadius{ _Radius },
	  m_bClockWise{ 0 },
	  m_dAcc{ 0 },
	  m_fOverAngle{ 0 }
{
}

CCircleComponent::~CCircleComponent()
{
}

void CCircleComponent::update(CMonster* _pMon)
{
	Vec2 vCurPos = _pMon->GetPos();
	Vec2 vCenterPos = _pMon->GetCenterPos();

	float fCircleXPos = 0;
	float fCircleYPos = 0;

	float fTime = m_fTime;
	fTime += fDT;


	float angle = fTime * _pMon->GetSpeed();
	
	// 다음 프레임에 360도를 오버한 각도만큼 angle에 추가
	if (m_fOverAngle != 0)
	{
		angle += m_fOverAngle;
		m_fOverAngle = 0;
	}
	// 360도를 오버했다면 그 차이 만큼을 m_fOverAngle에 저장
	if (angle > 360.f)
	{
		m_fOverAngle = angle - 360.f;
		fTime = 0;
	}
	m_fTime = fTime;


	if (!m_bClockWise)
	{
		angle *= -1;
	}

	fCircleXPos = m_fRadius * (float)cos(angle * PI / 180);
	fCircleYPos = m_fRadius * (float)sin(angle * PI / 180);

	vCurPos.x = vCenterPos.x + fCircleXPos;
	vCurPos.y = vCenterPos.y + fCircleYPos;

	_pMon->SetPos(vCurPos);

	/// 미사일 발사
	/*m_dAcc += DT;

	if (m_dAcc > 0.5f)
	{
		CreateMissile();
		m_dAcc = 0;
	}*/
}
