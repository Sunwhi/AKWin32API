#include "pch.h"
#include "CSelectGDi.h"
#include "CCore.h"

CSelectGDI::CSelectGDI(HDC _dc, BRUSH_TYPE _eType)
	:	m_hDC{_dc},
		m_hDefaultBrush{ nullptr },
		m_hDefaultPen{ nullptr }
{
	m_hDefaultBrush = (HBRUSH)SelectObject(_dc, CCore::GetInstance()->GetBrush(_eType));
}

CSelectGDI::CSelectGDI(HDC _dc, PEN_TYPE _eType)
	:	m_hDC{ _dc },
		m_hDefaultBrush{ nullptr },
		m_hDefaultPen{ nullptr }
{
	m_hDefaultPen = (HPEN)SelectObject(_dc, CCore::GetInstance()->GetPen(_eType));
}

CSelectGDI::~CSelectGDI()
{
	SelectObject(m_hDC, m_hDefaultBrush);
	SelectObject(m_hDC, m_hDefaultPen);
}
