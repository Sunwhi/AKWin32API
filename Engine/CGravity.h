#pragma once
#include "CComponent.h"
#include "CObject.h"

class CGravity :
    public CComponent
{

private:
    bool        m_bIsGround;

public:
    virtual void finalupdate() override;
    virtual CComponent* Clone() override;

public:
    void SetGround(bool _bGround);
    bool GetGround() { return m_bIsGround; }

public:
    CGravity(CObject* _pOwner);
    ~CGravity();
};

