#include "pch.h"
#include "CLRComponent.h"
#include "CMonster.h"
#include "CTimeMgr.h"

CLRComponent::CLRComponent(float _fMaxDist, float _fDir)
	: m_fMaxDistance{ _fMaxDist }, m_fDir{ _fDir }
{
}

CLRComponent::~CLRComponent()
{
}

void CLRComponent::update(CMonster* _pMon)
{
	Vec2 vCurPos = _pMon->GetPos();
	Vec2 vCenterPos = _pMon->GetCenterPos();
	float fSpeed = _pMon->GetSpeed();

	float fDiff = abs(vCenterPos.x - vCurPos.x) - m_fMaxDistance;
	// 최대 이동거리 넘어섰는지 확인
	if (fDiff >= 0.f)
	{
		// 방향 변경
		m_fDir *= -1;

		vCurPos.x += fDiff * m_fDir;
	}

	// 진행 방향으로 1초당 m_fSpeed만큼 이동
	vCurPos.x += fSpeed * m_fDir * fDT;

	_pMon->SetPos(vCurPos);

	////////////////////////////////////////

	//// 0.5초에 한번씩 발사

	//static double dAcc = 0;
	//dAcc += DT;

	//if (dAcc > .5f)
	//{
	//	CreateMissile();
	//	dAcc = 0;
	//}
}
