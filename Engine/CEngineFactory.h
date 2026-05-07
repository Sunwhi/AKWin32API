#pragma once
#include "pch.h"
#include "CScript.h"
#include "CState.h"

// Engine에서 katanazero client의 컴포넌트와 state를 호출하는건 안된다. 둘을 분리하여야 한다.
// 그리하여 함수 포인터를 이용해 런타임에 client의 함수를 받아와 호출하고 Create한다.
// 
// "누군진 모르겠지만, 숫자(ID)를 주면 스크립트를 만들어서 반환하는 함수"의 타입을 정의
typedef CScript* (*SCRIPT_FACTORY_FUNC)(SCRIPT_TYPE);
typedef CState* (*STATE_FACTORY_FUNC)(wstring);

class CComponent;
class CEngineFactory
{
private:
	// 클라이언트가 자기네 공장 주소를 여기다 적어두고 갈 거임
	static SCRIPT_FACTORY_FUNC g_pCreateScript;
	static STATE_FACTORY_FUNC	g_pCreateState;

public:
	// ScriptFactory의 함수를 등록. KatanaZeroCopy.cpp
	static void InitScript(SCRIPT_FACTORY_FUNC _pFunc) { g_pCreateScript = _pFunc; }
	static void InitState(STATE_FACTORY_FUNC _pFunc) { g_pCreateState = _pFunc; }

	static CComponent* CreateComponent(COMP_TYPE _eType);
	static CComponent* CreateScript(SCRIPT_TYPE _eType);
	static CState* CreateState(wstring _strStateName);

public:
	CEngineFactory();
	~CEngineFactory();
};

