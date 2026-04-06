#pragma once
#include "CComponent.h"
#include "CDeleteComp.h"

class CObject;

class COutOfBound :
    public CDeleteComp
{
private:
    POINT m_pResolution;

public:
    virtual void update() override;
    virtual CComponent* Clone() override;

public:
    COutOfBound(CObject* _pOwner, POINT _pResolution);
    ~COutOfBound();
};

