#pragma once
#include "CComponent.h"

class CObject;
class CLifeTime :
    public CComponent
{

private:
    float m_fLifeTime;
    float m_fElapsedTime;

public:
    virtual void update() override;

public:
    CLifeTime(CObject* _pOwner, float _fLifeTime);
    ~CLifeTime();
};

