#pragma once
#include "CShootComponent.h"

class CObject;
class CScene;
class CSpreadShoot :
    public CShootComponent
{
private:
    const float BASEANGLE = 270.f;
    // 미사일 몇개 /미사일 사이 각 /얼마만큼의 속도
    int m_iMissileCount;
    float m_fTheta;
    float m_fSpeed;

    float m_fAcc = 0;

    CScene* m_pCurScene;
    CObject* m_pShooter;

    GROUP_TYPE m_eGroup;

public:
    virtual void update() override;
    void CreateMissile() override;

public:
    CSpreadShoot(CObject* _pObj, GROUP_TYPE _eGroup, int _iMissileCount, float _fTheta, float _fSpeed);
    ~CSpreadShoot();
};

