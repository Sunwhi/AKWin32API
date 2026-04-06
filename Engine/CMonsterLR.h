#pragma once
#include "CMonster.h"

class CTexture;

class CMonsterLR :
    public CMonster
{
private:
    int         m_iDir;
    float       m_fMaxDistance;
    CTexture*   m_pTex;

public:
    void SetInfo(int _iDir, float _fMaxDistance);
    void SetMaxDistance(float _fMaxDistance) { m_fMaxDistance = _fMaxDistance; }

    int GetDirection() { return m_iDir; }
    float GetMaxDistance() { return m_fMaxDistance; }

public:

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;

public:
    CMonsterLR();
    ~CMonsterLR();
};

