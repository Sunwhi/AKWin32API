//#include "pch.h"
//#include "CPlayer.h"
//#include "CTimeMgr.h"
//#include "CKeyMgr.h"
//#include "CMissile.h"
//#include "CScene.h"
//#include "CSceneMgr.h"
//#include "CPlayerMissile.h"
//#include "CTexture.h"
//#include "CPathMgr.h"
//#include "CCore.h"
//#include "CResMgr.h"
//#include "CShootComponent.h"
//#include "CObject.h"
//#include "CTexComponent.h"
//#include "CSpreadShoot.h"
//#include "CPlayerController.h"
//#include "CCollider.h"
//#include "CAnimator.h"
//#include "CAnimation.h"
//#include "CStatComponent.h"
//#include "CRigidBody.h"
//#include "CStateMachine.h"
//#include "CPlayerIdleState.h"
//#include "CPlayerRunState.h"
//#include "CPlayerJumpState.h"
//#include "CGravity.h"
//#include "CTileMap.h"
//#include "CPlayerLandState.h"
//#include "CRunToIdleState.h"
//#include "CIdleToRunState.h"
//#include "CPlayerRollState.h"
//
//CPlayer::CPlayer(Vec2 _vPos, Vec2 _vScale)
//	: CObject(_vPos, _vScale)
//{
//	SetPos(Vec2(50.f, 0.f));
//
//	DontDestroyOnLoad();
//	SetName(L"Player");
//
//	AddComponent(new CPlayerScript());
//	
//	CCollider* pColl = new CCollider();
//	pColl->SetOffsetPos(Vec2(0.f, 0.f));
//	pColl->SetScale(Vec2(35.f, 40.f));
//	AddComponent(pColl);
//	
//
//	CAnimator* pAnimator = new CAnimator(this);
//
//	//pAnimator->LoadAnimation(L"animation_data\\player_idle.anim", RGB(255, 255, 255));
//	//pAnimator->LoadAnimation(L"animation\\player_walk.anim", RGB(144, 176, 216));
//	//pAnimator->LoadAnimation(L"animation\\player_jump.anim", RGB(144, 176, 216));
//
//	CTexture* pTexIdle = CResMgr::GetInstance()->LoadTexture(L"player_idle_anim", L"texture\\character\\player\\player_idle.png", RGB(255, 255, 255));
//	CTexture* pTexIdleToRun = CResMgr::GetInstance()->LoadTexture(L"player_idle_to_run_anim", L"texture\\character\\player\\player_idle_to_run.png", RGB(255, 255, 255));
//	CTexture* pTexRun = CResMgr::GetInstance()->LoadTexture(L"player_run_anim", L"texture\\character\\player\\player_run.png", RGB(255, 255, 255));
//	CTexture* pTexJump = CResMgr::GetInstance()->LoadTexture(L"player_jump_anim", L"texture\\character\\player\\player_jump.png", RGB(255, 255, 255));
//	CTexture* pTexFall = CResMgr::GetInstance()->LoadTexture(L"player_fall_anim", L"texture\\character\\player\\player_fall.png", RGB(255, 255, 255));
//	CTexture* pTexRoll = CResMgr::GetInstance()->LoadTexture(L"player_roll_anim", L"texture\\character\\player\\player_roll.png", RGB(255, 255, 255));
//	CTexture* pTexRunToIdle = CResMgr::GetInstance()->LoadTexture(L"player_run_to_idle_anim", L"texture\\character\\player\\player_run_to_idle.png", RGB(255, 255, 255));
//	CTexture* pTexJumpToLand = CResMgr::GetInstance()->LoadTexture(L"player_jump_to_land_anim", L"texture\\character\\player\\player_jump_to_land.png", RGB(255, 255, 255));
//
//
//	pAnimator->CreateAnimation(L"player_idle", pTexIdle, Vec2(0.f, 0.f), Vec2(36.f, 35.f), Vec2(36.f,0.f), Vec2(0.f, 0.f), 0.1f, 11);
//	pAnimator->CreateAnimation(L"player_idle_to_run", pTexIdleToRun, Vec2(0.f, 0.f), Vec2(44.f, 32.f), Vec2(44.f,0.f), Vec2(0.f, 0.f), 0.04f, 4);
//	pAnimator->CreateAnimation(L"player_run", pTexRun, Vec2(0.f, 0.f), Vec2(44.f, 32.f), Vec2(44.f,0.f), Vec2(0.f, 0.f), 0.1f, 10);
//	pAnimator->CreateAnimation(L"player_jump", pTexJump, Vec2(0.f, 0.f), Vec2(32.f, 42.f), Vec2(32.f, 0.f), Vec2(0.f, 0.f), 0.1f, 4);
//	pAnimator->CreateAnimation(L"player_fall", pTexFall, Vec2(0.f, 0.f), Vec2(42.f, 48.f), Vec2(42.f, 0.f), Vec2(0.f, 0.f), 0.1f, 4);
//	pAnimator->CreateAnimation(L"player_roll", pTexRoll, Vec2(0.f, 0.f), Vec2(48.f, 33.f), Vec2(48.f, 0.f), Vec2(0.f, 0.f), 0.05f, 7);
//	pAnimator->CreateAnimation(L"player_run_to_idle", pTexRunToIdle, Vec2(0.f, 0.f), Vec2(52.f, 36.f), Vec2(52.f, 0.f), Vec2(0.f, 0.f), 0.08f, 5);
//	pAnimator->CreateAnimation(L"player_jump_to_land", pTexJumpToLand, Vec2(0.f, 0.f), Vec2(34.f, 35.f), Vec2(34.f, 0.f), Vec2(0.f, 0.f), 0.02f, 5);
//
//
//	//pAnimator->FindAnimation(L"player_idle")->Save(L"animation_data\\player_idle.anim");
//	//pAnimator->FindAnimation(L"player_walk")->Save(L"animation\\player_walk.anim");
//	//pAnimator->FindAnimation(L"player_jump")->Save(L"animation\\player_jump.anim");
//	
//	AddComponent(pAnimator);
//
//
//	CRigidBody* pRb = new CRigidBody(this);
//	//pRb->SetFricCoeff(0.f);
//	AddComponent(pRb);
//
//
//	CStatComponent* pStat = new CStatComponent(this);
//	tStatInfo info = {};
//	info.fMaxHP = 10.f;
//	info.fCurHP = 10.f;
//	info.fAttRange = 10.f;
//	info.fAtt = 2.f;
//	info.fRecogRange = 0.f;
//	info.fSpeed = 200.f;
//	pStat->SetStat(info);
//	AddComponent(pStat);
//
//
//	CGravity* pGrav = new CGravity(this);
//	pGrav->SetGravityMag(1500.f);
//	AddComponent(pGrav);
//
//
//	CStateMachine* pFSM = new CStateMachine();
//	pFSM->AddState(new CPlayerIdleState);
//	pFSM->AddState(new CPlayerRunState);
//	pFSM->AddState(new CPlayerJumpState);
//	pFSM->AddState(new CPlayerLandState);
//	pFSM->AddState(new CRunToIdleState);
//	pFSM->AddState(new CIdleToRunState);
//	pFSM->AddState(new CPlayerRollState);
//	pFSM->SetCurState(L"player_idle");
//	AddComponent(pFSM);
//
//
//	//EvCreateObject(this, GROUP_TYPE::PLAYER); scene에서 호출
//}
//
//CPlayer::~CPlayer()
//{
//}
//
//void CPlayer::update()
//{
//	CObject::update();
//	update_tile_collide();
//}
//
//
//// player 위치랑 tilemap의 tile위치랑 계속해서 비교하면서
//// tile이 issolid라면 player 위치를 올리기
//void CPlayer::update_tile_collide()
//{	
//
//	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
//	vector<CObject*> vecTM = pCurScene->GetGroupObject(GROUP_TYPE::TILEMAP);
//
//	CTileMap* pCurTM = (CTileMap*)vecTM[0];	// 현재 씬의 TileMap
//	CCollider* pPlayerColl = (CCollider*)GetComponent(COMP_TYPE::COLLIDER);	// Player의 collider
//
//	// Player Collider의 (중앙)위치와 크기
//	Vec2 vCollPos = pPlayerColl->GetFinalPos();
//	Vec2 vCollScale = pPlayerColl->GetScale();
//	
//	int iTileSize = pCurTM->GetTileSize(); // TileMap 타일 크기
//
//	// Player collider 중앙 위치에 대응되는 현재 타일맵 index
//	int iTMXIdx = (int)vCollPos.x / iTileSize;
//	int iTMYIdx = (int)vCollPos.y / iTileSize;
//	int iTMIdx = iTMYIdx * (int)pCurTM->GetGridCount().x + iTMXIdx;
//
//	// 현재 타일맵 LeftTop 좌표
//	Vec2 vTMLT = Vec2(iTMXIdx * iTileSize, iTMYIdx * iTileSize);
//
//	// 현재 타일의 바로 아래 타일 idx
//	int iTMBelowIdx = iTMIdx + (int)pCurTM->GetGridCount().x;
//
//	// Player Collider와 현재 위치 타일의 바닥 y좌표
//	float fCollBottom = vCollPos.y + vCollScale.y / 2;
//	float fTileBottom = vTMLT.y + iTileSize;
//
//	CGravity* pGravity = (CGravity*)GetComponent(COMP_TYPE::GRAVITY);
//
//	// 현재 타일의 아래 타일이 solid일때
//	// 만약 player collider의 bottom 좌표가 현재 타일의 bottom 좌표보다 아래에 있다면(크다면) 그 차이만큼 올려준다.
//	if (pCurTM->CheckTileSolid(iTMBelowIdx))
//	{
//		if (fCollBottom > fTileBottom)
//		{
//			// collider가 tile에 비해 내려가 있는 정도. 이만큼을 올려줘야함(-)
//			float fDiff = fCollBottom - fTileBottom;
//			Vec2 vCurPos = GetPos();
//			SetPos(Vec2(vCurPos.x, vCurPos.y - fDiff));
//
//			// 바닥 설정해서 gravity의 가속도를 0으로 해줘야함!!
//			pGravity->SetGround(true);
//		}
//	}
//}
//
//CObject* CPlayer::CloneObj()
//{
//	return new CPlayer(*this);
//}
//
//
