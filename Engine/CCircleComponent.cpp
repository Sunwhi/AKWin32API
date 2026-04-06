#include "pch.h"
#include "CCircleComponent.h"
#include "CMonster.h"
#include "CTimeMgr.h"
#include "CObject.h"

CCircleComponent::CCircleComponent(CObject* _pOwner, Vec2 _vCenterPos, float _Radius, float _fSpeed, float _fDir)
	: m_fTime{ 0 },
	  m_dAcc{ 0 },
	  m_fOverAngle{ 0 },
      m_fRadius{ _Radius },
	  m_vCenterPos{ _vCenterPos },
	  CMovementComponent(_pOwner, COMP_TYPE::MOVEMENT, _fSpeed, _fDir)
{
}

CCircleComponent::~CCircleComponent()
{
}

void CCircleComponent::update()
{
	Vec2 vCurPos = m_pOwner->GetPos();

	float fCircleXPos = 0;
	float fCircleYPos = 0;

	float fTime = m_fTime;
	fTime += fDT;


	float angle = fTime * m_fSpeed;
	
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


	if (!m_fDir)
	{
		angle *= -1;
	}

	fCircleXPos = m_fRadius * (float)cos(angle * PI / 180);
	fCircleYPos = m_fRadius * (float)sin(angle * PI / 180);

	vCurPos.x = m_vCenterPos.x + fCircleXPos;
	vCurPos.y = m_vCenterPos.y + fCircleYPos;

	m_pOwner->SetPos(vCurPos);
}

CComponent* CCircleComponent::Clone()
{
	return new CCircleComponent(*this);
}
