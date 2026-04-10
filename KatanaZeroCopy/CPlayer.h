#pragma once
#include "CObject.h"

class CPlayer :
    public CObject
{
public:
    virtual void render(HDC _dc) override;
    virtual CObject* CloneObj() override;

public:
    CPlayer() {}
    CPlayer(Vec2 _vPos, Vec2 _vScale);
    ~CPlayer();
};

