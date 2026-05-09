#include "pch.h"
#include "CGravity.h"
#include "CRigidBody.h"

CGravity::CGravity()
	: m_bIsGround{ false }, m_fGravityMag{ 500.f }
{
	m_eCompType = COMP_TYPE::GRAVITY;
}

CGravity::CGravity(CGravity& _pOrigin)
	: m_bIsGround{ _pOrigin.m_bIsGround }, m_fGravityMag{ _pOrigin.m_fGravityMag }
{
	m_eCompType = COMP_TYPE::GRAVITY;
}

CGravity::~CGravity()
{
}

void CGravity::finalupdate()
{
	if (!m_bIsGround)
	{
		CRigidBody* pRb = (CRigidBody*)(m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY));
		pRb->SetAccelAlpha(Vec2(0.f, m_fGravityMag));
	}
	else
	{
		CRigidBody* pRb = (CRigidBody*)(m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY));
		pRb->SetAccelAlpha(Vec2(0.f, 0.f));
	}
}

CComponent* CGravity::Clone()
{
	return new CGravity(*this);
}

void CGravity::SetGround(bool _bGround)
{
	m_bIsGround = _bGround;

	if (_bGround)
	{
		CRigidBody* pRb = (CRigidBody*)(m_pOwner->GetComponent(COMP_TYPE::RIGIDBODY));

		// y축 방향의 힘을 0으로
		Vec2 vV = pRb->GetVelocity();
		pRb->SetVelocity(Vec2(vV.x, 0.f));
	}
}


void CGravity::SaveComponent(FILE* _pFile)
{
	fwrite(&m_fGravityMag, sizeof(float), 1, _pFile);
}

void CGravity::LoadComponent(FILE* _pFile)
{
	fread(&m_fGravityMag, sizeof(float), 1, _pFile);
	
	m_bIsGround = false;
}
