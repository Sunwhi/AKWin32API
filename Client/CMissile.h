#pragma once
#include "CObject.h"


class CMissile :
    public CObject
{
private:
    float   m_fTheta;
    Vec2    m_vDir;
    float   m_fSpeed;
    int     m_iID;
    GROUP_TYPE m_eMissileGroup;

	POINT m_ptResolution;

public:
    void init(GROUP_TYPE _eMissileGroup, Vec2 _vPos, Vec2 _vScale, float _fTheta, Vec2 _vDir, float _fSpeed);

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

    void SetID(int _id) { m_iID = _id; }
    int GetID() { return m_iID; }


public:
    virtual void update() override;
    virtual void render(HDC _dc) override;

    virtual void DeleteObj() override;

public:
    CMissile();
    CMissile(GROUP_TYPE _eMissileGroup, float _fTheta, Vec2 _vDir, float _fSpeed, int _mID);
    ~CMissile();
};

