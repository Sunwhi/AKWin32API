#pragma once
#include "CMovementComponent.h"

class CObject;
class CFixComponent :
    public CMovementComponent
{

public:
    virtual void update() override;
    virtual CComponent* Clone() override;

public:
    CFixComponent(CObject* _pOwner, float _fSpeed, float _fDir);
    ~CFixComponent();
};

