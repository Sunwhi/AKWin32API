#pragma once
#include "pch.h"
#include "CPlayerIdleState.h"
#include "CPlayerRunState.h"
#include "CPlayerLandState.h"
#include "CPlayerJumpState.h"
#include "CPlayerRollState.h"
#include "CRunToIdleState.h"
#include "CIdleToRunState.h"

typedef CState* (*CREATE_NEW_STATE)(wstring);

class CState;
class CScript;
class CClientFactory
{
private:
	static map<wstring, CREATE_NEW_STATE>	g_mapState;

public:
	static void Init();
	static CScript* CreateScript(SCRIPT_TYPE _eType);
	static CState* CreateState(wstring _strStateName);

public:
	static CState* CreatePlayerIdleState(wstring _strKey) { return new CPlayerIdleState(); }
	static CState* CreatePlayerRunState(wstring _strKey) { return new CPlayerRunState(); }
	static CState* CreatePlayerLandState(wstring _strKey) { return new CPlayerLandState(); }
	static CState* CreatePlayerJumpState(wstring _strKey) { return new CPlayerJumpState(); }
	static CState* CreatePlayerRollState(wstring _strKey) { return new CPlayerRollState(); }
	static CState* CreatePlayerRunToIdleState(wstring _strKey) { return new CRunToIdleState(); }
	static CState* CreatePlayerIdleToRunState(wstring _strKey) { return new CIdleToRunState(); }

public:
	CClientFactory();
	~CClientFactory();
};

