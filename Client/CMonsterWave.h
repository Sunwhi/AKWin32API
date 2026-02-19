#pragma once
#include "CMonster.h"
class CMonsterWave :
    public CMonster
{
private:
    const double PI = 3.1415926f;
    float m_iAmplitude;

public:
    virtual void update();


public:
    CMonsterWave();
    ~CMonsterWave();
};

