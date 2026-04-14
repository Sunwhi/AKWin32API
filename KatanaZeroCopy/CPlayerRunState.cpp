#include "pch.h"
#include "CPlayerRunState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CGravity.h"
#include "CRigidBody.h"
#include "CPlayerController.h"
#include "CPlayerState.h"

CPlayerRunState::CPlayerRunState()
	: CPlayerState(L"player_run")
{
}

CPlayerRunState::~CPlayerRunState()
{
}

void CPlayerRunState::update()
{

	// space¹Ù ´©¸£¸é ¹«Á¶°Ç jump state
	if (KEY_TAP(KEY::W))
	{
		m_pRb->SetVelocity(Vec2(m_pRb->GetVelocity().x, -300.f));
		m_pGravity->SetGround(false);
		m_pFSM->SetCurState(L"player_jump");
		return;
	}

	if (m_pGravity->GetGround())
	{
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
			if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);
			m_pRb->SetVelocity(Vec2(-100.f, m_pRb->GetVelocity().y));
		}
		if (KEY_TAP(KEY::D))
		{
			if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
			m_pRb->SetVelocity(Vec2(100.f, m_pRb->GetVelocity().y));
		}

		// ¸ØÃèÀ»¶§ »ìÂ¦¸¸ ¹Ì²ô·¯Áö°Ô
		if (KEY_AWAY(KEY::A))
		{
			m_pRb->SetVelocity(Vec2(-100.f, m_pRb->GetVelocity().y));
		}
		if (KEY_AWAY(KEY::D))
		{
			m_pRb->SetVelocity(Vec2(100.f, m_pRb->GetVelocity().y));
		}
	}

	float speed = m_pRb->GetSpeed();
	if (!m_pPlayerController->GetKeyPressed() && m_pRb->GetSpeed() < 10.f)
	{
		m_pFSM->ChangeState(L"player_idle");
	}
}

void CPlayerRunState::Enter()
{
	CPlayerState::Enter();

	m_pAnim->Play(L"player_run", true);
}

CState* CPlayerRunState::Clone()
{
	return new CPlayerRunState();
}
