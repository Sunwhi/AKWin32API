#pragma once
#include "CMovementComponent.h"

class CObject;

class CWaveComponent :
    public CMovementComponent
{
private:
    float   m_fAmplitude;
    Vec2    m_vCenterPos;

public:
    virtual void update() override;

public:
    CWaveComponent(CObject* _pOwner, Vec2 _vCenterPos, float _fAmplitude, float _fSpeed, float _fDir);
    ~CWaveComponent();
};

