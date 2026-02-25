#include "pch.h"
#include "CMissile.h"
#include "CTimeMgr.h"

CMissile::CMissile()
	: m_fTheta{0},
	  m_vDir{ 1.f, 1.f },
	  m_fSpeed{ 500.f }
{
}

CMissile::~CMissile()
{
}

void CMissile::update()
{
	Vec2 vPos = GetPos();
	/*SetTheta(120.f);
	vPos.x += m_fSpeed * cos(m_fTheta * PI / 180) * fDT;
	vPos.y -= m_fSpeed * sin(m_fTheta * PI / 180) * fDT;*/
	
	vPos.x += m_fSpeed * m_vDir.x * fDT;
	vPos.y -= m_fSpeed * m_vDir.y * fDT;

	SetPos(vPos);
}

void CMissile::render(HDC _dc)
{
	Vec2 vPos = GetPos();
	Vec2 vScale = GetScale();
	Ellipse(_dc, (int)(vPos.x - vScale.x / 2),
		(int)(vPos.y - vScale.y / 2),
		(int)(vPos.x + vScale.x / 2), 
		(int)(vPos.y + vScale.y / 2)); 
}
