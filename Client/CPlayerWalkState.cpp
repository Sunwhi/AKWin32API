#include "pch.h"
#include "CPlayerWalkState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"

CPlayerWalkState::CPlayerWalkState()
	: CState(L"Walk")
{
}

CPlayerWalkState::~CPlayerWalkState()
{
}

void CPlayerWalkState::update()
{

}

void CPlayerWalkState::Enter()
{
	CStateMachine* pFSM = GetFSM();
	CAnimator* pAnim = (CAnimator*)pFSM->GetOwner()->GetComponent(COMP_TYPE::RENDER);
 	int dir = pAnim->GetDir();
	pAnim->Play(L"player_walk", true);
}

CState* CPlayerWalkState::Clone()
{
	return new CPlayerWalkState();
}
