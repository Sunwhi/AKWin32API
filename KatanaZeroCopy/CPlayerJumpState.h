#pragma once
#include "CState.h"
#include "CPlayerState.h"

class CPlayerJumpState :
    public CPlayerState
{
private:
    float m_fJumpAccTime; // w 누르고 있는 누적시간

public:
    virtual void update() override;
    virtual void Enter() override;
    virtual void Exit() override {}

    virtual CState* Clone() override;

public:
    CPlayerJumpState();
    ~CPlayerJumpState();
};

