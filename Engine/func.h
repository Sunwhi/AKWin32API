#pragma once
#include "pch.h"

//class CMissile;
class CStateMachine;
class CObject;
class CUI;
void EvCreateObject(CObject* _pObj, GROUP_TYPE _eGroup);
void EvDeleteObject(CObject* _pObj);
void EvCreateUI(CUI* _pUI);
void EvDeleteUI(CUI* _pUI);

//void EvReturnMissile(CMissile* _pObj);
void EvChangeScene(SCENE_TYPE _eNext);
void EvChangeAIState(CStateMachine* _pAI, const wstring& _eNext);

template<typename T>
void Safe_Delete_Vec(vector<T*>& _vecObj)
{
	for (size_t i = 0; i < _vecObj.size(); i++)
	{
		if (_vecObj[i] != nullptr)
		{
			delete _vecObj[i];
		}
		//_vecObj[i] = nullptr;
	}
	// delete 다 하고 clear. 아니면 size() 0됨
	_vecObj.clear();
}	

template<typename T1, typename T2>
void Safe_Delete_Map(map<T1, T2>& _map)
{
	typename map<T1, T2>::iterator iter = _map.begin();

	for (; iter != _map.end(); iter++)
	{
		if (iter->second != nullptr)
		{
			delete iter->second;
		}
	}
	_map.clear();
}

string WStringToString(const wstring& _wstr);
wstring StringToWString(const string& _str);

string ReadString(FILE* _pFile); 