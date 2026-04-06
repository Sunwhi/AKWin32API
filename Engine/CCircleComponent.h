#pragma once
#include "CMovementComponent.h"

class CObject;
class CCircleComponent :
    public CMovementComponent
{
private:
    float   m_fTime;
    double  m_dAcc;
    float   m_fOverAngle;

    float   m_fRadius;
    Vec2    m_vCenterPos;

public:
    virtual void update();
    virtual CComponent* Clone() override;
public:
    CCircleComponent(CObject* _pOwner, Vec2 _vCenterPos, float _Radius, float _fSpeed, float _fDir);
    ~CCircleComponent();
};

