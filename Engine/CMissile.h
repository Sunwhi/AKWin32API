#pragma once
#include "CObject.h"


class CMissile :
    public CObject
{
private:
    float   m_fTheta;
    Vec2    m_vDir;
    float   m_fSpeed;
    int     m_iID;      // object pool 에서 관리할기 위한 미사일 ID
    float   m_fDamage;
    GROUP_TYPE m_eMissileGroup;

	POINT m_ptResolution;

public:
    void init(GROUP_TYPE _eMissileGroup, float _fDmg, Vec2 _vPos, Vec2 _vScale, float _fTheta, Vec2 _vDir, float _fSpeed);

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

    void SetID(int _iID) { m_iID = _iID; }
    int GetID() { return m_iID; }

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;

    virtual void OnCollisionEnter(CCollider* _pOther) override;

    virtual void DeleteObj() override;
    virtual CObject* CloneObj() override;

public:
    CMissile();
    CMissile(GROUP_TYPE _eMissileGroup, float _fDmg, float _fTheta, Vec2 _vDir, float _fSpeed, int _mID);
    CMissile(const CMissile& _other);
    ~CMissile();
};

