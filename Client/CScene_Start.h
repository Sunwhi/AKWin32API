#pragma once
#include "CScene.h"

class CObject;
class CScene_Start :
    public CScene
{

private:
    struct m_tSpawnerInfo
    {
        MON_TYPE    eMonType;
        Vec2        vPos;
        Vec2        vCenterPos;
        int         iMaxNum;
    };
public:
    virtual void update() override;
    virtual void Enter() override;
    virtual void Exit() override;

public:
    CScene_Start();
    ~CScene_Start();
};

