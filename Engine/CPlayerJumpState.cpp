#include "pch.h"
#include "CPlayerJumpState.h"
#include "CAnimator.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CGravity.h"
#include "CRigidBody.h"

CPlayerJumpState::CPlayerJumpState()
    : CState(L"player_jump")
{
}

CPlayerJumpState::~CPlayerJumpState()
{
}

void CPlayerJumpState::update()
{
    CStateMachine* pFSM = GetFSM();
    CObject* pOwner = pFSM->GetOwner();
    CGravity* pGravity = (CGravity*)pOwner->GetComponent(COMP_TYPE::GRAVITY);
	CAnimator* pAnim = (CAnimator*)pOwner->GetComponent(COMP_TYPE::RENDER);
	CRigidBody* pRb = (CRigidBody*)pOwner->GetComponent(COMP_TYPE::RIGIDBODY);

	// 공중에서는 Walk나 Idle로 상태전환 X
	if (!pGravity->GetGround())
	{
		//if (KEY_TAP(KEY::SPACE))
		//{
		//	pFSM->ChangeState(L"Jump");
		//}
		//// 공중에서 방향 전환
		//if (KEY_HOLD(KEY::A))
		//{
		//	if (pAnim->GetDir() == 1)	pAnim->SetDir(-1);
		//	pRb->AddForce(Vec2(-200.f, 0.f));
		//}
		//if (KEY_HOLD(KEY::D))
		//{
		//	if (pAnim->GetDir() == -1)	pAnim->SetDir(1);
		//	pRb->AddForce(Vec2(200.f, 0.f));
		//}

		//if (KEY_TAP(KEY::A))
		//{
		//	Vec2 vVel = pRb->GetVelocity();
		//	pRb->SetVelocity(Vec2(-100.f, vVel.y));
		//}
		//if (KEY_TAP(KEY::D))
		//{
		//	Vec2 vVel = pRb->GetVelocity();
		//	pRb->SetVelocity(Vec2(100.f, vVel.y));
		//}
	}
	else
	{
		pFSM->ChangeState(L"player_idle");
	}


	if (KEY_TAP(KEY::SPACE))
	{
		pRb->SetVelocity(Vec2(pRb->GetVelocity().x, -300.f));
	}
}

void CPlayerJumpState::Enter()
{
    CStateMachine* pFSM = GetFSM();
    CAnimator* pAnim = (CAnimator*)pFSM->GetOwner()->GetComponent(COMP_TYPE::RENDER);
    pAnim->Play(L"player_jump", true);
}

CState* CPlayerJumpState::Clone()
{
    return new CPlayerJumpState;
}
