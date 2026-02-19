#include "pch.h"
#include "CPlayerMissile.h"

void CPlayerMissile::render(HDC _dc)
{
	HBRUSH hBlackBrush = CreateSolidBrush(RGB(0, 0, 0));
	HBRUSH hOldBrush = (HBRUSH)SelectObject(_dc, hBlackBrush);

	Vec2 vPos = GetPos();
	Vec2 vScale = GetScale();
	Ellipse(_dc, (int)(vPos.x - vScale.x / 2),
		(int)(vPos.y - vScale.y / 2),
		(int)(vPos.x + vScale.x / 2),
		(int)(vPos.y + vScale.y / 2));

	SelectObject(_dc, hOldBrush);
	DeleteObject(hBlackBrush);
}