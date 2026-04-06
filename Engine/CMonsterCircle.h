#pragma once
#include "CMonster.h"

class CTexture;

class CMonsterCircle :
    public CMonster
{
private:
    float m_fRadius;
    float m_fTime;
    double m_dAcc;
    bool m_bClockWise;
    float m_fOverAngle;
    CTexture* m_pTex;

public:
    float GetTime() { return m_fTime; }
    void SetTime(float _fTime) { m_fTime = _fTime; }
    void SetClockWise(bool _b) { m_bClockWise = _b; }

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;

public:
    CMonsterCircle();
    ~CMonsterCircle();
};

