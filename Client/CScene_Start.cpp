#include "pch.h"
#include "CScene_Start.h"
#include "CObject.h"
#include "CPlayer.h"
#include "CMonster.h"
#include "CCore.h"

CScene_Start::CScene_Start()
{
}

CScene_Start::~CScene_Start()
{
}

void CScene_Start::Enter()
{
	// Player Object 추가
	CObject* pObjPlayer = new CPlayer;

	pObjPlayer->SetPos(Vec2(640.f, 360.f));
	pObjPlayer->SetScale(Vec2(100, 100));

	AddObject(pObjPlayer, GROUP_TYPE::PLAYER);


	// Monster Object 추가
	int iMonsterCount = 10;
	float fScale = 50.f;
	float fMaxDistance = 50.f;

	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	float fTemp = (vResolution.x - ((fMaxDistance + fScale / 2) * 2)) / (iMonsterCount - 1);

	CMonster* pObjMonster = nullptr;
	for (int i = 0; i < iMonsterCount; i++)
	{
		pObjMonster = new CMonster;
		pObjMonster->SetPos(Vec2((fMaxDistance + fScale / 2) + (i * fTemp), 100.f));
		pObjMonster->SetScale(Vec2(fScale, fScale));
		pObjMonster->SetCenterPos(pObjMonster->GetPos());
		pObjMonster->SetMaxDistance(fMaxDistance);
		AddObject(pObjMonster, GROUP_TYPE::MONSTER);
	}
}

void CScene_Start::Exit()
{
}

