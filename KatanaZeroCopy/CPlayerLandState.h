#pragma once
#include "CPlayerState.h"

class CPlayerLandState :
    public CPlayerState

{
public:
    virtual void update() override;
    virtual void Enter() override;

    virtual CState* Clone() override;

public:
    CPlayerLandState();
    ~CPlayerLandState();
};

