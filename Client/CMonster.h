#pragma once
#include "CObject.h"
class CMonster :
    public CObject
{
private:
    Vec2        m_vCenterPos;
    float       m_fMaxDistance;
    float       m_fSpeed;
    int         m_iDir;

public:
    float GetSpeed() { return m_fSpeed; }

    void SetSpeed(float _speed) { m_fSpeed = _speed; }
    void SetCenterPos(Vec2 _vCenterPos) { m_vCenterPos = _vCenterPos; }
    void SetMaxDistance(float _fMaxDistance) { m_fMaxDistance = _fMaxDistance; }

public:
    virtual void update() override;

public:
    CMonster();
    ~CMonster();
};

