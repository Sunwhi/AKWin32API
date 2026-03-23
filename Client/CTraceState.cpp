#include "pch.h"
#include "CTraceState.h"
#include "CAIComponent.h"
#include "CPlayer.h"
#include "CMonster.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CTimeMgr.h"
#include "CStatComponent.h"

CTraceState::CTraceState()
	: CState(MON_STATE::TRACE)
{
}

CTraceState::~CTraceState()
{
}

void CTraceState::update()
{
	// 타게팅 된 Player를 쫓아간다.
	CAIComponent* pAI = GetAI();
	CPlayer* pPlayer = CSceneMgr::GetInstance()->GetCurPlayer();
	CMonster* pMon = (CMonster*)pAI->GetOwner();

	Vec2 vPlayerPos = pPlayer->GetPos();
	Vec2 vMonPos = pMon->GetPos();

	Vec2 vDir = vPlayerPos - vMonPos;
	if(vDir.GetLength() != 0)
		vDir = vDir.SetNormalized();

	CStatComponent* pMonStat = (CStatComponent*)pMon->GetComponent(COMP_TYPE::STAT);
	float fMonSpeed = pMonStat->GetStat().fSpeed;

	vMonPos += vDir * fMonSpeed * fDT;

	pMon->SetPos(vMonPos);
}

void CTraceState::Enter()
{

}

void CTraceState::Exit()
{
}

CState* CTraceState::Clone()
{
	return new CTraceState();
}


