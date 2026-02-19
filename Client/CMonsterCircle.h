#pragma once
#include "CMonster.h"
class CMonsterCircle :
    public CMonster
{
private:
    const double PI = 3.1415926f;
    float m_fRadius;
    float m_fTime;
    double m_dAcc;
    bool m_bClockWise;
    float m_fOverAngle;

public:
    float GetTime() { return m_fTime; }
    void SetTime(float _fTime) { m_fTime = _fTime; }
    void SetClockWise(bool _b) { m_bClockWise = _b; }

public:
    virtual void update() override;
    
public:
    CMonsterCircle();
    ~CMonsterCircle();
};

