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
		m_pFSM->SetCurState(L"player_jump");
		return;
	}

	// 땅에 있을 때
	if (m_pGravity->GetGround())
	{
		/*
		if (KEY_HOLD(KEY::A))
		{
			if (KEY_NONE(KEY::D))
			{
				if (m_pAnim->GetDir() == 1)	m_pAnim->SetDir(-1);

				//m_pRb->AddForce(Vec2(-500.f, 0.f));
				m_pRb->SetVelocity(Vec2(-150.f, 0.f));
			}

			if (KEY_HOLD(KEY::D))	 m_pFSM->ChangeState(L"player_run_to_idle");
			if (KEY_TAP(KEY::D))	m_pFSM->ChangeState(L"player_run_to_idle");

			if (KEY_HOLD(KEY::S))	 m_pFSM->ChangeState(L"player_roll");
		}
		if (KEY_HOLD(KEY::D))
		{
			if (KEY_NONE(KEY::A))
			{
				if (m_pAnim->GetDir() == -1)	m_pAnim->SetDir(1);

				//m_pRb->AddForce(Vec2(500.f, 0.f));
				m_pRb->SetVelocity(Vec2(150.f, 0.f));
			}

			if (KEY_HOLD(KEY::A))	m_pFSM->ChangeState(L"player_run_to_idle");
			if (KEY_TAP(KEY::A))	m_pFSM->ChangeState(L"player_run_to_idle");

			if (KEY_HOLD(KEY::S))	m_pFSM->ChangeState(L"player_roll");
		}

		
		// 멈췄을때 살짝만 미끄러지게
		if (KEY_AWAY(KEY::A) && KEY_NONE(KEY::D))
		{
			m_pRb->SetVelocity(Vec2(0.f, m_pRb->GetVelocity().y));
			m_pFSM->ChangeState(L"player_run_to_idle");
		}
		if (KEY_AWAY(KEY::D) && KEY_NONE(KEY::A))
		{
			m_pRb->SetVelocity(Vec2(0.f, m_pRb->GetVelocity().y));
			m_pFSM->ChangeState(L"player_run_to_idle");
		}


		if (KEY_NONE(KEY::A) && KEY_NONE(KEY::D))
		{
			m_pFSM->ChangeState(L"player_run_to_idle");
		}*/
		// w 누르면 무조건 jump state
		if (KEY_TAP(KEY::W))
		{
			m_pFSM->SetCurState(L"player_jump");
			return;
		}

		if (m_pGravity->GetGround())
		{
			// [핵심 1] 캔슬 최우선 순위: 구르기
			if (KEY_TAP(KEY::S) || KEY_HOLD(KEY::S))
			{
				m_pFSM->ChangeState(L"player_roll");
				return;
			}

			// [핵심 2] 동시 입력 방지 (A, D 둘 다 누르거나, 둘 다 안 누른 경우)
			if ((KEY_HOLD(KEY::A) && KEY_HOLD(KEY::D)) || (KEY_NONE(KEY::A) && KEY_NONE(KEY::D)))
			{
				m_pFSM->ChangeState(L"player_run_to_idle");
				return; // 브레이크 밟으러 감
			}

			// [핵심 3] 방향키 입력 및 즉각적인 방향 전환(Turn) 처리
			if (KEY_HOLD(KEY::A))
			{
				// 만약 오른쪽을 보고 달리고 있었다면? (방향 전환 순간 감지!)
				if (m_pAnim->GetDir() == 1)
				{
					m_pAnim->SetDir(-1); // 방향을 왼쪽으로 휙 돌림

					// 방향 전환 전용 흙먼지 이펙트를 여기서 1번 흩뿌립니다!
					EvCreateObject(new CEffect(L"player_stompercloud1", m_pOwner->GetPos() + Vec2(0.f, 5.f), m_pOwner->GetScale(), (-1) * m_pAnim->GetDir()), GROUP_TYPE::EFFECT);
					EvCreateObject(new CEffect(L"player_stompercloud2", m_pOwner->GetPos() + Vec2(0.f, 5.f), m_pOwner->GetScale(), (-1) * m_pAnim->GetDir()), GROUP_TYPE::EFFECT);
				}

				m_pRb->SetVelocity(Vec2(-150.f, m_pRb->GetVelocity().y));
			}
			else if (KEY_HOLD(KEY::D))
			{
				// 만약 왼쪽을 보고 달리고 있었다면? (방향 전환 순간 감지!)
				if (m_pAnim->GetDir() == -1)
				{
					m_pAnim->SetDir(1); // 방향을 오른쪽으로 휙 돌림

					// 방향 전환 전용 흙먼지 이펙트를 여기서 1번 흩뿌립니다!
					EvCreateObject(new CEffect(L"player_stompercloud1", m_pOwner->GetPos() + Vec2(0.f, 5.f), m_pOwner->GetScale(), (-1)* m_pAnim->GetDir()), GROUP_TYPE::EFFECT);
					EvCreateObject(new CEffect(L"player_stompercloud2", m_pOwner->GetPos() + Vec2(0.f, 5.f), m_pOwner->GetScale(), (-1)* m_pAnim->GetDir()), GROUP_TYPE::EFFECT);
				}

				m_pRb->SetVelocity(Vec2(150.f, m_pRb->GetVelocity().y));
			}
		}
	}
}

void CPlayerRunState::Enter()
{
	CPlayerState::Enter();

	m_pRb->SetMaxSpeedX(150.f);

	// 달리기 시작할 때 stompercloud 생성
	CEffect* effect = new CEffect();
	CEffect* effect2 = new CEffect();
	// 오른쪽
	if (m_pAnim->GetDir() == 1)
	{
		effect = new CEffect(L"player_stompercloud1", m_pOwner->GetPos() + Vec2(-15.f, 5.f), m_pOwner->GetScale(), (-1) * m_pAnim->GetDir());
		effect2 = new CEffect(L"player_stompercloud2", m_pOwner->GetPos() + Vec2(-15.f, 5.f), m_pOwner->GetScale(), (-1) * m_pAnim->GetDir());
	}
	// 왼쪽
	else if (m_pAnim->GetDir() == -1)
	{
		effect = new CEffect(L"player_stompercloud1", m_pOwner->GetPos() + Vec2(15.f, 5.f), m_pOwner->GetScale(), (-1) * m_pAnim->GetDir());
		effect2 = new CEffect(L"player_stompercloud2", m_pOwner->GetPos() + Vec2(15.f, 5.f), m_pOwner->GetScale(), (-1) * m_pAnim->GetDir());
	}
	EvCreateObject(effect, GROUP_TYPE::EFFECT);
	EvCreateObject(effect2, GROUP_TYPE::EFFECT);

	m_pAnim->Play(L"player_run", true);
}

CState* CPlayerRunState::Clone()
{
	return new CPlayerRunState();
}