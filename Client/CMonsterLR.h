#pragma once
#include "CMonster.h"
class CMonsterLR :
    public CMonster
{
private:
    int         m_iDir;
    float       m_fMaxDistance;

public:
    void SetInfo(int _iDir, float _fMaxDistance);
    void SetMaxDistance(float _fMaxDistance) { m_fMaxDistance = _fMaxDistance; }

public:

public:
    virtual void update() override;


public:
    CMonsterLR();
    ~CMonsterLR();
};

