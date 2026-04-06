#include "pch.h"
#include "CMonMissile.h"

void CMonMissile::render(HDC _dc)
{
	HBRUSH hRedBrush = CreateSolidBrush(RGB(255,0,0));
	HBRUSH hOldBrush = (HBRUSH)SelectObject(_dc, hRedBrush);


	Vec2 vPos = GetPos();
	Vec2 vScale = GetScale();
	Ellipse(_dc, (int)(vPos.x - vScale.x / 2),
		(int)(vPos.y - vScale.y / 2),
		(int)(vPos.x + vScale.x / 2),
		(int)(vPos.y + vScale.y / 2));

	SelectObject(_dc, hOldBrush);
	DeleteObject(hRedBrush);
}