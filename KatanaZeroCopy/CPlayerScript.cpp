#include "pch.h"
#include "CPlayerScript.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CRigidBody.h"
#include "CAnimator.h"
#include "CGravity.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CTileMap.h"
#include "CCollider.h"

CPlayerScript::CPlayerScript()
	: m_bKeyPressed{ false }
{
	m_eCompType = COMP_TYPE::SCRIPT;
	m_eScriptType = SCRIPT_TYPE::PLAYER_SCRIPT;
}
CPlayerScript::~CPlayerScript()
{
}

void CPlayerScript::update()
{
	//update_skill();
	update_KeyPressed();
	update_tile_collide();
}

void CPlayerScript::update_KeyPressed()
{
	if (KEY_HOLD(KEY::A) || KEY_HOLD(KEY::D) || KEY_HOLD(KEY::W))
	{
		m_bKeyPressed = true;
	}
	else
	{
		m_bKeyPressed = false;
	}
}

void CPlayerScript::update_tile_collide()
{
	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	vector<CObject*> vecTM = pCurScene->GetGroupObject(GROUP_TYPE::TILEMAP);
	
	CTileMap* pCurTM = (CTileMap*)vecTM[0];	// 현재 씬의 TileMap
	CCollider* pPlayerColl = (CCollider*)m_pOwner->GetComponent(COMP_TYPE::COLLIDER);	// Player의 collider
	
	// Player Collider의 (중앙)위치와 크기
	Vec2 vCollPos = pPlayerColl->GetFinalPos();
	Vec2 vCollScale = pPlayerColl->GetScale();
	
	int iTileSize = pCurTM->GetTileSize(); // TileMap 타일 크기
	
	// Player collider 중앙 위치에 대응되는 현재 타일맵 index
	int iTMXIdx = (int)vCollPos.x / iTileSize;
	int iTMYIdx = (int)vCollPos.y / iTileSize;
	int iTMIdx = iTMYIdx * (int)pCurTM->GetGridCount().x + iTMXIdx;
	
	// 현재 타일맵 LeftTop 좌표
	Vec2 vTMLT = Vec2(iTMXIdx * iTileSize, iTMYIdx * iTileSize);
	
	// 현재 타일의 바로 아래 타일 idx
	int iTMBelowIdx = iTMIdx + (int)pCurTM->GetGridCount().x;
	
	// Player Collider와 현재 위치 타일의 바닥 y좌표
	float fCollBottom = vCollPos.y + vCollScale.y / 2;
	float fTileBottom = vTMLT.y + iTileSize;
	
	CGravity* pGravity = (CGravity*)m_pOwner->GetComponent(COMP_TYPE::GRAVITY);
	
	// 현재 타일의 아래 타일이 solid일때
	// 만약 player collider의 bottom 좌표가 현재 타일의 bottom 좌표보다 아래에 있다면(크다면) 그 차이만큼 올려준다.
	if (pCurTM->CheckTileSolid(iTMBelowIdx))
	{
		if (fCollBottom > fTileBottom)
		{
			// collider가 tile에 비해 내려가 있는 정도. 이만큼을 올려줘야함(-)
			float fDiff = fCollBottom - fTileBottom;
			Vec2 vCurPos = m_pOwner->GetPos();
			m_pOwner->SetPos(Vec2(vCurPos.x, vCurPos.y - fDiff));
	
			// 바닥 설정해서 gravity의 가속도를 0으로 해줘야함!!
			pGravity->SetGround(true);
		}
	}
}

void CPlayerScript::update_skill()
{
	if (KEY_TAP(KEY::M))
	{
		//CSpreadShoot* pSS = (CSpreadShoot*)m_pOwner->GetComponent(COMP_TYPE::SHOOT);
		//if (pSS != nullptr)
		//{
		//	pSS->CreateMissile();
		//}
	}
}

CComponent* CPlayerScript::Clone()
{
	return new CPlayerScript(*this);
}

void CPlayerScript::SaveComponent(FILE* _pFile)
{
}

void CPlayerScript::LoadComponent(FILE* _pFile)
{
	m_bKeyPressed = false;
}
