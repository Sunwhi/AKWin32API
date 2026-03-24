#pragma once
#include "CState.h"

class CPlayerJumpState :
    public CState
{
public:
    virtual void update() override {}
    virtual void Enter() override {}
    virtual void Exit() override {}

    virtual CState* Clone() override;

public:
    CPlayerJumpState();
    ~CPlayerJumpState();
};

