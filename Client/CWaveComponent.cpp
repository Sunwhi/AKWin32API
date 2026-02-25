#include "pch.h"
#include "CWaveComponent.h"
#include "CTimeMgr.h"
#include "CMonster.h"

CWaveComponent::CWaveComponent(float _fAmplitude)
	: m_fAmplitude{ _fAmplitude }
{
}

CWaveComponent::~CWaveComponent()
{
}

void CWaveComponent::update(CMonster* _pMon)
{
	static double dTime = 0;
	dTime += fDT;
	float fXpos = (float)dTime * _pMon->GetSpeed();

	Vec2 vPos;
	vPos.x = fXpos;
	vPos.y = _pMon->GetCenterPos().y - m_fAmplitude * (float)sin(fXpos * PI / 180);
	_pMon->SetPos(vPos);


	/*static double dAcc = 0;
	dAcc += DT;
	if (dAcc >= 0.6f)
	{
		CreateMissile();
		dAcc = 0;
	}*/
}