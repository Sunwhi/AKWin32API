#pragma once
#include "CMovementComponent.h"

class CMonster;

class CCircleComponent :
    public CMovementComponent
{
private:
    float m_fTime;
    float m_fRadius;
    double m_dAcc;
    bool m_bClockWise;
    float m_fOverAngle;

public:
    virtual void update(CMonster* _pMon);

public:
    CCircleComponent(float _Radius);
    ~CCircleComponent();
};

