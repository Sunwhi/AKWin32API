#include "pch.h"
#include "CPlayerRollState.h"
#include "CAnimation.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CRigidBody.h"
#include "CKeyMgr.h"

CPlayerRollState::CPlayerRollState()
    : CPlayerState(L"player_roll")
{
}

CPlayerRollState::~CPlayerRollState()
{
}

void CPlayerRollState::update()
{
    if (KEY_HOLD(KEY::A))
    {
        //m_pRb->AddForce(Vec2(-500.f, 0.f));
        m_pRb->SetVelocity(Vec2(-550.f, 0.f));
    }
    if (KEY_HOLD(KEY::D))
    {
        //m_pRb->AddForce(Vec2(500.f, 0.f));
        m_pRb->SetVelocity(Vec2(550.f, 0.f));
    }

    CAnimation* pCurAnim = m_pAnim->FindAnimation(L"player_roll");

    if (KEY_TAP(KEY::W))
    {
        pCurAnim->SetFrame(0);

        //m_pRb->SetMaxSpeedX(150.f);
        m_pFSM->ChangeState(L"player_jump");
        return;
    }

    // 이전 애니메이션이 끝나면 다음 동작
    if (pCurAnim->IsFinish())
    {
        pCurAnim->ResetFinish();

        m_pRb->SetMaxSpeedX(500.f);

        if (m_pAnim->GetDir() == 1)
        {
            m_pRb->AddVelocity(Vec2(-100.f, 0.f));
        }
        else
        {
            m_pRb->AddVelocity(Vec2(100.f, 0.f));
        }

        m_pFSM->ChangeState(L"player_run_to_idle");
    }
}

void CPlayerRollState::Enter()
{
    CPlayerState::Enter();

    m_pRb->SetMaxSpeedX(550.f);
    if (m_pAnim->GetDir() == 1)
    {
        m_pRb->AddVelocity(Vec2(100.f, 0.f));
    }
    else
    {
        m_pRb->AddVelocity(Vec2(-100.f, 0.f));
    }

    m_pAnim->Play(L"player_roll", false);
}

CState* CPlayerRollState::Clone()
{
    return nullptr;
}
