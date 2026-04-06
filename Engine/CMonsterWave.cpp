#include "pch.h"
#include "CMonsterWave.h"
#include "CTimeMgr.h"
#include "CTexture.h"
#include "CResMgr.h"

CMonsterWave::CMonsterWave()
	: m_iAmplitude(100.f),
	  m_pTex{ nullptr },
	  CMonster::CMonster(Vec2(), Vec2(), Vec2(640.f, 200.f), 100.f)
{
	SetCenterPos(Vec2(0.f, 200.f));
	m_pTex = CResMgr::GetInstance()->LoadTexture(L"WaveMonster", L"texture\\sasukemon.bmp");
}

CMonsterWave::~CMonsterWave()
{
}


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
		//CreateMissile();
		dAcc = 0;
	}
}

void CMonsterWave::render(HDC _dc)
{
	int iHeight = m_pTex->Height();
	int iWidth = m_pTex->Width();

	Vec2 vPos = GetPos();

	TransparentBlt(_dc
		, (int)(vPos.x - (float)iWidth / 2), (int)(vPos.y - (float)iHeight / 2)
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0
		, iWidth, iHeight
		, RGB(32, 168, 48));
}

