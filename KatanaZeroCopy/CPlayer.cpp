#include "pch.h"
#include "CPlayer.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CMissile.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CPlayerMissile.h"
#include "CTexture.h"
#include "CPathMgr.h"
#include "CCore.h"
#include "CResMgr.h"
#include "CShootComponent.h"
#include "CObject.h"
#include "CTexComponent.h"
#include "CSpreadShoot.h"
#include "CPlayerController.h"
#include "CCollider.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CStatComponent.h"
#include "CRigidBody.h"
#include "CStateMachine.h"
#include "CPlayerIdleState.h"
#include "CPlayerWalkState.h"
#include "CPlayerJumpState.h"
#include "CGravity.h"
#include "CTileMap.h"

CPlayer::CPlayer(Vec2 _vPos, Vec2 _vScale)
	: CObject(_vPos, _vScale)
{
	DontDestroyOnLoad();
	SetName(L"Player");
	//AddComponent(new CTexComponent(this, L"PlayerTex", L"texture\\naruto.bmp", RGB(144, 176, 216)));
	AddComponent(new CSpreadShoot(this, GROUP_TYPE::P_MISSILE, 1, 0.f, 400.f));

	AddComponent(new CPlayerController(this, COMP_TYPE::PLAYER_CONTROL, 200.f));

	AddComponent(new CCollider(this, Vec2(0.f, 8.f), Vec2(25.f, 40.f)));


	CAnimator* pAnimator = new CAnimator(this);
	//CTexture* pTex = CResMgr::GetInstance()->LoadTexture(L"player", L"texture\\naruto_full_right.bmp", RGB(144, 176, 216));
	
	pAnimator->LoadAnimation(L"animation\\player_idle.anim", RGB(144, 176, 216));
	pAnimator->LoadAnimation(L"animation\\player_walk.anim", RGB(144, 176, 216));
	pAnimator->LoadAnimation(L"animation\\player_jump.anim", RGB(144, 176, 216));

	/*pAnimator->CreateAnimation(L"player_idle", pTex, Vec2(25.f, 0.f), Vec2(49.f, 60.f), Vec2(49.f,0.f), Vec2(0.f, 0.f), 0.1f, 6);
	pAnimator->CreateAnimation(L"player_walk", pTex, Vec2(25.f, 70.f), Vec2(38.f, 54.f), Vec2(40.f,0.f), Vec2(0.f, 0.f), 0.1f, 6);
	pAnimator->CreateAnimation(L"player_jump", pTex, Vec2(24.f, 331.f), Vec2(49.f, 60.f), Vec2(49.f, 0.f), Vec2(0.f, 0.f), 0.1f, 8);

	pAnimator->FindAnimation(L"player_idle")->Save(L"animation\\player_idle.anim");
	pAnimator->FindAnimation(L"player_walk")->Save(L"animation\\player_walk.anim");
	pAnimator->FindAnimation(L"player_jump")->Save(L"animation\\player_jump.anim");*/
	
	AddComponent(pAnimator);


	CRigidBody* pRb = new CRigidBody(this);
	//pRb->SetFricCoeff(0.f);
	AddComponent(pRb);


	CStatComponent* pStat = new CStatComponent(this);
	tStatInfo info = {};
	info.fMaxHP = 10.f;
	info.fCurHP = 10.f;
	info.fAttRange = 10.f;
	info.fAtt = 2.f;
	info.fRecogRange = 0.f;
	info.fSpeed = 200.f;
	pStat->SetStat(info);
	AddComponent(pStat);


	CStateMachine* pFSM = new CStateMachine(this);
	pFSM->AddState(new CPlayerIdleState);
	pFSM->AddState(new CPlayerWalkState);
	pFSM->AddState(new CPlayerJumpState);
	pFSM->SetCurState(L"Idle");
	AddComponent(pFSM);


	CGravity* pGrav = new CGravity(this);
	AddComponent(pGrav);


	EvCreateObject(this, GROUP_TYPE::PLAYER);
}

CPlayer::~CPlayer()
{
}

void CPlayer::update()
{


}

void CPlayer::update_tile_collide()
{	
	// player 위치랑 tilemap의 tile위치랑 계속해서 비교하면서
	// tile이 issolid라면 player 위치를 올리기

	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	vector<CObject*> vecTM = pCurScene->GetGroupObject(GROUP_TYPE::TILEMAP);

	CTileMap* pCurTM = (CTileMap*)vecTM[0];	// 현재 씬의 TileMap
	CCollider* pPlayerColl = (CCollider*)GetComponent(COMP_TYPE::COLLIDER);	// Player의 collider

	// Player Collider의 (중앙)위치와 크기
	Vec2 vCollPos = pPlayerColl->GetFinalPos();
	Vec2 vCollScale = pPlayerColl->GetScale();
	
	int iTileSize = pCurTM->GetTileSize(); // TileMap 타일 크기

	// Player collider 중앙 위치에 대응되는 현재 타일맵 index
	int iTMXIdx = vCollPos.x / iTileSize;
	int iTMYIdx = vCollPos.y / iTileSize;
	// 현재 타일맵 LeftTop 좌표
	Vec2 vTMLT = Vec2(iTMXIdx * iTileSize, iTMYIdx * iTileSize);

	// 만약 player collider의 bottom 좌표가 현재 타일의 bottom 좌표보다 아래에 있다면(크다면)
	// 그 차이만큼 올려준다.
	if (vCollPos.y + vCollScale.y / 2 > vTMLT.y + iTileSize)
	{
		// collider가 tile에 비해 내려가 있는 정도. 이만큼을 올려줘야함(-)
		float fDiff = (vCollPos.y + vCollScale.y / 2) - (vTMLT.y + iTileSize);
		Vec2 vCurPos = GetPos();
		SetPos(Vec2(vCurPos.x, vCurPos.y - fDiff));
	}

}

void CPlayer::render(HDC _dc)
{
	Rectangle(_dc, 100.f, 100.f, 200.f, 200.f);
}

CObject* CPlayer::CloneObj()
{
	return new CPlayer(*this);
}


