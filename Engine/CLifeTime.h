#pragma once
#include "CComponent.h"
#include "CDeleteComp.h"

class CObject;
class CLifeTime :
    public CDeleteComp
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

