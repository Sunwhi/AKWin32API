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
#include "CAnimation.h"
#include "CEffect.h"

CPlayerRunState::CPlayerRunState()
	: CPlayerState(L"player_run")
{
}

CPlayerRunState::~CPlayerRunState()
{
}

void CPlayerRunState::update()
{

	// w 누르면 무조건 jump state
	if (KEY_TAP(KEY::W))
	{
		m_pRb->SetVelocity(Vec2(m_pRb->GetVelocity().x, -200.f));
		m_pGravity->SetGround(false);
		m_pFSM->SetCurState(L"player_jump");
		return;
	}

	// 땅에 있을 때
	if (m_pGravity->GetGround())
	{
		if (KEY_HOLD(KEY::A))
		{
			if (KEY_NONE(KEY::D))
			{
				if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);

				m_pRb->AddForce(Vec2(-500.f, 0.f));
			}

			if (KEY_HOLD(KEY::D)) m_pFSM->ChangeState(L"player_run_to_idle");
		}
		if (KEY_HOLD(KEY::D))
		{
			if (KEY_NONE(KEY::A))
			{
				if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);

				m_pRb->AddForce(Vec2(500.f, 0.f));
			}

			if (KEY_HOLD(KEY::A))
			{
				m_pFSM->ChangeState(L"player_run_to_idle");
			}
		}

		if (KEY_TAP(KEY::A) && KEY_NONE(KEY::D))
		{
			if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);
			m_pRb->SetVelocity(Vec2(-200.f, m_pRb->GetVelocity().y));
		}
		if (KEY_TAP(KEY::D) && KEY_NONE(KEY::A))
		{
			if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);
			m_pRb->SetVelocity(Vec2(200.f, m_pRb->GetVelocity().y));
		}

		// 멈췄을때 살짝만 미끄러지게
		if (KEY_AWAY(KEY::A))
		{
			m_pRb->SetVelocity(Vec2(-100.f, m_pRb->GetVelocity().y));
			m_pFSM->ChangeState(L"player_run_to_idle");
		}
		if (KEY_AWAY(KEY::D))
		{
			m_pRb->SetVelocity(Vec2(100.f, m_pRb->GetVelocity().y));
			m_pFSM->ChangeState(L"player_run_to_idle");
		}

		// 아무 키도 안 누르고, 속도 줄면 idle state로
		if (!m_pPlayerController->IsAnyKeyPressed())
		{
			float speed = m_pRb->GetSpeed();
			if (m_pRb->GetSpeed() < 20.f)
			{
				m_pFSM->ChangeState(L"player_run_to_idle");
			}
		}



		// idle_to_run -> run 재생
		// 마지막으로 재생되던 애니메이션이 idle_to_run이고 그게 막 끝났다면 그때부터 player_run 재생
		CAnimation* pCurAnim = m_pAnim->GetCurAnim();
		if (pCurAnim->GetName() == L"player_idle_to_run" && pCurAnim->IsFinish())
		{
			// idle_to_run의 다음 재생을 위해 m_bfinish를 false로 만들어야한다. true로 놔두면 다음 번에 재생이 안됨. isfinish()가 바로 true가 돼서 조건에 안 걸림.
			pCurAnim->ResetFinish();
			m_pAnim->Play(L"player_run", true);
		}
	}


}

void CPlayerRunState::Enter()
{
	CPlayerState::Enter();

	// 달리기 시작할 때 stompercloud 생성
	CEffect* effect = new CEffect();
	CEffect* effect2 = new CEffect();
	// 오른쪽
	if (m_pAnim->GetDir() == 1)
	{
		effect = new CEffect(L"player_stompercloud", m_pOwner->GetPos() + Vec2(-15.f, 5.f), m_pOwner->GetScale() + Vec2(20.f, 20.f), (-1) * m_pAnim->GetDir());
		effect2 = new CEffect(L"player_stompercloud2", m_pOwner->GetPos() + Vec2(-15.f, 5.f), m_pOwner->GetScale() + Vec2(20.f, 20.f), (-1) * m_pAnim->GetDir());
	}
	// 왼쪽
	else if (m_pAnim->GetDir() == -1)
	{
		effect = new CEffect(L"player_stompercloud", m_pOwner->GetPos() + Vec2(15.f, 5.f), m_pOwner->GetScale() + Vec2(20.f, 20.f), (-1) * m_pAnim->GetDir());
		effect2 = new CEffect(L"player_stompercloud2", m_pOwner->GetPos() + Vec2(15.f, 5.f), m_pOwner->GetScale() + Vec2(20.f, 20.f), (-1) * m_pAnim->GetDir());
	}
	EvCreateObject(effect, GROUP_TYPE::EFFECT);
	EvCreateObject(effect2, GROUP_TYPE::EFFECT);

	m_pAnim->Play(L"player_idle_to_run", false);
}

CState* CPlayerRunState::Clone()
{
	return new CPlayerRunState();
}
