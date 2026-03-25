#include "pch.h"
#include "CPlayerController.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSpreadShoot.h"
#include "CRigidBody.h"
#include "CStateMachine.h"
#include "CStatComponent.h"

CPlayerController::CPlayerController(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed)
	: CComponent(_pOwner, _eType), m_fSpeed{ _fSpeed }
{
}

void CPlayerController::update()
{
	Vec2 curPos = m_pOwner->GetPos();

	CRigidBody* pRb = (CRigidBody*)m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY);
	CStateMachine* pFSM = (CStateMachine*)m_pOwner->GetComponent(COMP_TYPE::FSM);
	CStatComponent* pStat = (CStatComponent*)m_pOwner->GetComponent(COMP_TYPE::STAT);

	if (KEY_HOLD(KEY::W))
	{
		Vec2 vPos = m_pOwner->GetPos();
		vPos += Vec2(0.f, -1.f) * pStat->GetStat().fSpeed * fDT;
		m_pOwner->SetPos(vPos);
		//pRb->AddForce(Vec2(0.f, -200.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::S))
	{
		Vec2 vPos = m_pOwner->GetPos();
		vPos += Vec2(0.f, 1.f) * pStat->GetStat().fSpeed * fDT;
		m_pOwner->SetPos(vPos);
		//pRb->AddForce(Vec2(0.f, 200.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::A))
	{
		Vec2 vPos = m_pOwner->GetPos();
		vPos += Vec2(-1.f, 0.f) * pStat->GetStat().fSpeed * fDT;
		m_pOwner->SetPos(vPos);
		//pRb->AddForce(Vec2(-200.f, 0.f));
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::D))
	{
		Vec2 vPos = m_pOwner->GetPos();
		vPos += Vec2(1.f, 0.f) * pStat->GetStat().fSpeed * fDT;
		m_pOwner->SetPos(vPos);
		//pRb->AddForce(Vec2(200.f, 0.f));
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


