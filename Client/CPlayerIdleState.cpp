#include "pch.h"
#include "CPlayerIdleState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CPlayer.h"

CPlayerIdleState::CPlayerIdleState()
	: CState(L"Idle")
{
}

CPlayerIdleState::~CPlayerIdleState()
{
}

void CPlayerIdleState::update()
{
	
}

void CPlayerIdleState::Enter()
{
	CStateMachine* pFSM = GetFSM();
	CAnimator* pAnim = (CAnimator*)pFSM->GetOwner()->GetComponent(COMP_TYPE::RENDER);
	pAnim->Play(L"player_idle", true);
}

CState* CPlayerIdleState::Clone()
{
	return new CPlayerIdleState;
}
