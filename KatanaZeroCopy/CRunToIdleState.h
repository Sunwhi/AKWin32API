#pragma once
#include "CPlayerState.h"

class CRunToIdleState :
    public CPlayerState
{
public:
    virtual void update() override;
    virtual void Enter() override;

    virtual CState* Clone() override;

public:
    CRunToIdleState();
    ~CRunToIdleState();
};

