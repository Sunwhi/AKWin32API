#include "pch.h"
#include "CScene_Start.h"
#include "CObject.h"
#include "CPlayer.h"
#include "CMonster.h"
#include "CCore.h"
#include "CMonsterLR.h"
#include "CRandomMgr.h"
#include "CMonsterWave.h"
#include "CMonsterCircle.h"
#include "CLRComponent.h"
#include "CTexComponent.h"
#include "CCircleComponent.h"
#include "CWaveComponent.h"
#include "CSpreadShoot.h"
#include "CPlayerController.h"
#include "CMonsterFactory.h"
#include "CSpawnComponent.h"

CScene_Start::CScene_Start()
{
}

CScene_Start::~CScene_Start()
{
}

void CScene_Start::Enter()
{
	// Player Object Ãß°¡
	Vec2 vPos(640.f, 600.f);
	Vec2 vScale(50.f, 50.f);
	CPlayer* pPlayer = new CPlayer(vPos, vScale);
	pPlayer->AddComponent(new CTexComponent(pPlayer, L"PlayerTex", L"texture\\naruto.bmp", RGB(144, 176, 216)));
	pPlayer->AddComponent(new CSpreadShoot(pPlayer, GROUP_TYPE::P_MISSILE, 1, 0.f, 400.f));
	pPlayer->AddComponent(new CPlayerController(pPlayer, 200.f));
	AddObject(pPlayer, GROUP_TYPE::PLAYER);
	
	m_tSpawnerInfo arrInfo[] =
	{
		{MON_TYPE::WAVE, Vec2(), Vec2(-25.f,200.f), 3},
		{MON_TYPE::LR, Vec2(0.f,200.f), Vec2(640.f, 0.f), 1},
		{MON_TYPE::CIRCLE, Vec2(), Vec2(320.f, 320.f), 2},
		{MON_TYPE::CIRCLE, Vec2(), Vec2(960.f, 320.f), 2},
	};

	for (int i = 0; i < sizeof(arrInfo) / sizeof(m_tSpawnerInfo); i++)
	{
		CObject* pSpawner = new CObject(arrInfo[i].vPos, Vec2(50.f, 50.f));
		pSpawner->AddComponent(new CSpawnComponent(pSpawner, arrInfo[i].eMonType, arrInfo[i].vCenterPos, arrInfo[i].iMaxNum));
		AddObject(pSpawner, GROUP_TYPE::SPAWNER);
	}
}

void CScene_Start::Exit()
{
}
