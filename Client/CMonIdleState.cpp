#include "pch.h"
#include "CMonIdleState.h"
#include "CMonster.h"
#include "CStateMachine.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CPlayer.h"
#include "CStatComponent.h"

CMonIdleState::CMonIdleState()
	: CState(L"Idle")
{
}

CMonIdleState::~CMonIdleState()
{
}

void CMonIdleState::update()
{
	// player 추적
	CPlayer* pPlayer = CSceneMgr::GetInstance()->GetCurPlayer();
	CMonster* pMon = (CMonster*)GetFSM()->GetOwner();

	CStatComponent* pMonState = (CStatComponent*)pMon->GetComponent(COMP_TYPE::STAT);

	float fRecogRange = pMonState->GetStat().fRecogRange;
	float fDist = (pPlayer->GetPos() - pMon->GetPos()).GetLength();

	// 범위 안에 player 들어오면 추적 상태로 전환
	if (fDist < fRecogRange)
	{
		EvChangeAIState(GetFSM(), L"Trace");
	}
}

void CMonIdleState::Enter()
{
}

void CMonIdleState::Exit()
{
}

CState* CMonIdleState::Clone()
{
	return new CMonIdleState();
}
