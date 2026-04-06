#pragma once
#include "CShootComponent.h"

class CObject;
class CScene;
class CSpreadShoot :
    public CShootComponent
{
private:
    float m_fBaseAngle = 270.f;
    // 미사일 몇개 /미사일 사이 각 /얼마만큼의 속도
    int m_iMissileCount;
    float m_fTheta;
    float m_fSpeed;

    float m_fAcc = 0;

    CScene* m_pCurScene;
    GROUP_TYPE m_eMissileGroup;

public:
    virtual void update() override;
    void CreateMissile() override;
    
    virtual CComponent* Clone() override;

public:
    CSpreadShoot(CObject* _pOwner, GROUP_TYPE _eMissileGroup, int _iMissileCount, float _fTheta, float _fSpeed);
    ~CSpreadShoot();
};

