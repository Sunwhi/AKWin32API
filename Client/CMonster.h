#pragma once
#include "CObject.h"

class CShootComponent;
class CMovementComponent;
class CRenderComponent;

class CMonster :
    public CObject
{
public:
    CMonster(Vec2 _vPosition, Vec2 _vScale);
    virtual ~CMonster();
};

