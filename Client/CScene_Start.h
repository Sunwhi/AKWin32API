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

    Vec2    m_vCenterPos;
    float   m_fForce;
    bool    m_bForceOn;
    float   m_fMaxRadius;
    float   m_fCurRadius;

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;
    virtual void Enter() override;
    virtual void Exit() override;

public:
    void CreateForce();

public:
    CScene_Start();
    ~CScene_Start();
};

