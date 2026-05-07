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

CPlayerController::CPlayerController()
	: m_bKeyPressed{ false }
{
	m_eCompType = COMP_TYPE::SCRIPT;
	m_eType = SCRIPT_TYPE::PLAYER_CONTROLLER;
}
CPlayerController::~CPlayerController()
{
}

void CPlayerController::update()
{
	//update_skill();
	update_KeyPressed();
}

void CPlayerController::update_KeyPressed()
{
	if (KEY_HOLD(KEY::A) || KEY_HOLD(KEY::D) || KEY_HOLD(KEY::W))
	{
		m_bKeyPressed = true;
	}
	else
	{
		m_bKeyPressed = false;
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

void CPlayerController::SaveComponent(FILE* _pFile)
{
}

void CPlayerController::LoadComponent(FILE* _pFile)
{
}
