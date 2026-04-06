#include "pch.h"
#include "CMissile.h"
#include "CTimeMgr.h"
#include "CCore.h"
#include "CMissileMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CSelectGDI.h"
#include "CCollider.h"
#include "CCamera.h"
#include "CStatComponent.h"

CMissile::CMissile()
	: m_fTheta{ 0 },
	  m_vDir{ 0.f, 1.f },
	  m_fSpeed{ 500.f },
	  m_iID{},
	  m_eMissileGroup{},
		m_fDamage{}
{
	m_ptResolution = CCore::GetInstance()->GetResolution();
	this->AddComponent(new CCollider(this, Vec2(0.f, 0.f), Vec2(12.f, 12.f)));
}

CMissile::CMissile(GROUP_TYPE _eMissileGroup, float _fDmg, float _fTheta, Vec2 _vDir, float _fSpeed, int _mID)
	: m_fTheta{ _fTheta },
	  m_vDir{ _vDir },
	  m_fSpeed{ _fSpeed },
	  m_iID{ _mID },
	  m_eMissileGroup{ _eMissileGroup },
		m_fDamage{_fDmg}
{
	m_ptResolution = CCore::GetInstance()->GetResolution();
	this->AddComponent(new CCollider(this, Vec2(0.f, 0.f), Vec2(12.f, 12.f)));
}

CMissile::CMissile(const CMissile& _other)
	: CObject(_other),
	m_fTheta{ _other.m_fTheta },
	m_vDir{ _other.m_vDir },
	m_fSpeed{ _other.m_fSpeed },
	m_eMissileGroup{ _other.m_eMissileGroup },
	m_iID{ _other.m_iID },
	m_ptResolution{_other.m_ptResolution},
	m_fDamage{ _other.m_fDamage }
{
}
 
CMissile::~CMissile()
{
}

void CMissile::init(GROUP_TYPE _eMissileGroup, float _fDmg, Vec2 _vPos, Vec2 _vScale, float _fTheta, Vec2 _vDir, float _fSpeed)
{
	SetPos(_vPos);
	SetScale(_vScale);
	m_fTheta = _fTheta;
	m_vDir = _vDir;
	m_fSpeed = _fSpeed;
	m_eMissileGroup = _eMissileGroup;
	m_fDamage = _fDmg;
	// 오브젝트 풀링은 component까지 그대로 재사용하므로 삭제가 안됨
	// this->AddComponent(new CCollider(this, Vec2(0.f, 0.f), Vec2(12.f, 12.f)));
}

void CMissile::update()
{
	// Object에서 Component들 update호출
	CObject::update();


	Vec2 vPos = GetPos();
	//SetTheta(120.f);
	vPos.x += m_fSpeed * (float)cos(m_fTheta * PI / 180) * fDT;
	vPos.y -= m_fSpeed * (float)sin(m_fTheta * PI / 180) * fDT;
	
	//vPos.x += m_fSpeed * m_vDir.x * fDT;
	//vPos.y -= m_fSpeed * m_vDir.y * fDT;

	if(vPos.x < 0 || vPos.x > m_ptResolution.x || vPos.y < 0 || vPos.y > m_ptResolution.y)
	{
		// 오브젝트 풀에 반환
		EvReturnMissile(this);
		return;
	}

	SetPos(vPos);
}

void CMissile::render(HDC _dc)
{
	// Object에서 Component들 render호출
	CObject::render(_dc);


	Vec2 vPos = GetPos();
	Vec2 vScale = GetScale();
	
	vPos = CCamera::GetInstance()->GetRenderPos(vPos);

	HBRUSH hNewBrush = nullptr;
	if (m_eMissileGroup == GROUP_TYPE::M_MISSILE)
	{
		hNewBrush = CreateSolidBrush(RGB(255, 0, 0));
		//CSelectGDI temp(_dc, BRUSH_TYPE::BLACK);
	}
	else if (m_eMissileGroup == GROUP_TYPE::P_MISSILE)
	{
		hNewBrush = CreateSolidBrush(RGB(0, 0, 0));
		//CSelectGDI temp(_dc, BRUSH_TYPE::RED);
	}

	HBRUSH hOldBrush = (HBRUSH)SelectObject(_dc, hNewBrush);

	Ellipse(_dc, (int)(vPos.x - vScale.x / 2),
		(int)(vPos.y - vScale.y / 2),
		(int)(vPos.x + vScale.x / 2), 
		(int)(vPos.y + vScale.y / 2)); 

	SelectObject(_dc, hOldBrush);
	DeleteObject(hNewBrush);
}

void CMissile::OnCollisionEnter(CCollider* _pOther)
{
	CObject* pAttackedObj = _pOther->GetOwner();
	CStatComponent* pStat = (CStatComponent*)pAttackedObj->GetComponent(COMP_TYPE::STAT);
	pStat->TakeDamage(m_fDamage);

	EvReturnMissile(this);
}

void CMissile::DeleteObj()
{
	EvReturnMissile(this);
}

CObject* CMissile::CloneObj()
{
	return new CMissile(*this);
}
