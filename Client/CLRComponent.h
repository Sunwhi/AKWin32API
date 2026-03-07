#pragma once
#include "CMovementComponent.h"

class CMonster;
class CObject;
class CLRComponent :
    public CMovementComponent
{
private:
    float   m_fMaxDistance;
    Vec2    m_vCenterPos;

public:
    virtual void update();
    virtual CComponent* Clone() override;

public:
    CLRComponent(CObject* _pOwner, Vec2 _vCenterPos, float _fMaxDist, float _fSpeed, float _fDir);
    ~CLRComponent();
};

