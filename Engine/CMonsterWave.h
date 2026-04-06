#pragma once
#include "CMonster.h"

class CTexture;

class CMonsterWave :
    public CMonster
{
private:
    float m_iAmplitude;
    CTexture* m_pTex;

public:
    virtual void update();
    virtual void render(HDC _dc);

public:
    CMonsterWave();
    ~CMonsterWave();
};

