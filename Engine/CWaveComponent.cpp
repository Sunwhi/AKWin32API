#include "pch.h"
#include "CWaveComponent.h"
#include "CTimeMgr.h"
#include "CMonster.h"

CWaveComponent::CWaveComponent(CObject* _pOwner, Vec2 _vCenterPos, float _fAmplitude, float _fSpeed, float _fDir)
	: CMovementComponent(_pOwner, COMP_TYPE::MOVEMENT, _fSpeed, _fDir),
	  m_fAmplitude{ _fAmplitude },
	  m_vCenterPos{ _vCenterPos }
{
}

CWaveComponent::~CWaveComponent()
{
}

void CWaveComponent::update()
{	
	m_fElapsedTime += fDT;
	float fXpos = m_fElapsedTime * m_fSpeed;

	Vec2 vPos;
	vPos.x = fXpos;
	vPos.y = m_vCenterPos.y - m_fAmplitude * (float)sin(fXpos * PI / 180);
	m_pOwner->SetPos(vPos);

}

CComponent* CWaveComponent::Clone()
{
	return new CWaveComponent(*this);
}
