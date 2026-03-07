#include "pch.h"
#include "CScene_Tool.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CObject.h"
#include "CCollisionMgr.h"

CScene_Tool::CScene_Tool()
{
}

CScene_Tool::~CScene_Tool()
{
}

void CScene_Tool::Enter()
{
	LoadStoredObj();

	// 충돌 지정
	// Player그룹과 Monster그룹 간의 충돌체크
	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MONSTER);
	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::P_MISSILE, GROUP_TYPE::MONSTER);
}

void CScene_Tool::Exit()
{
	StoreLoadObj();
	DeleteArrObj();
	CCollisionMgr::GetInstance()->Reset();
}

void CScene_Tool::update()
{
	CScene::update();

	if (KEY_TAP(KEY::ENTER))
	{
		EvChangeScene(SCENE_TYPE::START);
	}
}
