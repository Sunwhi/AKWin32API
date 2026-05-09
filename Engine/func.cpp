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

void EvCreateUI(CUI* _pUI)
{
	tEvent tEve =
	{
		EVENT_TYPE::CREATE_UI,
		(DWORD_PTR)_pUI
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}

void EvDeleteUI(CUI* _pUI)
{
	tEvent tEve =
	{
		EVENT_TYPE::DELETE_UI,
		(DWORD_PTR)_pUI
	};
	CEventMgr::GetInstance()->AddEvent(tEve);
}

//void EvReturnMissile(CMissile* _pObj)
//{
//	tEvent tEve =
//	{
//		EVENT_TYPE::RETURN_POOL,
//		(DWORD_PTR)_pObj
//	};
//	CEventMgr::GetInstance()->AddEvent(tEve);
//}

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

string WStringToString(const wstring& _wstr)
{
	// 1. 변환 후 필요한 문자열 길이를 먼저 계산합니다.
	int iLen = WideCharToMultiByte(CP_ACP, 0, _wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);

	// 2. 길이에 맞게 string 공간을 확보합니다.
	string str(iLen, '\0');

	// 3. 실제 변환을 수행합니다.
	WideCharToMultiByte(CP_ACP, 0, _wstr.c_str(), -1, &str[0], iLen, nullptr, nullptr);

	// 마지막 널 문자가 포함되어 계산되므로, 실제 글자 수에 맞춰 잘라줍니다.
	str.resize(iLen - 1);

	return str;
}

wstring StringToWString(const string& _str)
{
	int len = MultiByteToWideChar(CP_ACP, 0, _str.c_str(), -1, nullptr, 0);
	std::wstring wstr(len, L'\0');
	MultiByteToWideChar(CP_ACP, 0, _str.c_str(), -1, &wstr[0], len);

	// 마지막 널 문자가 포함되어 계산되므로, 실제 글자 수에 맞춰 잘라줍니다.
	wstr.resize(len - 1);
	
	return wstr;
}

// 끝에 \n을 먹는다.
string ReadString(FILE* _pFile)
{
	char szBuffer[256] = {};
	int i = 0; 
	while (true)
	{
		char c = getc(_pFile);
		if (c == '\r')
			continue;
		if (c == EOF)
			break;
		if (c == '\n')
			break;

		szBuffer[i++] = c;
	}

	return szBuffer;
}
