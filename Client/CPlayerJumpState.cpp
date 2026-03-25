#include "pch.h"
#include "CPlayerJumpState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"

CPlayerJumpState::CPlayerJumpState()
    : CState(L"Jump")
{
}

CPlayerJumpState::~CPlayerJumpState()
{
}

void CPlayerJumpState::update()
{

}

void CPlayerJumpState::Enter()
{
    CStateMachine* pFSM = GetFSM();
    CAnimator* pAnim = (CAnimator*)pFSM->GetOwner()->GetComponent(COMP_TYPE::RENDER);
    pAnim->Play(L"player_jump", false);
}

CState* CPlayerJumpState::Clone()
{
    return new CPlayerJumpState;
}
