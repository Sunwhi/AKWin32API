#include "pch.h"
//#include "CMonsterFactory.h"
//#include "CMonster.h"
//#include "CTexComponent.h"
//#include "CsceneMgr.h"
//#include "CScene.h"
//#include "COutOfBound.h"
//#include "CCore.h"
//#include "CLifeTime.h"
//#include "CCollider.h"
//#include "CFixComponent.h"
//#include "CStateMachine.h"
//#include "CMonIdleState.h"
//#include "CMonTraceState.h"
//#include "CStatComponent.h"
//#include "CRigidBody.h"
//
//CMonster* CMonsterFactory::CreateMonster(MON_TYPE _eType, Vec2 _vPos, Vec2 _vScale, Vec2 _vCenterPos)
//{
//	CMonster* pMon = new CMonster(_vPos, _vScale);
//	pMon->AddComponent(new CCollider(pMon, Vec2(0.f, 0.f), Vec2(30.f,50.f)));
//
//	switch (_eType)
//	{
//	case MON_TYPE::FIX:
//	{
//		pMon->AddComponent(new CFixComponent(pMon, 0.f, 0.f));
//		pMon->AddComponent(new CTexComponent(pMon, L"WaveMonster", L"texture\\sasukemon.bmp", RGB(32, 168, 48)));
//		
//		CStateMachine* pAI = new CStateMachine(pMon);
//		pAI->AddState(new CMonIdleState);
//		pAI->AddState(new CMonTraceState);
//		pAI->SetCurState(L"Idle");
//		//pMon->AddComponent(pAI);
//
//		CStatComponent* pStat = new CStatComponent(pMon);
//		tStatInfo info = {};
//		info.fMaxHP = 10.f;
//		info.fCurHP = 10.f;
//		info.fAtt = 2.f;
//		info.fRecogRange = 150.f;
//		info.fAttRange = 10.f;
//		info.fSpeed = 150.f;
//		pStat->SetStat(info);
//		pMon->AddComponent(pStat);
//
//		CRigidBody* pRb = new CRigidBody(pMon);
//		pMon->AddComponent(pRb);
//		break;
//	}
//	case MON_TYPE::LR:
//	{ 
//		pMon->AddComponent(new CLRComponent(pMon,_vCenterPos, 100.f, 100.f, 1.f));
//		pMon->AddComponent(new CTexComponent(pMon, L"LRMonster", L"texture\\sasuke.bmp", RGB(144, 176, 216)));
//		pMon->AddComponent(new CSpreadShoot(pMon, GROUP_TYPE::M_MISSILE, 3, 15.f, 400.f));
//		//pMon->AddComponent(new CLifeTime(pMon, 5.f));
//		CStatComponent* pStat = new CStatComponent(pMon);
//		tStatInfo info = {};
//		info.fMaxHP = 10.f;
//		info.fCurHP = 10.f;
//		info.fAtt = 2.f;
//		info.fRecogRange = 100.f;
//		info.fAttRange = 10.f;
//		pStat->SetStat(info);
//		pMon->AddComponent(pStat);
//		break;
//	}
//	case MON_TYPE::WAVE:
//	{
//		pMon->AddComponent(new CWaveComponent(pMon, _vCenterPos, 100.f, 100.f, 1.f));
//		pMon->AddComponent(new CTexComponent(pMon, L"WaveMonster", L"texture\\sasukemon.bmp", RGB(32, 168, 48)));
//		pMon->AddComponent(new CSpreadShoot(pMon, GROUP_TYPE::M_MISSILE, 1, 0.f, 500.f));
//		pMon->AddComponent(new COutOfBound(pMon, CCore::GetInstance()->GetResolution()));
//		CStatComponent* pStat = new CStatComponent(pMon);
//		tStatInfo info = {};
//		info.fMaxHP = 10.f;
//		info.fCurHP = 10.f;
//		info.fAtt = 2.f;
//		info.fRecogRange = 200.f;
//		info.fAttRange = 10.f;
//		pStat->SetStat(info);
//		pMon->AddComponent(pStat);
//		break;
//	}
//	case MON_TYPE::CIRCLE:
//	{
//		pMon->AddComponent(new CCircleComponent(pMon, _vCenterPos, 75.f, 100.f, 1.f));
//		pMon->AddComponent(new CTexComponent(pMon, L"CircleMonster", L"texture\\sasukegrow.bmp", RGB(128, 128, 255)));
//		pMon->AddComponent(new CSpreadShoot(pMon, GROUP_TYPE::M_MISSILE, 5, 20.f, 300.f));
//		CStatComponent* pStat = new CStatComponent(pMon);
//		tStatInfo info = {};
//		info.fMaxHP = 10.f;
//		info.fCurHP = 10.f;
//		info.fAtt = 2.f;
//		info.fRecogRange = 200.f;
//		info.fAttRange = 10.f;
//		pStat->SetStat(info);
//		pMon->AddComponent(pStat);
//		//pMon->AddComponent(new CLifeTime(pMon, 10.f));
//		break;
//	}
//	default:
//		break;
//	}
//
//	return pMon;
//}
//
//CMonsterFactory::CMonsterFactory()
//{
//}
//
//CMonsterFactory::~CMonsterFactory()
//{
//}