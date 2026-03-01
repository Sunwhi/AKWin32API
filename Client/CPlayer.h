#pragma once
#include "CObject.h"

class CTexture;
class CShootComponent;

class CPlayer :
    public CObject
{

public:
    CPlayer() {}
    CPlayer(Vec2 _vPos, Vec2 _vScale);
    ~CPlayer();
};

