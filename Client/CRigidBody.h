#pragma once
#include "CComponent.h"

class CRigidBody :
    public CComponent
{
private:
    Vec2    m_vForce;
    Vec2    m_vAccel;
    Vec2    m_vVelocity;

    float   m_fMass;
    float   m_fMaxSpeed;
    float   m_fFricCoeff;
    // F = M * A , V += A * DT

public:
    virtual void finalupdate() override;
    virtual CComponent* Clone() override;

public:
    void AddForce(Vec2 _vForce) { m_vForce += _vForce; }
    void AddVelocity(Vec2 _vVel) { m_vVelocity += _vVel; }
    void SetFricCoeff(float _f) { m_fFricCoeff = _f; }
    void Move();

public:
    CRigidBody(CObject* _pOwner);
    ~CRigidBody();
};

