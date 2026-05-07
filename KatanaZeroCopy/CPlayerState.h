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
    CObject* m_pOwner;
    CGravity* m_pGravity;
    CAnimator* m_pAnim;
    CRigidBody* m_pRb;
    CPlayerController* m_pPlayerController;

public:
    virtual void Enter() override;


public:
    CPlayerState(const wstring& _strState);
    ~CPlayerState();
};

