#include "pch.h"
#include "CCollider.h"
#include "CObject.h"
#include "CSelectGDI.h"
#include "CCamera.h"

CCollider::CCollider(CObject* _pOwner, Vec2 _vOffsetPos, Vec2 _vScale)
	: CComponent(_pOwner, COMP_TYPE::COLLIDER), m_vOffsetPos{ _vOffsetPos }, m_vScale{ _vScale },
	  m_iID{ g_iNextID++ }, m_iColCount{ 0 }
{
}

CCollider::CCollider(const CCollider& _origin)
	:	CComponent{ _origin.m_pOwner ,COMP_TYPE::COLLIDER},
		m_vOffsetPos{ _origin.m_vOffsetPos },
		m_vScale{ _origin.m_vScale },
		m_iID{ g_iNextID++ },
		m_iColCount{ _origin.m_iColCount }
{
}

CCollider::~CCollider()
{
}

void CCollider::finalupdate()
{
	// Object의 위치를 따라간다.
	Vec2 vObjPos = m_pOwner->GetPos();
	m_vFinalPos = m_vOffsetPos + vObjPos;

	assert(0 <= m_iColCount);
}

void CCollider::render(HDC _dc)
{
	PEN_TYPE ePen = PEN_TYPE::GREEN;

	if (m_iColCount) ePen = PEN_TYPE::RED;

	CSelectGDI temp1(_dc, BRUSH_TYPE::HOLLOW);
	CSelectGDI temp2(_dc, ePen);
	
	m_vFinalPos = CCamera::GetInstance()->GetRenderPos(m_vFinalPos);
	Rectangle(_dc, 
		(int)(m_vFinalPos.x - m_vScale.x / 2.f),
		(int)(m_vFinalPos.y - m_vScale.y / 2.f),
		(int)(m_vFinalPos.x + m_vScale.x / 2.f),
		(int)(m_vFinalPos.y + m_vScale.y / 2.f));
}

void CCollider::OnSceneEnter()
{
	m_iColCount = 0;
}

CComponent* CCollider::Clone()
{
	return new CCollider(*this);
}

void CCollider::OnCollision(CCollider* _pOther)
{
	m_pOwner->OnCollision(_pOther);
}

void CCollider::OnCollisionEnter(CCollider* _pOther)
{
	m_iColCount++;
	m_pOwner->OnCollisionEnter(_pOther);
}

void CCollider::OnCollisionExit(CCollider* _pOther)
{
	m_iColCount--;
	m_pOwner->OnCollisionExit(_pOther);
}