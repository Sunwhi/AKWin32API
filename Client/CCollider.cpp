#include "pch.h"
#include "CCollider.h"
#include "CObject.h"
#include "CSelectGDI.h"

CCollider::CCollider(CObject* _pOwner, Vec2 _vOffsetPos, Vec2 _vScale)
	: CComponent(_pOwner), m_vOffsetPos{ _vOffsetPos }, m_vScale{ _vScale },
	  m_iID{ g_iNextID++ }
{

}

CCollider::CCollider(const CCollider& _origin)
	:	CComponent{ nullptr },
		m_vOffsetPos{ _origin.m_vOffsetPos },
		m_vScale{ _origin.m_vScale },
		m_iID{ g_iNextID++ }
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
}

void CCollider::render(HDC _dc)
{
	CSelectGDI temp1(_dc, BRUSH_TYPE::HOLLOW);
	CSelectGDI temp2(_dc, PEN_TYPE::GREEN);
	
	Rectangle(_dc, 
		(int)(m_vFinalPos.x - m_vScale.x / 2.f),
		(int)(m_vFinalPos.y - m_vScale.y / 2.f),
		(int)(m_vFinalPos.x + m_vScale.x / 2.f),
		(int)(m_vFinalPos.y + m_vScale.y / 2.f));
}		

