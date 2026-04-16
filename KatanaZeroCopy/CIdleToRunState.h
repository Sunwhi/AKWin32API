#pragma once
#include "CPlayerState.h"

class CIdleToRunState :
    public CPlayerState
{
public:
    virtual void update() override;
    virtual void Enter() override;

    virtual CState* Clone() override;

public:
    CIdleToRunState();
    ~CIdleToRunState();
};

