#include "pch.h"
#include "CMissile.h"
#include "CTimeMgr.h"

CMissile::CMissile()
	: m_fTheta{0},
	  m_vDir{ 0.f, 1.f },
	  m_fSpeed{ 500.f },
	  m_iID{ -1 }
{
}

CMissile::CMissile(float _fTheta, Vec2 _vDir, float _fSpeed, int _mID)
	: m_fTheta{ _fTheta },
	  m_vDir{ _vDir },
	  m_fSpeed{ _fSpeed },
	  m_iID{ _mID }
{
}

CMissile::~CMissile()
{
}

void CMissile::init(Vec2 _vPos, Vec2 _vScale, float _fTheta, Vec2 _vDir, float _fSpeed)
{
	SetPos(_vPos);
	SetScale(_vScale);
	m_fTheta = _fTheta;
	m_vDir = _vDir;
	m_fSpeed = _fSpeed;
}

void CMissile::update()
{
	Vec2 vPos = GetPos();
	//SetTheta(120.f);
	vPos.x += m_fSpeed * (float)cos(m_fTheta * PI / 180) * fDT;
	vPos.y -= m_fSpeed * (float)sin(m_fTheta * PI / 180) * fDT;
	
	//vPos.x += m_fSpeed * m_vDir.x * fDT;
	//vPos.y -= m_fSpeed * m_vDir.y * fDT;

	SetPos(vPos);
}

void CMissile::render(HDC _dc)
{
	Vec2 vPos = GetPos();
	Vec2 vScale = GetScale();
	HBRUSH hRedBrush = CreateSolidBrush(RGB(255, 0, 0));
	HBRUSH hOldBrush = (HBRUSH)SelectObject(_dc, hRedBrush);

	Ellipse(_dc, (int)(vPos.x - vScale.x / 2),
		(int)(vPos.y - vScale.y / 2),
		(int)(vPos.x + vScale.x / 2), 
		(int)(vPos.y + vScale.y / 2)); 

	SelectObject(_dc, hOldBrush);
	DeleteObject(hRedBrush);
}
