#pragma once
#include "CObject.h"
class CMissile :
    public CObject
{
private:
    const double PI = 3.1415926f;
    float   m_fTheta;
    Vec2    m_vDir;
    float   m_fSpeed;

public:
    void SetTheta(float _fTheta) { m_fTheta = _fTheta; }

    void SetDir(Vec2 _vDir)
    {
        _vDir.SetNormalized();
        m_vDir = _vDir;
    }
    Vec2 GetDir() { return m_vDir; }

    void SetSpeed(float _fSpeed) { m_fSpeed = _fSpeed; }
    float GetSpeed() { return m_fSpeed; }

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;
public:
    CMissile();
    ~CMissile();
};

