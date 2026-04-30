#include "pch.h"
#include "CPlayerIdleState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CPlayer.h"
#include "CKeyMgr.h"
#include "CGravity.h"
#include "CRigidBody.h"
#include "CPlayerState.h"
#include "CAnimation.h"
#include "CTimeMgr.h"

CPlayerIdleState::CPlayerIdleState()
	: CPlayerState(L"player_idle")
{
}

CPlayerIdleState::~CPlayerIdleState()
{
}

void CPlayerIdleState::update()
{
	// space바 누르면 무조건 jump state
	if (KEY_TAP(KEY::W))
	{
		m_pRb->SetVelocity(Vec2(m_pRb->GetVelocity().x, -200.f));
		m_pGravity->SetGround(false);
		m_pFSM->ChangeState(L"player_jump");
		return;
	}


	if (KEY_TAP(KEY::A))
	{
		if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);
		m_pRb->SetVelocity(Vec2(-300.f, m_pRb->GetVelocity().y));
		m_pFSM->ChangeState(L"player_idle_to_run");
	}
	if (KEY_TAP(KEY::D))
	{
		if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
		m_pRb->SetVelocity(Vec2(300.f, m_pRb->GetVelocity().y));
		m_pFSM->ChangeState(L"player_idle_to_run");
	}

	if (KEY_HOLD(KEY::A) && !(KEY_HOLD(KEY::D)))
	{
		if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);
		m_pRb->SetVelocity(Vec2(-400.f, m_pRb->GetVelocity().y));
		m_pFSM->ChangeState(L"player_idle_to_run");
	}
	if (KEY_HOLD(KEY::D) && !(KEY_HOLD(KEY::A)))
	{
		if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
		m_pRb->SetVelocity(Vec2(400.f, m_pRb->GetVelocity().y));
		m_pFSM->ChangeState(L"player_idle_to_run");
	}

	if (KEY_HOLD(KEY::A) && KEY_HOLD(KEY::D))
	{
		m_pRb->SetVelocity(Vec2(0.f, 0.f));
	}
}

void CPlayerIdleState::Enter()
{
	CPlayerState::Enter();

	if (KEY_NONE(KEY::A) && KEY_NONE(KEY::D))
	{
		m_pRb->SetVelocity(Vec2(0.f, 0.f));
	}

	m_pAnim->Play(L"player_idle", true);
}

CState* CPlayerIdleState::Clone()
{
	return new CPlayerIdleState;
}