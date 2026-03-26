#include "pch.h"
#include "CPlayerController.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSpreadShoot.h"
#include "CRigidBody.h"
#include "CStateMachine.h"
#include "CStatComponent.h"
#include "CAnimator.h"
#include "CGravity.h"

CPlayerController::CPlayerController(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed)
	: CComponent(_pOwner, _eType), m_bKeyPressed{ false }
{
}

void CPlayerController::update()
{
	//update_state();
	//update_move();
	update_skill();
}

void CPlayerController::update_move()
{
	Vec2 vCurPos = m_pOwner->GetPos();
	Vec2 vDir = Vec2(0.f, 0.f);

	CStatComponent* pStat = (CStatComponent*)m_pOwner->GetComponent(COMP_TYPE::STAT);
	CRigidBody* pRb = (CRigidBody*)m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY);

	m_bKeyPressed = false;

	/*if (KEY_HOLD(KEY::W))
	{
		pRb->AddForce(Vec2(0.f, -100.f));
		m_bKeyPressed = true;
	}
	if (KEY_HOLD(KEY::S))
	{
		pRb->AddForce(Vec2(0.f, 100.f));
		m_bKeyPressed = true;
	}*/
	if (KEY_HOLD(KEY::A))
	{
		pRb->AddForce(Vec2(-200.f, 0.f));
		m_bKeyPressed = true;
	}
	if (KEY_HOLD(KEY::D))
	{
		pRb->AddForce(Vec2(200.f, 0.f));
		m_bKeyPressed = true;
	}
	if (KEY_TAP(KEY::A))
	{
		pRb->SetVelocity(Vec2(-100.f, pRb->GetVelocity().y));
		m_bKeyPressed = true;
	}
	if (KEY_TAP(KEY::D))
	{
		pRb->SetVelocity(Vec2(100.f, pRb->GetVelocity().y));
		m_bKeyPressed = true;
	}
	if (KEY_TAP(KEY::SPACE))
	{
 		pRb->SetVelocity(Vec2(pRb->GetVelocity().x, -300.f));
		m_bKeyPressed = true;
	}

}

void CPlayerController::update_state()
{
	CStateMachine* pFSM = (CStateMachine*)m_pOwner->GetComponent(COMP_TYPE::FSM);
	CAnimator* pAnim = (CAnimator*)m_pOwner->GetComponent(COMP_TYPE::RENDER);
	CRigidBody* pRb = (CRigidBody*)m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY);
	CGravity* pGravity = (CGravity*)m_pOwner->GetComponent(COMP_TYPE::GRAVITY);

	// space바 누르면 무조건 jump state
	if (KEY_TAP(KEY::SPACE))
	{
		pFSM->ChangeState(L"Jump");
		return;
	}

	// 공중에서는 Walk나 Idle로 상태전환 X
	if (!pGravity->GetGround())
	{
		if (KEY_TAP(KEY::SPACE))
		{
			pFSM->ChangeState(L"Jump");
		}
		// 공중에서 방향 전환
		if (KEY_HOLD(KEY::A))
		{
			if (pAnim->GetDir() == 1)	pAnim->SetDir(-1);
		}
		if (KEY_HOLD(KEY::D))
		{
			if (pAnim->GetDir() == -1)	pAnim->SetDir(1);
		}
	}
	// 바닥에서만 상태전환
	else
	{
		/*if (KEY_HOLD(KEY::W))
		{
			pFSM->ChangeState(L"Walk");
		}
		if (KEY_HOLD(KEY::S))
		{
			pFSM->ChangeState(L"Walk");
		}*/
		if (KEY_HOLD(KEY::A))
		{
			if (pAnim->GetDir() == 1)	pAnim->SetDir(-1);

			pFSM->ChangeState(L"Walk");
		}
		if (KEY_HOLD(KEY::D))
		{
			if (pAnim->GetDir() == -1)	pAnim->SetDir(1);

			pFSM->ChangeState(L"Walk");
		}

		float speed = pRb->GetSpeed();
		if (!m_bKeyPressed && pRb->GetSpeed() < 10.f)
		{
			pFSM->ChangeState(L"Idle");
		}
	}

}

void CPlayerController::update_skill()
{
	if (KEY_TAP(KEY::M))
	{
		CSpreadShoot* pSS = (CSpreadShoot*)m_pOwner->GetComponent(COMP_TYPE::SHOOT);
		if (pSS != nullptr)
		{
			pSS->CreateMissile();
		}
	}
}

CComponent* CPlayerController::Clone()
{
	return new CPlayerController(*this);
}
