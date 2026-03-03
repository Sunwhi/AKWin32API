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

CScene_Start::CScene_Start()
{
}

CScene_Start::~CScene_Start()
{
}

void CScene_Start::Enter()
{
	// Player Object 추가
	Vec2 vPos(640.f, 600.f);
	Vec2 vScale(50.f, 50.f);
	CPlayer* pPlayer = new CPlayer(vPos, vScale);
	pPlayer->AddComponent(new CTexComponent(pPlayer, L"PlayerTex", L"texture\\naruto.bmp", RGB(144, 176, 216)));
	pPlayer->AddComponent(new CSpreadShoot(pPlayer, GROUP_TYPE::P_MISSILE, 1, 0.f, 400.f));
	pPlayer->AddComponent(new CPlayerController(pPlayer, 200.f));
	AddObject(pPlayer, GROUP_TYPE::PLAYER);


	// Monster Object 추가
	vPos = Vec2(640.f, 200.f);
	vScale = Vec2(50.f, 50.f);
	Vec2 vCenterPos(640.f, 0.f);
	CMonsterFactory::CreateMonster(MON_TYPE::LR, vPos, vScale, vCenterPos);
	//CMonster* pLRMonster = new CMonster(vPos, vScale);
	//pLRMonster->AddComponent(new CLRComponent(pLRMonster, vCenterPos, 100.f, 100.f, 1.f));
	//pLRMonster->AddComponent(new CTexComponent(pLRMonster, L"LRMonster", L"texture\\sasuke.bmp", RGB(144, 176, 216)));
	//pLRMonster->AddComponent(new CSpreadShoot(pLRMonster, GROUP_TYPE::M_MISSILE, 3, 15.f, 400.f));
	//AddObject(pLRMonster, GROUP_TYPE::MONSTER);


	vPos = Vec2(640.f, 320.f);
	vScale = Vec2(50.f, 50.f);
	vCenterPos = Vec2(0.f, 200.f);
	CMonsterFactory::CreateMonster(MON_TYPE::WAVE, vPos, vScale, vCenterPos);
	/*CMonster* pWaveMonster = new CMonster(vPos,vScale);
	pWaveMonster->AddComponent(new CWaveComponent(pWaveMonster, vCenterPos, 100.f, 100.f, 1.f));
	pWaveMonster->AddComponent(new CTexComponent(pWaveMonster, L"WaveMonster", L"texture\\sasukemon.bmp", RGB(32, 168, 48)));
	pWaveMonster->AddComponent(new CSpreadShoot(pWaveMonster, GROUP_TYPE::M_MISSILE, 1, 0.f, 500.f));
	AddObject(pWaveMonster, GROUP_TYPE::MONSTER);*/


	vPos = Vec2(640.f, 200.f);
	vScale = Vec2(50.f, 50.f);
	vCenterPos = Vec2(320.f, 320.f);
	CMonsterFactory::CreateMonster(MON_TYPE::CIRCLE, vPos, vScale, vCenterPos);
	//CMonster* pCircleMonster = new CMonster(vPos, vScale);
	//pCircleMonster->AddComponent(new CCircleComponent(pCircleMonster, vCenterPos, 75.f, 100.f, 1.f));
	//pCircleMonster->AddComponent(new CTexComponent(pCircleMonster, L"CircleMonster", L"texture\\sasukegrow.bmp", RGB(128, 128, 255)));
	//pCircleMonster->AddComponent(new CSpreadShoot(pCircleMonster, GROUP_TYPE::M_MISSILE, 5, 20.f, 300.f));
	//AddObject(pCircleMonster, GROUP_TYPE::MONSTER);
}

void CScene_Start::Exit()
{
}
