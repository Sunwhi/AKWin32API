#pragma once
#include "pch.h"

class CMissile;
class CObject;
void EvCreateObject(CObject* _pObj, GROUP_TYPE _eGroup);
void EvDeleteObject(CObject* _pObj);
void EvReturnMissile(CMissile* _pObj);
void EvChangeScene(SCENE_TYPE _eNext);