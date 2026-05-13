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
    if (KEY_TAP(KEY::W))
    {
        m_pFSM->ChangeState(L"player_jump");
        return;
    }
    if (KEY_TAP(KEY::S))
    {
        m_pFSM->ChangeState(L"player_roll");
        return;
    }

    if (KEY_HOLD(KEY::A))
    {
        m_pRb->SetVelocity(Vec2(-150.f, 0.f));

        m_pFSM->ChangeState(L"player_idle");
        return;
    }
    if (KEY_HOLD(KEY::D))
    {
        m_pRb->SetVelocity(Vec2(150.f, 0.f));

        m_pFSM->ChangeState(L"player_idle");
        return;
    }

    CAnimation* pCurAnim = m_pAnim->FindAnimation(L"player_run_to_idle");
    // 이전 애니메이션이 끝나면 다음 동작
    if (pCurAnim->IsFinish())
    {
        pCurAnim->ResetFinish();
        m_pFSM->ChangeState(L"player_idle");
    }
}

void CRunToIdleState::Enter()
{
    CPlayerState::Enter();
    
    // RunToIdle로 들어오면 달리기 속도를 줄여야함. 안그러면 미끄러진다.
    if (m_pAnim->GetDir() == 1)
    {
        m_pRb->SetVelocity(Vec2(200.f, 0.f));
    }
    else
    {
        m_pRb->SetVelocity(Vec2(-200.f, 0.f));
    }

    m_pAnim->Play(L"player_run_to_idle", false);
}

CState* CRunToIdleState::Clone()
{
    return new CRunToIdleState(*this);
}

