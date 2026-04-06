#include "pch.h"
#include "CLRComponent.h"
#include "CMonster.h"
#include "CTimeMgr.h"
#include "CObject.h"
#include "CMovementComponent.h"

CLRComponent::CLRComponent(CObject* _pOwner, Vec2 _vCenterPos, float _fMaxDist, float _fSpeed, float _fDir)
	: CMovementComponent(_pOwner, COMP_TYPE::MOVEMENT, _fSpeed, _fDir), m_fMaxDistance{ _fMaxDist }, m_vCenterPos{_vCenterPos}
{
}

CLRComponent::~CLRComponent()
{
}

void CLRComponent::update()
{
	Vec2 vCurPos = m_pOwner->GetPos();

	float fDiff = abs(m_vCenterPos.x - vCurPos.x) - m_fMaxDistance;
	// 최대 이동거리 넘어섰는지 확인
	if (fDiff >= 0.f)
	{
		// 방향 변경
		m_fDir *= -1;

		vCurPos.x += fDiff * m_fDir;
	}

	// 진행 방향으로 1초당 m_fSpeed만큼 이동
	vCurPos.x += m_fSpeed * m_fDir * fDT;

	m_pOwner->SetPos(vCurPos);
}

CComponent* CLRComponent::Clone()
{
	return new CLRComponent(*this);
}
