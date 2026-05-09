#include "pch.h"
#include "CScene_Stage1.h"
#include "CScene_Tool.h"
#include "CTileMap.h"
#include "CTexture.h"
#include "CPathMgr.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CCamera.h"
#include "CCollisionMgr.h"
#include "CCore.h"
#include "CResMgr.h"
#include "CPrefab.h"
#include "CStateMachine.h"

CScene_Stage1::CScene_Stage1()
	: CScene(SCENE_TYPE::STAGE_01), m_pTileMap{nullptr}, m_pPlayer{nullptr}
{
}

CScene_Stage1::~CScene_Stage1()
{
}

void CScene_Stage1::update()
{
	CScene::update();

	if (KEY_HOLD(KEY::LEFT))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x -= 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::UP))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y -= 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::RIGHT))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x += 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::DOWN))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y += 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}

	if (KEY_TAP(KEY::T))
	{
		EvChangeScene(SCENE_TYPE::TOOL);
	}
}

void CScene_Stage1::render(HDC _dc)
{
	CScene::render(_dc);
}

void CScene_Stage1::Enter()
{
	// 카메라 세팅
	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vInitLook = Vec2(500, 1000);
	CCamera::GetInstance()->SetLookAt(vInitLook);
	CCamera::GetInstance()->SetCurLookAt(vInitLook);


	// TileMap 추가
	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	//strPath += L"tilemap\\stage01";

	FILE* pFile = nullptr;
	m_pTileMap = new CTileMap();
	m_pTileMap->LoadTMData(L"tilemap\\stage01");
	m_pTileMap->SetPos(Vec2(0.f, 0.f));
	AddObject(m_pTileMap, GROUP_TYPE::TILEMAP);


	// Player 추가
	CPrefab* pPlayerPrefab = CResMgr::GetInstance()->LoadPrefab(L"player_prefab");

	CObject* pPlayer = pPlayerPrefab->Instantiate();
	//m_pPlayer = new CPlayer(Vec2(0.f,0.f), Vec2(30.f,30.f));
	AddObject(pPlayer, GROUP_TYPE::PLAYER);

	//CStateMachine* pFSM = (CStateMachine*)pPlayer->GetComponent(COMP_TYPE::FSM);
	//pFSM->SetCurState(L"player_idle");
}

void CScene_Stage1::Exit()
{
}
