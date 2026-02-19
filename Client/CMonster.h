#pragma once
#include "CObject.h"
class CMonster :
    public CObject
{
private:
    Vec2        m_vCenterPos;
    float       m_fSpeed;


public:
    float GetSpeed() { return m_fSpeed; }
    Vec2  GetCenterPos() { return m_vCenterPos; }

    void SetSpeed(float _speed) { m_fSpeed = _speed; }
    void SetCenterPos(Vec2 _vCenterPos) { m_vCenterPos = _vCenterPos; };

public:
    virtual void CreateMissile();

public:
    virtual void update() = 0;

public:
    CMonster();
    ~CMonster();
};

