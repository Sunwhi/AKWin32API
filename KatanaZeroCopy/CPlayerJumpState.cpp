#include "pch.h"
#include "CPlayerJumpState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CGravity.h"
#include "CRigidBody.h"
#include "CPlayerState.h"
#include "CEffect.h"

CPlayerJumpState::CPlayerJumpState()
    : CPlayerState(L"player_jump")
{
}

CPlayerJumpState::~CPlayerJumpState()
{
}

void CPlayerJumpState::update()
{
	// 공중에서는 Walk나 Idle로 상태전환 X
	if (!m_pGravity->GetGround())
	{
		// 공중에서 방향 전환
		if (KEY_HOLD(KEY::A))
		{
			if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);
			m_pRb->AddForce(Vec2(-200.f, 0.f));
		}
		if (KEY_HOLD(KEY::D))
		{
			if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
			m_pRb->AddForce(Vec2(200.f, 0.f));
		}

		if (KEY_TAP(KEY::A))
		{
			Vec2 vVel = m_pRb->GetVelocity();
			m_pRb->SetVelocity(Vec2(-100.f, vVel.y));
		}
		if (KEY_TAP(KEY::D))
		{
			Vec2 vVel = m_pRb->GetVelocity();
			m_pRb->SetVelocity(Vec2(100.f, vVel.y));
		}
	}
	else
	{
		m_pFSM->ChangeState(L"player_idle");
	}
}

void CPlayerJumpState::Enter()
{
	CPlayerState::Enter();

	CEffect* effect = new CEffect(m_pOwner->GetPos(), m_pOwner->GetScale() + Vec2(25.f,25.f));
	EvCreateObject(effect, GROUP_TYPE::EFFECT);
    m_pAnim->Play(L"player_jump", false);
}

CState* CPlayerJumpState::Clone()
{
    return new CPlayerJumpState;
}
