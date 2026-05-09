#include "pch.h"
#include "CClientFactory.h"
#include "CPlayerScript.h"
#include "CScript.h"
#include "CState.h"

CClientFactory::CClientFactory()
{
}

CClientFactory::~CClientFactory()
{
}
map<wstring, CREATE_NEW_STATE> CClientFactory::g_mapState;


void CClientFactory::Init()
{
	// map 에 State를 집어넣는다.
	
	// 에러나는데 원인 모름
	//const wstring strKey = L"player_idle_state";
	//g_mapState.insert(make_pair(strKey, CClientFactory::CreatePlayerIdleState));
	g_mapState[L"player_idle"] = CreatePlayerIdleState;
	g_mapState[L"player_run"] = CreatePlayerRunState;
	g_mapState[L"player_land"] = CreatePlayerLandState;
	g_mapState[L"player_jump"] = CreatePlayerJumpState;
	g_mapState[L"player_roll"] = CreatePlayerRollState;
	g_mapState[L"player_run_to_idle"] = CreatePlayerRunToIdleState;
	g_mapState[L"player_idle_to_run"] = CreatePlayerIdleToRunState;
}

CScript* CClientFactory::CreateScript(SCRIPT_TYPE _eType)
{
	switch (_eType)
	{
	case SCRIPT_TYPE::PLAYER_SCRIPT:
		return new CPlayerScript();
	default:
		break;
	}
}

CState* CClientFactory::CreateState(wstring _strKey)
{	
	// _strStateName에 맞는 state를 map에서 찾아 반환한다
	map<wstring, CREATE_NEW_STATE>::iterator iter;
	iter = g_mapState.find(_strKey);
	if (iter == g_mapState.end()) return nullptr;

	return iter->second(_strKey);
}
