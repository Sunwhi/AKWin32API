#include "pch.h"
#include "CRigidBody.h"
#include "CObject.h"
#include "CComponent.h"
#include "CTimeMgr.h"


CRigidBody::CRigidBody()
	:  m_vForce{}, m_vAccel{}, m_vVelocity{}, m_fMass{1.f}
	, m_fFricCoeff{ 180.f }, m_fMaxSpeedX{ 450 }, m_fMaxSpeedY{ 1500.f }
{
	m_eCompType = COMP_TYPE::RIGIDBODY;
}

CRigidBody::CRigidBody(CRigidBody& _origin)
	: m_vForce{}, m_vAccel{}, m_vVelocity{}, m_fMass{ _origin.m_fMass }, 
	m_fFricCoeff {_origin.m_fFricCoeff}, m_fMaxSpeedX{ _origin.m_fMaxSpeedX }, 
	m_fMaxSpeedY{ _origin.m_fMaxSpeedY }
{
	m_eCompType = COMP_TYPE::RIGIDBODY;
}

CRigidBody::~CRigidBody()
{
}

void CRigidBody::finalupdate()
{
	if (m_vForce.GetLength() != 0.f)
	{
 		m_vAccel = m_vForce / m_fMass;
	}
	m_vAccel += m_vAccelA;

	m_vVelocity += m_vAccel * fDT;


	Vec2 vDir = m_vVelocity;
	if (vDir.GetLength() != 0)
	{
		vDir.SetNormalized();
	}
	// 속도의 반대 방향으로 마찰력 작용
	Vec2 vFriction = -vDir * m_fFricCoeff * fDT;
	if (m_vVelocity.GetLength() < vFriction.GetLength())
	{
		m_vVelocity = Vec2(0.f, 0.f);
	}
	else
	{
		m_vVelocity += vFriction;
	}

	// 속도 제한 검사
	if (m_fMaxSpeedX < abs(m_vVelocity.x))
	{
		Vec2 vVel = m_vVelocity;
		vVel.SetNormalized();
		// x축 이동만 최대속도 조정
		m_vVelocity.x = vVel.x * m_fMaxSpeedX;
	}
	if (m_fMaxSpeedY < abs(m_vVelocity.y))
	{
		Vec2 vVel = m_vVelocity;
		vVel.SetNormalized();
		// x축 이동만 최대속도 조정
		m_vVelocity.y = vVel.y * m_fMaxSpeedY;
	}

	// Velocity만큼 이동
	Move();

	// 힘 초기화
	m_vForce = Vec2(0.f, 0.f);
	// 가속도 초기화
	// 누적되는 속도는 저장되므로 매 frame마다 더하는 Accel은 초기화해도 된다.
	m_vAccel = Vec2(0.f, 0.f);
}

void CRigidBody::Move()
{
	Vec2 vPos = m_pOwner->GetPos();

	vPos += m_vVelocity * fDT;

	m_pOwner->SetPos(vPos);
}

CComponent* CRigidBody::Clone()
{
	return new CRigidBody(*this);
}

void CRigidBody::SaveComponent(FILE* _pFile)
{
	fwrite(&m_fMass, sizeof(float), 1, _pFile);
	fwrite(&m_fMaxSpeedX, sizeof(float), 1, _pFile);
	fwrite(&m_fMaxSpeedY, sizeof(float), 1, _pFile);
	fwrite(&m_fFricCoeff, sizeof(float), 1, _pFile);
}

void CRigidBody::LoadComponent(FILE* _pFile)
{
	fread(&m_fMass, sizeof(float), 1, _pFile);
	fread(&m_fMaxSpeedX, sizeof(float), 1, _pFile);
	fread(&m_fMaxSpeedY, sizeof(float), 1, _pFile);
	fread(&m_fFricCoeff, sizeof(float), 1, _pFile);

	m_vForce = { 0.f,0.f };
	m_vVelocity = { 0.f,0.f };
	m_vAccel = { 0.f,0.f };
	m_vAccelA = { 0.f,0.f };

}
