#pragma once
#include "CMovementComponent.h"

class CLRComponent :
    public CMovementComponent
{
private:
    float m_fMaxDistance;
    float m_fDir;

public:
    virtual void update(CMonster* _pMon);

public:
    CLRComponent(float _fMaxDist, float _fDir);
    ~CLRComponent();
};

