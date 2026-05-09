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

    virtual void SaveComponent(FILE* _pFile) override;
    virtual void LoadComponent(FILE* _pFile) override;

public:
    void SetGround(bool _bGround);
    bool GetGround() { return m_bIsGround; }

    void SetGravityMag(float _fGravity) { m_fGravityMag = _fGravity; }
public:
    CGravity();
    CGravity(CGravity& _pOrigin);
    ~CGravity();
};

