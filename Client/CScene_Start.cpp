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
#include "CCollider.h"
#include "CCollisionMgr.h"
#include "CSceneMgr.h"
#include "CKeyMgr.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CCamera.h"
#include "CGameObject.h"

CScene_Start::CScene_Start()
{
}

CScene_Start::~CScene_Start()
{
}

void CScene_Start::update()
{
	CScene::update();

	if (KEY_TAP(KEY::ENTER))
	{
		EvChangeScene(SCENE_TYPE::TOOL);
	}

	if (KEY_TAP(KEY::LBTN))
	{
		Vec2 vMousePos = MOUSE_POS;
		Vec2 vLookAt = CCamera::GetInstance()->GetRealPos(vMousePos);
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
}

void CScene_Start::Enter()
{
	CCore::GetInstance()->DivideMenu();

	if (!LoadStoredObj())
	{
		// Player Object 추가
		Vec2 vPos(640.f, 600.f);
		Vec2 vScale(50.f, 50.f);
		CPlayer* pPlayer = new CPlayer(vPos, vScale);
		//CCamera::GetInstance()->SetTarget(pPlayer);
	}

	
	m_tSpawnerInfo arrInfo[] =
	{
		{MON_TYPE::FIX, Vec2(640.f, 300.f), Vec2(), 1},
		{MON_TYPE::FIX, Vec2(640.f, 340.f), Vec2(), 1},
		{MON_TYPE::WAVE, Vec2(), Vec2(-25.f,200.f), 3},
		{MON_TYPE::LR, Vec2(0.f,200.f), Vec2(640.f, 0.f), 1},
		{MON_TYPE::CIRCLE, Vec2(), Vec2(320.f, 320.f), 2},
		{MON_TYPE::CIRCLE, Vec2(), Vec2(960.f, 320.f), 2},
	};

	for (int i = 0; i < sizeof(arrInfo) / sizeof(m_tSpawnerInfo); i++)
	{
		CObject* pSpawner = new CGameObject(arrInfo[i].vPos, Vec2(50.f, 50.f));
		pSpawner->AddComponent(new CSpawnComponent(pSpawner, arrInfo[i].eMonType, arrInfo[i].vCenterPos, arrInfo[i].iMaxNum));
		EvCreateObject(pSpawner, GROUP_TYPE::SPAWNER);
		//AddObject(pSpawner, GROUP_TYPE::SPAWNER);
	}

	// 충돌 지정
	// Player그룹과 Monster그룹 간의 충돌체크
	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MONSTER);
	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::P_MISSILE, GROUP_TYPE::MONSTER);

	// Camera LookAt 지정
	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vInitLook = vResolution / 2;
	CCamera::GetInstance()->SetLookAt(vInitLook);
	CCamera::GetInstance()->SetCurLookAt(vInitLook);
	CCamera::GetInstance()->SetPrevLookAt(vInitLook);

	CCamera::GetInstance()->FadeIn(1.f);
	CCamera::GetInstance()->FadeOut(1.f);
	CCamera::GetInstance()->FadeIn(1.f);
}

void CScene_Start::Exit()
{
	StoreLoadObj();
	DeleteObjSceneChange();
	CCollisionMgr::GetInstance()->Reset();
}
