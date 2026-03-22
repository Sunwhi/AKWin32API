#include "pch.h"
#include "CIdleState.h"
#include "CMonster.h"
#include "CAIComponent.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CPlayer.h"
#include "CStatComponent.h"

CIdleState::CIdleState()
	: CState(MON_STATE::IDLE)
{
}

CIdleState::~CIdleState()
{
}

void CIdleState::update()
{
	const vector<CObject*>& vecPlayer = CSceneMgr::GetInstance()->GetCurScene()->GetGroupObject(GROUP_TYPE::PLAYER);
	if (vecPlayer.empty()) return;

	// player 추적
	CPlayer* pPlayer = (CPlayer*)vecPlayer[0];
	CMonster* pMon = (CMonster*)GetAI()->GetOwner();

	CStatComponent* pMonState = (CStatComponent*)pMon->GetComponent(COMP_TYPE::STAT);

	float fRecogRange = pMonState->GetStat().fRecogRange;
	float fDist = (pPlayer->GetPos() - pMon->GetPos()).GetLength();

	// 범위 안에 player 들어오면 추적 상태로 전환
	if (fDist < fRecogRange)
	{
		GetAI()->SetCurState(MON_STATE::TRACE);
	}
}

void CIdleState::Enter()
{
}

void CIdleState::Exit()
{
}

CState* CIdleState::Clone()
{
	return new CIdleState();
}
