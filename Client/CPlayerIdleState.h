#pragma once
#include "CState.h"

class CPlayerIdleState :
    public CState
{
public:
    virtual void update() override {}
    virtual void Enter() override {}
    virtual void Exit() override {}

    virtual CState* Clone() override;

public:
    CPlayerIdleState();
    ~CPlayerIdleState();
};

