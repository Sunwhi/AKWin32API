#include "pch.h"
#include "CPlayerWalkState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CGravity.h"
#include "CRigidBody.h"

CPlayerWalkState::CPlayerWalkState()
	: CState(L"Walk")
{
}

CPlayerWalkState::~CPlayerWalkState()
{
}

void CPlayerWalkState::update()
{
	CStateMachine* pFSM = GetFSM();
	CObject* pOwner = pFSM->GetOwner();
	CGravity* pGravity = (CGravity*)pOwner->GetComponent(COMP_TYPE::GRAVITY);
	CAnimator* pAnim = (CAnimator*)pOwner->GetComponent(COMP_TYPE::RENDER);
	CRigidBody* pRb = (CRigidBody*)pOwner->GetComponent(COMP_TYPE::RIGIDBODY);

	// space바 누르면 무조건 jump state
	if (KEY_TAP(KEY::SPACE))
	{
		pFSM->ChangeState(L"Jump");
		pRb->SetVelocity(Vec2(pRb->GetVelocity().x, -300.f));
		return;
	}

	if (pGravity->GetGround())
	{
		if (KEY_HOLD(KEY::A))
		{
			if (pAnim->GetDir() == 1)	pAnim->SetDir(-1);
		}
		if (KEY_HOLD(KEY::D))
		{
			if (pAnim->GetDir() == -1)	pAnim->SetDir(1);
		}

		float speed = pRb->GetSpeed();
		if (!CKeyMgr::GetInstance()->GetKeyPressed() && pRb->GetSpeed() < 10.f)
		{
			pFSM->ChangeState(L"Idle");
		}
	}


	if (KEY_HOLD(KEY::A))
	{
		pRb->AddForce(Vec2(-200.f, 0.f));
	}
	if (KEY_HOLD(KEY::D))
	{
		pRb->AddForce(Vec2(200.f, 0.f));
	}
	if (KEY_TAP(KEY::A))
	{
		pRb->SetVelocity(Vec2(-100.f, pRb->GetVelocity().y));
	}
	if (KEY_TAP(KEY::D))
	{
		pRb->SetVelocity(Vec2(100.f, pRb->GetVelocity().y));
	}
}

void CPlayerWalkState::Enter()
{
	CStateMachine* pFSM = GetFSM();
	CAnimator* pAnim = (CAnimator*)pFSM->GetOwner()->GetComponent(COMP_TYPE::RENDER);
	pAnim->Play(L"player_walk", true);
}

CState* CPlayerWalkState::Clone()
{
	return new CPlayerWalkState();
}
