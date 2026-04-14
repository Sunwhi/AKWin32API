#pragma once
#include "CObject.h"

class AI;
class CCollider;
class CStatComponent;
class CMonster :
    public CObject
{
public:
    virtual CObject* CloneObj() override;

public:
    CMonster(Vec2 _vPosition, Vec2 _vScale);
    virtual ~CMonster();
};

