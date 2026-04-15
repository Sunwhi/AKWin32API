#include "pch.h"
#include "CRunToIdleState.h"
#include "CAnimation.h"
#include "CAnimator.h"
#include "CKeyMgr.h"
#include "CRigidBody.h"
#include "CStateMachine.h"

CRunToIdleState::CRunToIdleState()
    : CPlayerState(L"player_run_to_idle")
{
}

CRunToIdleState::~CRunToIdleState()
{
}

void CRunToIdleState::update()
{
    CAnimation* pCurAnim = m_pAnim->FindAnimation(L"player_run_to_idle");
    // 이전 애니메이션이 끝나면 다음 동작
    if (pCurAnim->IsFinish())
    {
        m_pFSM->ChangeState(L"player_idle");
    }
}

void CRunToIdleState::Enter()
{
    CPlayerState::Enter();

    m_pAnim->Play(L"player_run_to_idle", false);
}

CState* CRunToIdleState::Clone()
{
    return nullptr;
}

