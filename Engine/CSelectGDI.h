#pragma once
class CSelectGDI
{

private:
	HDC			m_hDC;
	HBRUSH		m_hDefaultBrush;
	HPEN		m_hDefaultPen;

public:
	CSelectGDI(HDC _dc, BRUSH_TYPE _eType);
	CSelectGDI(HDC _dc, PEN_TYPE _eType);
	~CSelectGDI();
};

