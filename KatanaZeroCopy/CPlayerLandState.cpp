#include "pch.h"
#include "CPlayerLandState.h"
#include "CAnimation.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CKeyMgr.h"
#include "CPlayerScript.h"
#include "CRigidBody.h"

CPlayerLandState::CPlayerLandState()
    : CPlayerState(L"player_land")
{
}

CPlayerLandState::~CPlayerLandState()
{
}

void CPlayerLandState::update()
{
    CAnimation* pLandAnim = m_pAnim->FindAnimation(L"player_jump_to_land");

    if (pLandAnim->IsFinish())
    {
        pLandAnim->ResetFinish();

        if (KEY_HOLD(KEY::A) || KEY_HOLD(KEY::D))
        {
            m_pFSM->ChangeState(L"player_idle_to_run");
        }
        if (!m_pPlayerController->IsAnyKeyPressed())
        {
            m_pFSM->ChangeState(L"player_idle");
        }
    }
}

void CPlayerLandState::Enter()
{
    CPlayerState::Enter();
    m_pAnim->Play(L"player_jump_to_land", false);
}

CState* CPlayerLandState::Clone()
{
    return new CPlayerLandState(*this);
}
