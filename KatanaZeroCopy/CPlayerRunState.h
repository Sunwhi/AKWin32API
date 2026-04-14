#pragma once
#include "CState.h"
#include "CPlayerState.h"

class CStateMachine;
class CObject;
class CGravity;
class CAnimator;
class CRigidBody;
class CPlayerController;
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

