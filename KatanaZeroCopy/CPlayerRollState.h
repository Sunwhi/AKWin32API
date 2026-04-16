#pragma once
#include "CPlayerState.h"
class CPlayerRollState :
    public CPlayerState
{
public:
    virtual void update() override;
    virtual void Enter() override;
    virtual CState* Clone() override;

public:
    CPlayerRollState();
    ~CPlayerRollState();
};

