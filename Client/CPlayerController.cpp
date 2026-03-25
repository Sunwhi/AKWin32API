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

CPlayerController::CPlayerController(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed)
	: CComponent(_pOwner, _eType), m_bKeyPressed{ false }
{
}

void CPlayerController::update()
{
	update_move();
	update_skill();
	update_state();
}

void CPlayerController::update_move()
{
	Vec2 vCurPos = m_pOwner->GetPos();
	Vec2 vDir = Vec2(0.f, 0.f);

	CStatComponent* pStat = (CStatComponent*)m_pOwner->GetComponent(COMP_TYPE::STAT);

	m_bKeyPressed = false;

	if (KEY_HOLD(KEY::W))
	{
		vDir += Vec2(0.f, -1.f);

		m_bKeyPressed = true;
	}
	if (KEY_HOLD(KEY::S))
	{
		vDir += Vec2(0.f, 1.f);

		m_bKeyPressed = true;
	}
	if (KEY_HOLD(KEY::A))
	{
		vDir += Vec2(-1.f, 0.f);

		m_bKeyPressed = true;
	}
	if (KEY_HOLD(KEY::D))
	{
		vDir += Vec2(1.f, 0.f);

		m_bKeyPressed = true;
	}

	// 방향 크기는 항상 1로 (대각선 예외 처리)
	if(vDir.GetLength() != 0)	vDir.SetNormalized();

	vCurPos += vDir * pStat->GetStat().fSpeed * fDT;
	m_pOwner->SetPos(vCurPos);

}

void CPlayerController::update_state()
{
	CStateMachine* pFSM = (CStateMachine*)m_pOwner->GetComponent(COMP_TYPE::FSM);
	CAnimator* pAnim = (CAnimator*)m_pOwner->GetComponent(COMP_TYPE::RENDER);

	if (KEY_HOLD(KEY::W))
	{
		pFSM->ChangeState(L"Walk");
	}
	if (KEY_HOLD(KEY::S))
	{
		pFSM->ChangeState(L"Walk");
	}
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

	if (!m_bKeyPressed)
	{
		pFSM->ChangeState(L"Idle");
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
