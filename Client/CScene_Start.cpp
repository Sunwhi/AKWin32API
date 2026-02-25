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

CScene_Start::CScene_Start()
{
}

CScene_Start::~CScene_Start()
{
}

void CScene_Start::Enter()
{
	// Player Object 추가
	CObject* pObjPlayer = new CPlayer;

	pObjPlayer->SetPos(Vec2(640.f, 600.f));
	pObjPlayer->SetScale(Vec2(60, 60));

	AddObject(pObjPlayer, GROUP_TYPE::PLAYER);


	// Monster Object 추가
	Vec2 vPos(640.f, 200.f);
	Vec2 vScale(50.f, 50.f);
	Vec2 vCenterPos(640.f, 0.f);
	CMonster* pLRMonster = new CMonster(vPos, vScale, vCenterPos, 200.f);
	pLRMonster->SetMoveComponent(new CLRComponent(100.f, 1.f));
	pLRMonster->SetRenderComponent(new CTexComponent(L"LRMonster",L"texture\\sasuke.bmp", RGB(144, 176, 216)));
	AddObject(pLRMonster, GROUP_TYPE::MONSTER);

	/*Vec2 vRandomPos;
	vRandomPos.x = CRandomMgr::GetInstance()->GetFloat(100.f, 1200.f);
	vRandomPos.y = CRandomMgr::GetInstance()->GetFloat(50.f, 100.f);
	CMonsterLR* pLRMonster = new CMonsterLR;
	pLRMonster->SetPos(vRandomPos);
	pLRMonster->SetScale(Vec2(50.f, 50.f));
	pLRMonster->SetCenterPos(pLRMonster->GetPos());
	pLRMonster->SetSpeed(100.f);
	pLRMonster->SetInfo(1, 100.f);*/


	/*CMonster* pWMonster = new CMonsterWave;
	pWMonster->SetPos(Vec2(640.f, 360.f));
	pWMonster->SetScale(Vec2(40.f, 40.f));
	pWMonster->SetSpeed(200.f);
	AddObject(pWMonster, GROUP_TYPE::MONSTER);*/
	vPos = Vec2(640.f, 320.f);
	vScale = Vec2(50.f, 50.f);
	vCenterPos = Vec2(0.f, 200.f);
	CMonster* pWaveMonster = new CMonster(vPos,vScale,vCenterPos, 100.f);
	pWaveMonster->SetMoveComponent(new CWaveComponent(100.f));
	pWaveMonster->SetRenderComponent(new CTexComponent(L"WaveMonster", L"texture\\sasukemon.bmp", RGB(32, 168, 48)));
	AddObject(pWaveMonster, GROUP_TYPE::MONSTER);
	/*CMonsterCircle* pCMonster = new CMonsterCircle;
	pCMonster->SetPos(Vec2(640.f, 360.f));
	pCMonster->SetScale(Vec2(40.f, 40.f));
	pCMonster->SetCenterPos(Vec2(320.f, 300.f));
	pCMonster->SetSpeed(200.f);
	pCMonster->SetClockWise(true);
	AddObject(pCMonster, GROUP_TYPE::MONSTER);

	pCMonster = new CMonsterCircle;
	pCMonster->SetPos(Vec2(640.f, 360.f));
	pCMonster->SetScale(Vec2(40.f, 40.f));
	pCMonster->SetCenterPos(Vec2(960.f, 300.f));
	pCMonster->SetSpeed(200.f);
	pCMonster->SetClockWise(false);
	AddObject(pCMonster, GROUP_TYPE::MONSTER);*/
	vPos = Vec2(640.f, 200.f);
	vScale = Vec2(50.f, 50.f);
	vCenterPos = Vec2(320.f, 320.f);
	CMonster* pCircleMonster = new CMonster(vPos, vScale, vCenterPos, 200.f);
	pCircleMonster->SetMoveComponent(new CCircleComponent(75.f));
	pCircleMonster->SetRenderComponent(new CTexComponent(L"CircleMonster", L"texture\\sasukegrow.bmp", RGB(128, 128, 255)));
	AddObject(pCircleMonster, GROUP_TYPE::MONSTER);
}

void CScene_Start::Exit()
{
}

