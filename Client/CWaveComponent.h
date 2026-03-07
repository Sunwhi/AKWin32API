#pragma once
#include "CMovementComponent.h"

class CObject;

class CWaveComponent :
    public CMovementComponent
{
private:
    float   m_fAmplitude;
    Vec2    m_vCenterPos;
    float   m_fElapsedTime = 0;

public:
    virtual void update() override;
    virtual CComponent* Clone() override;

public:
    CWaveComponent(CObject* _pOwner, Vec2 _vCenterPos, float _fAmplitude, float _fSpeed, float _fDir);
    ~CWaveComponent();
};

