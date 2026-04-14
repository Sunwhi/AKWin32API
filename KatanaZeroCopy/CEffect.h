#pragma once
#include "CObject.h"

class CAnimator;
class CEffect :
    public CObject
{
private:
    CAnimator* m_pAnimator;

public:
    virtual void update() override;
    virtual CObject* CloneObj() override;

public:
    CEffect();
    CEffect(Vec2 _vPos, Vec2 _vScale);
    ~CEffect();
};

