#include "pch.h"
#include "CMonsterWave.h"
#include "CTimeMgr.h"

void CMonsterWave::update()
{
	static double dTime = 0;
	dTime += DT;
	float fXpos = (float)dTime * GetSpeed();

	Vec2 vPos;
	vPos.x = fXpos;
	vPos.y = GetCenterPos().y - m_iAmplitude * (float)sin(fXpos * PI / 180);
	SetPos(vPos);

	
	static double dAcc = 0;
	dAcc += DT;
	if (dAcc >= 0.6f)
	{
		CreateMissile();
		dAcc = 0;
	}
}

CMonsterWave::CMonsterWave()
	: m_iAmplitude(100.f)
{
	SetCenterPos(Vec2(0.f, 200.f));
}

CMonsterWave::~CMonsterWave()
{
}
