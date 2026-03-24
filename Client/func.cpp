#include "pch.h"
#include "func.h"
#include "CEventMgr.h"

class CObject;

void EvCreateObject(CObject* _pObj, GROUP_TYPE _eGroup)
{
	tEvent tEve =
	{
		EVENT_TYPE::CREATE_OBJECT,
		(DWORD_PTR)_pObj,
		(DWORD_PTR)_eGroup
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}

void EvDeleteObject(CObject* _pObj)
{
	tEvent tEve =
	{
		EVENT_TYPE::DELETE_OBJECT,
		(DWORD_PTR)_pObj
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}

void EvReturnMissile(CMissile* _pObj)
{
	tEvent tEve =
	{
		EVENT_TYPE::RETURN_POOL,
		(DWORD_PTR)_pObj
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}

void EvChangeScene(SCENE_TYPE _eNext)
{
	tEvent tEve =
	{
		EVENT_TYPE::SCENE_CHANGE,
		(DWORD_PTR)_eNext
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}

void EvChangeAIState(CStateMachine* _pAI, const wstring& _strState)
{
	tEvent tEve =
	{
		EVENT_TYPE::CHANGE_AI_STATE,
		(DWORD_PTR)_pAI,
		(DWORD_PTR)nullptr,
		_strState
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}
