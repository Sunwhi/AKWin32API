#pragma once
#include "CObject.h"

class CPlayer :
    public CObject
{
public:
    virtual void update() override;
    virtual void render(HDC _dc) override;
    virtual CObject* CloneObj() override;

    void update_tile_collide();

public:
    CPlayer() {}
    CPlayer(Vec2 _vPos, Vec2 _vScale);
    ~CPlayer();
};

