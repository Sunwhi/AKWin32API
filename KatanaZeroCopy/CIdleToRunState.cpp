#include "pch.h"
#include "CIdleToRunState.h"
#include "CAnimation.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CKeyMgr.h"
#include "CRigidBody.h"

CIdleToRunState::CIdleToRunState()
    : CPlayerState(L"player_idle_to_run")
{
}

CIdleToRunState::~CIdleToRunState()
{
}

void CIdleToRunState::update()
{
    if (KEY_HOLD(KEY::A))
    {
        //m_pRb->AddForce(Vec2(-500.f, 0.f));
        m_pRb->SetVelocity(Vec2(-150.f, 0.f));
    }
    if (KEY_HOLD(KEY::D))
    {
        //m_pRb->AddForce(Vec2(500.f, 0.f));
        m_pRb->SetVelocity(Vec2(150.f, 0.f));
    }

    CAnimation* pCurAnim = m_pAnim->FindAnimation(L"player_idle_to_run");
    // 이전 애니메이션이 끝나면 다음 동작
    if (pCurAnim->IsFinish())
    {
        pCurAnim->ResetFinish();
        m_pFSM->ChangeState(L"player_run");
    }
}

void CIdleToRunState::Enter()
{
    CPlayerState::Enter();

    m_pAnim->Play(L"player_idle_to_run", false);
}

CState* CIdleToRunState::Clone()
{
    return nullptr;
}
