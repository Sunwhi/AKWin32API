#pragma once
#include "CComponent.h"

class CRigidBody :
    public CComponent
{
private:
    Vec2    m_vForce;       // 가하는 힘
    Vec2    m_vAccel;       // 가속도
    Vec2    m_vAccelA;      // 추가 가속도
    Vec2    m_vVelocity;    // 최종 속도

    float   m_fMass;        // 질량
    float   m_fMaxSpeedX;   // 최대 속도 x
    float   m_fMaxSpeedY;   // 최대 속도 y
    float   m_fFricCoeff;   // 마찰 계수
    // F = M * A , V += A * DT

public:
    virtual void finalupdate() override;
    virtual CComponent* Clone() override;

    virtual void SaveComponent(FILE* _pFile) override;
    virtual void LoadComponent(FILE* _pFile) override;

public:
    void AddForce(Vec2 _vForce) { m_vForce += _vForce; }
    void AddVelocity(Vec2 _vVel) { m_vVelocity += _vVel; }

    void SetFricCoeff(float _f) { m_fFricCoeff = _f; }
    void SetAccelAlpha(Vec2 _vAcc) { m_vAccelA = _vAcc; }
    void SetVelocity(Vec2 _vVel) { m_vVelocity = _vVel; }

    void Move();

    void SetMaxSpeedX(float _fMaxSpeedX) { m_fMaxSpeedX = _fMaxSpeedX; }

    float GetSpeed() { return m_vVelocity.GetLength(); }
    Vec2 GetVelocity() { return m_vVelocity; }

public:
    CRigidBody();
    CRigidBody(CRigidBody& _origin);
    ~CRigidBody();
};

