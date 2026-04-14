#include "pch.h"
#include "CPlayerState.h"
#include "CStateMachine.h"
#include "CObject.h"
#include "CGravity.h"
#include "CAnimation.h"
#include "CRigidBody.h"
#include "CPlayerController.h"

CPlayerState::CPlayerState(const wstring& _strState)
	: CState(_strState), m_pAnim{nullptr}, m_pFSM{nullptr}, m_pGravity{nullptr}, m_pOwner{nullptr}
	, m_pPlayerController{ nullptr }, m_pRb{ nullptr }
{
}

void CPlayerState::Enter()
{
	m_pFSM = GetFSM();
	m_pOwner = m_pFSM->GetOwner();
	m_pGravity = (CGravity*)m_pOwner->GetComponent(COMP_TYPE::GRAVITY);
	m_pAnim = (CAnimator*)m_pOwner->GetComponent(COMP_TYPE::RENDER);
	m_pRb = (CRigidBody*)m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY);
	m_pPlayerController = (CPlayerController*)m_pOwner->GetComponent(COMP_TYPE::PLAYER_CONTROL);
}

CState* CPlayerState::Clone()
{
	return new CPlayerState(L"");
}


CPlayerState::~CPlayerState()
{
}
