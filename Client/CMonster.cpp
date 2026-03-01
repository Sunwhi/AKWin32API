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

CMonster::CMonster(Vec2 _vPos, Vec2 _vScale)
	: CObject(_vPos,_vScale)
{
}

CMonster::~CMonster()
{
}
