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
#include "CAnimation.h"
#include "CTimeMgr.h"

CPlayerJumpState::CPlayerJumpState()
	: CPlayerState(L"player_jump"), m_fJumpAccTime{ 0.f }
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
		// 0.45초까지 누르는 동안 계속 증가. 
		if (KEY_HOLD(KEY::W))
		{
			m_fJumpAccTime += fDT;
			if (m_fJumpAccTime < 0.1f)	m_pRb->AddVelocity(Vec2(0.f, -25.f));
		}

		// 공중에서 방향 전환. A,D 동시에 누르는 경우 고려
		if (KEY_HOLD(KEY::A))
		{
			m_pRb->AddForce(Vec2(-400.f, 0.f));
		}
		if (KEY_HOLD(KEY::D))
		{
			m_pRb->AddForce(Vec2(400.f, 0.f));
		}

		// 공중에서 기존 키를 떼고 순간적으로 반대 방향 키를 눌렀을 때
		if (KEY_TAP(KEY::A) && KEY_NONE(KEY::D))
		{
			Vec2 vVel = m_pRb->GetVelocity();
			m_pRb->AddVelocity(Vec2(-500.f, 0.f));
		}
		if (KEY_TAP(KEY::D) && KEY_NONE(KEY::A))
		{
			Vec2 vVel = m_pRb->GetVelocity();
			m_pRb->AddVelocity(Vec2(500.f, 0.f));
		}

		// animation 방향전환
		if (m_pRb->GetVelocity().x > 0)	m_pAnim->SetDir(1);
		if (m_pRb->GetVelocity().x < 0)	m_pAnim->SetDir(-1);
	}
	else
	{
		// 착지했을 때
		m_fJumpAccTime = 0.f;

		CEffect* effect = new CEffect(L"player_landcloud", m_pOwner->GetPos() + Vec2(0.f, m_pOwner->GetScale().y / 2), m_pOwner->GetScale());
		EvCreateObject(effect, GROUP_TYPE::EFFECT);
		
		m_pFSM->ChangeState(L"player_land");
	}

	// 위에서 아래로 내려올 때 fall animation 재생
	Vec2 vCurVelocity = m_pRb->GetVelocity();
	if (vCurVelocity.y > 0)
	{
		m_pAnim->Play(L"player_fall", true);
	}
}

void CPlayerJumpState::Enter()
{
	CPlayerState::Enter();

	m_pRb->SetVelocity(Vec2(m_pRb->GetVelocity().x, -275.f));
	m_pGravity->SetGround(false);

	CEffect* effect = new CEffect(L"player_jumpcloud", m_pOwner->GetPos() + Vec2(0.f, -5.f), m_pOwner->GetScale());
	EvCreateObject(effect, GROUP_TYPE::EFFECT);

    m_pAnim->Play(L"player_jump", true);
}

CState* CPlayerJumpState::Clone()
{
    return new CPlayerJumpState(*this);
}
