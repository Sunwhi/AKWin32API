#pragma once
#include "CState.h"
#include "CPlayerState.h"

class CPlayerRunState :
    public CPlayerState
{

public:
    virtual void update() override;
    virtual void Enter() override;
    virtual void Exit() override {}

    virtual CState* Clone() override;

public:
    CPlayerRunState();
    ~CPlayerRunState();
};

