#pragma once
#include "CState.h"

class CStateMachine;
class CObject;
class CGravity;
class CAnimator;
class CRigidBody;
class CPlayerController;
class CPlayerState :
    public CState
{
protected:
    CStateMachine* m_pFSM;
    CObject* m_pOwner;
    CGravity* m_pGravity;
    CAnimator* m_pAnim;
    CRigidBody* m_pRb;
    CPlayerController* m_pPlayerController;

public:
    virtual void update() override {}
    virtual void Enter() override;
    virtual void Exit() override {}
    virtual CState* Clone() override;

public:
    CPlayerState(const wstring& _strState);
    ~CPlayerState();
};

