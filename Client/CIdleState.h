#pragma once
#include "CState.h"

class CIdleState :
    public CState
{

public:
    virtual void update() override;
    virtual void Enter() override;
    virtual void Exit() override;

    virtual CState* Clone() override;
public:
    CIdleState();
    ~CIdleState();
};

