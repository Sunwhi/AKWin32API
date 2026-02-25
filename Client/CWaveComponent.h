#pragma once
#include "CMovementComponent.h"

class CMonster;

class CWaveComponent :
    public CMovementComponent
{
private:
    float m_fAmplitude;

public:
    virtual void update(CMonster* _pMon) override;

public:
    CWaveComponent(float _fAmplitude);
    ~CWaveComponent();
};

