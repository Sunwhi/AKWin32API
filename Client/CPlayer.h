#pragma once
#include "CObject.h"

class CPlayer :
    public CObject
{

public:
    //virtual CObject* ObjClone() override;

public:
    CPlayer() {}
    CPlayer(Vec2 _vPos, Vec2 _vScale);
    ~CPlayer();
};

