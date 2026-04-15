#pragma once
#include "CComponent.h"
#include "CObject.h"

class CGravity :
    public CComponent
{

private:
    bool        m_bIsGround;
    float       m_fGravityMag;

public:
    virtual void finalupdate() override;
    virtual CComponent* Clone() override;

public:
    void SetGround(bool _bGround);
    bool GetGround() { return m_bIsGround; }

    void SetGravityMag(float _fGravity) { m_fGravityMag = _fGravity; }
public:
    CGravity(CObject* _pOwner);
    ~CGravity();
};

