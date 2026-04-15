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
		m_pRb->SetVelocity(Vec2(-100.f, m_pRb->GetVelocity().y));
		m_pFSM->ChangeState(L"player_run");
	}
	if (KEY_TAP(KEY::D))
	{
		if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
		m_pRb->SetVelocity(Vec2(100.f, m_pRb->GetVelocity().y));
		m_pFSM->ChangeState(L"player_run");
	}
	if (KEY_HOLD(KEY::A) && !(KEY_HOLD(KEY::D)))
	{
		if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);
		m_pFSM->ChangeState(L"player_run");
	}
	if (KEY_HOLD(KEY::D) && !(KEY_HOLD(KEY::A)))
	{
		if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
		m_pFSM->ChangeState(L"player_run");
	}
	if (KEY_HOLD(KEY::A) && KEY_HOLD(KEY::D))
	{
		m_pRb->SetVelocity(Vec2(0.f, 0.f));
	}


	// run_to_idle이 끝나고 idle 애니메이션 재생
	CAnimation* pCurAnim = m_pAnim->GetCurAnim();
	if (pCurAnim->GetName() == L"player_run_to_idle" && pCurAnim->IsFinish())
	{
		// run_to_idle의 다음 재생을 위해 m_bfinish를 false로 만들어야한다. true로 놔두면 다음 번에 재생이 안됨. isfinish()가 바로 true가 돼서 조건에 안 걸림.
		pCurAnim->ResetFinish();
		m_pAnim->Play(L"player_idle", true);
	}
}

void CPlayerIdleState::Enter()
{
	CPlayerState::Enter();

	m_pRb->SetVelocity(Vec2(0.f, 0.f));

	// 게임 시작하자마자 아직 Play를 통한 SetCurAnim이 안되었을 때 || 달리다 멈춘 경우가 아닐 때만 Enter시에 player_idle 애니메이션 재생
	if (m_pAnim->GetCurAnim() == nullptr || m_pAnim->GetCurAnim()->GetName() != L"player_run_to_idle")
	{
		m_pAnim->Play(L"player_idle", true);
	}
}

CState* CPlayerIdleState::Clone()
{
	return new CPlayerIdleState;
}