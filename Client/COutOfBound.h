#pragma once
#include "CComponent.h"

class CObject;

class COutOfBound :
    public CComponent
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

