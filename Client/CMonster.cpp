#include "pch.h"
#include "CMonster.h"
#include "CTimeMgr.h"
#include "CMissile.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CMonMissile.h"
#include "CMovementComponent.h"
#include "CRenderComponent.h"
#include "CShootComponent.h"

CMonster::CMonster(Vec2 _vPos, Vec2 _vScale, Vec2 _vCenterPos, float _fSpeed)
	: m_vCenterPos{_vCenterPos},
	  m_fSpeed{_fSpeed},
	  m_pMoveComponent{ nullptr },
	  m_pRenderComponent{ nullptr },
	  m_pShootComponent{ nullptr }
{
	SetPos(_vPos);
	SetScale(_vScale);
}

CMonster::~CMonster()
{
	if (m_pMoveComponent != nullptr) delete m_pMoveComponent;
	if (m_pRenderComponent != nullptr) delete m_pRenderComponent;
}

//void CMonster::CreateMissile()
//{
//	Vec2 vCurPos = GetPos();
//	Vec2 vCurScale = GetScale();
//
//	CMissile* missile = new CMonMissile;
//	missile->SetPos(Vec2(vCurPos.x, vCurPos.y + vCurScale.y / 2));
//	missile->SetScale(Vec2(15.f, 15.f));
//	missile->SetSpeed(400.f);
//	missile->SetDir(Vec2(0.f, -1.f));
//
//	CScene* curScene = CSceneMgr::GetInstance()->GetCurScene();
//	curScene->AddObject(missile, GROUP_TYPE::MISSILE);
//
//}

void CMonster::update()
{
	m_pMoveComponent->update(this);
	if (m_pShootComponent != nullptr)
	{
		m_pShootComponent->update();
	}
}

void CMonster::render(HDC _dc)
{
	m_pRenderComponent->render(this, _dc);
}
