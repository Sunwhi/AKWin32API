#include "pch.h"
#include "CMonster.h"
#include "CTimeMgr.h"
#include "CMissile.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CMonMissile.h"

CMonster::CMonster()
	: m_vCenterPos{ Vec2(640.f , .0f)},
	  m_fSpeed{ 100.f }
{
}

CMonster::~CMonster()
{
}

void CMonster::CreateMissile()
{
	Vec2 vCurPos = GetPos();
	Vec2 vCurScale = GetScale();

	CMissile* missile = new CMonMissile;
	missile->SetPos(Vec2(vCurPos.x, vCurPos.y + vCurScale.y / 2));
	missile->SetScale(Vec2(15.f, 15.f));
	missile->SetSpeed(400.f);
	missile->SetDir(Vec2(1,-2));

	CScene* curScene = CSceneMgr::GetInstance()->GetCurScene();
	curScene->AddObject(missile, GROUP_TYPE::MISSILE);

}
