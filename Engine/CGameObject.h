#pragma once
#include "CObject.h"
class CGameObject :
    public CObject
{
public:
    virtual CObject* CloneObj() override;

public:
    CGameObject();
    CGameObject(Vec2 _vPos, Vec2 _vScale);
    CGameObject(const CGameObject& _other);
    ~CGameObject();
};

