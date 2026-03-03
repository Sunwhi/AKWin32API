#include "pch.h"
#include "CMissile.h"
#include "CTimeMgr.h"
#include "CCore.h"
#include "CMissileMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"

CMissile::CMissile()
	: m_fTheta{ 0 },
	  m_vDir{ 0.f, 1.f },
	  m_fSpeed{ 500.f },
	  m_iID{ -1 },
	  m_eMissileGroup{}
{
	m_ptResolution = CCore::GetInstance()->GetResolution();
}

CMissile::CMissile(GROUP_TYPE _eMissileGroup, float _fTheta, Vec2 _vDir, float _fSpeed, int _mID)
	: m_fTheta{ _fTheta },
	  m_vDir{ _vDir },
	  m_fSpeed{ _fSpeed },
	  m_iID{ _mID },
	  m_eMissileGroup{ _eMissileGroup }
{
	m_ptResolution = CCore::GetInstance()->GetResolution();
}

CMissile::~CMissile()
{
}

void CMissile::init(GROUP_TYPE _eMissileGroup, Vec2 _vPos, Vec2 _vScale, float _fTheta, Vec2 _vDir, float _fSpeed)
{
	SetPos(_vPos);
	SetScale(_vScale);
	m_fTheta = _fTheta;
	m_vDir = _vDir;
	m_fSpeed = _fSpeed;
	m_eMissileGroup = _eMissileGroup;
}

void CMissile::update()
{
	Vec2 vPos = GetPos();
	//SetTheta(120.f);
	vPos.x += m_fSpeed * (float)cos(m_fTheta * PI / 180) * fDT;
	vPos.y -= m_fSpeed * (float)sin(m_fTheta * PI / 180) * fDT;
	
	//vPos.x += m_fSpeed * m_vDir.x * fDT;
	//vPos.y -= m_fSpeed * m_vDir.y * fDT;

	if(vPos.x < 0 || vPos.x > m_ptResolution.x || vPos.y < 0 || vPos.y > m_ptResolution.y)
	{
		// 오브젝트 풀에 반환
		CMissileMgr::GetInstance()->ReturnMissile(GetID());
		SetDead();
	}

	SetPos(vPos);
}

void CMissile::render(HDC _dc)
{
	Vec2 vPos = GetPos();
	Vec2 vScale = GetScale();

	HBRUSH hNewBrush = nullptr;
	if (m_eMissileGroup == GROUP_TYPE::M_MISSILE)
	{
		hNewBrush = CreateSolidBrush(RGB(255, 0, 0));
	}
	else if (m_eMissileGroup == GROUP_TYPE::P_MISSILE)
	{
		hNewBrush = CreateSolidBrush(RGB(0, 0, 0));
	}

	HBRUSH hOldBrush = (HBRUSH)SelectObject(_dc, hNewBrush);

	Ellipse(_dc, (int)(vPos.x - vScale.x / 2),
		(int)(vPos.y - vScale.y / 2),
		(int)(vPos.x + vScale.x / 2), 
		(int)(vPos.y + vScale.y / 2)); 

	SelectObject(_dc, hOldBrush);
	DeleteObject(hNewBrush);
}
