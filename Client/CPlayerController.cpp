#include "pch.h"
#include "CPlayerController.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSpreadShoot.h"
#include "CRigidBody.h"
#include "CStateMachine.h"

CPlayerController::CPlayerController(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed)
	: CComponent(_pOwner, _eType), m_fSpeed{ _fSpeed }
{
}

void CPlayerController::update()
{
	Vec2 curPos = m_pOwner->GetPos();

	CRigidBody* pRb = (CRigidBody*)m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY);
	CStateMachine* pFSM = (CStateMachine*)m_pOwner->GetComponent(COMP_TYPE::FSM);

	if (KEY_HOLD(KEY::W))
	{
		pRb->AddForce(Vec2(0.f, -200.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::S))
	{
		pRb->AddForce(Vec2(0.f, 200.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::A))
	{
		pRb->AddForce(Vec2(-200.f, 0.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::D))
	{
		pRb->AddForce(Vec2(200.f, 0.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_TAP(KEY::M))
	{
		CSpreadShoot* pSS = (CSpreadShoot*)m_pOwner->GetComponent(COMP_TYPE::SHOOT);
		if (pSS != nullptr)
		{
			pSS->CreateMissile();
		}
	}
	if (KEY_TAP(KEY::SPACE))
	{
		pFSM->ChangeState(L"Jump");
	}

	/*if (KEY_TAP(KEY::W))
	{
		pRb->AddVelocity(Vec2(0.f, -200.f));
	}
	if (KEY_TAP(KEY::S))
	{
		pRb->AddVelocity(Vec2(0.f, 200.f));
	}
	if (KEY_TAP(KEY::A))
	{
		pRb->AddVelocity(Vec2(-200.f, 0.f));
	}
	if (KEY_TAP(KEY::D))
	{
		pRb->AddVelocity(Vec2(200.f, 0.f));
	}*/
}

CComponent* CPlayerController::Clone()
{
	return new CPlayerController(*this);
}


