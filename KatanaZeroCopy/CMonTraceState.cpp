#include "pch.h"
#include "CMonTraceState.h"
#include "CStateMachine.h"
#include "CPlayer.h"
#include "CMonster.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CTimeMgr.h"
#include "CStatComponent.h"

CMonTraceState::CMonTraceState()
	: CState(L"Trace")
{
}

CMonTraceState::~CMonTraceState()
{
}

void CMonTraceState::update()
{
	// 타게팅 된 Player를 쫓아간다.
	CStateMachine* pAI = GetFSM();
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

void CMonTraceState::Enter()
{

}

void CMonTraceState::Exit()
{
}

CState* CMonTraceState::Clone()
{
	return new CMonTraceState();
}


