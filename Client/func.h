#pragma once
#include "pch.h"

class CMissile;
class CObject;
void EvCreateObject(CObject* _pObj, GROUP_TYPE _eGroup);
void EvDeleteObject(CObject* _pObj);
void EvReturnMissile(CMissile* _pObj);
void EvChangeScene(SCENE_TYPE _eNext);

template<typename T>
void DeleteObjGroup(vector<T*>& _vecObj)
{
	for (size_t i = 0; i < _vecObj.size(); i++)
	{
		delete _vecObj[i];
		//_vecObj[i] = nullptr;
	}
	// delete 다 하고 clear. 아니면 size() 0됨
	_vecObj.clear();
}	
