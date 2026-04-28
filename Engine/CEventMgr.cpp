#include "pch.h"
#include "CEventMgr.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CObject.h"
#include "CMissileMgr.h"
#include "CMissile.h"
#include "CUIMgr.h"
#include "CState.h"
#include "CStateMachine.h"

CEventMgr::CEventMgr()
{
}

CEventMgr::~CEventMgr()
{

}

void CEventMgr::update()
{
	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();

	// =================================================
	// 이전 프레임에서 등록해둔 Dead Object, UI들을 삭제한다.
	// =================================================
	for (size_t i = 0; i < m_vecDead.size(); i++)
	{
		pCurScene->ClearDeadObj();
		delete m_vecDead[i];
	}
	m_vecDead.clear();

	for (size_t i = 0; i < m_vecDeadUI.size(); i++)
	{
		delete m_vecDeadUI[i];
	}
	m_vecDeadUI.clear();


	// =================================
	// Pool로 반환할 Object들을 반환한다.
	// =================================
	for (size_t i = 0; i < m_vecPool.size(); i++)
	{
		pCurScene->ClearDeadObj();
		CMissileMgr::GetInstance()->ReturnMissile(m_vecPool[i]->GetID());
	}
	m_vecPool.clear();



	// ==========
	// Event 처리
	// ==========
	for (size_t i = 0; i < m_vecEvent.size(); i++)
	{
		Execute(m_vecEvent[i]);
	}

	// 이벤트는 한번만 처리하고 나서 Clear한다.
	m_vecEvent.clear();
}

void CEventMgr::Execute(const tEvent& _eve)
{
	switch (_eve.eEven)
	{

	case EVENT_TYPE::CREATE_OBJECT:
	{
		// lParam : Object Address
		// rParam : Group Type
		CObject* pObj = (CObject*)_eve.lParam;
		GROUP_TYPE eGroup = (GROUP_TYPE)_eve.rParam;
		CSceneMgr::GetInstance()->GetCurScene()->AddObject(pObj, eGroup);
	}
		break;

	// 삭제 예정 Object들을 모아둔다.
	case EVENT_TYPE::DELETE_OBJECT:
	{
		// lParam : Object Address
		// Object를 Dead 상태로 변경
		CObject* pObj = (CObject*)_eve.lParam;
		pObj->SetDead();
		m_vecDead.push_back(pObj);
	}
		break;

	case EVENT_TYPE::CREATE_UI:
	{
		// lParam : UI Address
		// Scene의 UIVec에 새로운 UI 추가
		CUI* pUI = (CUI*)_eve.lParam;
		CSceneMgr::GetInstance()->GetCurScene()->AddUI(pUI);
	}
		break;

	case EVENT_TYPE::DELETE_UI:
	{
		// lParam : UI Address
		CUI* pUI = (CUI*)_eve.lParam;
		m_vecDeadUI.push_back(pUI);
	}
		break;

	// Object Pool로 반환
	case EVENT_TYPE::RETURN_POOL:
	{
		// lParam : Object Address
		CMissile* pObj = (CMissile*)_eve.lParam;
		static_cast<CObject*>(pObj)->SetDead();
		m_vecPool.push_back(pObj); 
	}
		break;

	case EVENT_TYPE::SCENE_CHANGE:
	{
		// lParam : Next Scene Type
		SCENE_TYPE eNext = (SCENE_TYPE)_eve.lParam;
		CSceneMgr::GetInstance()->ChangeScene(eNext);
		CUIMgr::GetInstance()->Clear();
	}
		break;

	case EVENT_TYPE::CHANGE_AI_STATE:
	{
		// lParam : AI
		// strParam : Next AI State
		CStateMachine* pFSM = (CStateMachine*)_eve.lParam;
		wstring strState = _eve.strParam;
		pFSM->ChangeState(strState);
	}
		break;
	
	default:
		break;
	}
}