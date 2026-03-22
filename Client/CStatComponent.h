#pragma once
#include "CComponent.h"

struct tStatInfo 
{
    float   fMaxHP;
    float   fCurHP;
    float   fAtt;
    float   fSpeed;
    float   fRecogRange;
    float   fAttRange;
};

class CStatComponent :
    public CComponent
{
private:
    tStatInfo   m_tStat;
    
public:
    const tStatInfo& GetStat() { return m_tStat; }
    void SetStat(const tStatInfo& _tStat) { m_tStat = _tStat; }

    virtual CComponent* Clone() override;

public:
    void TakeDamage(float _fDamage);


public:
    CStatComponent(CObject* _pOwner);
    ~CStatComponent();

    friend class CMonsterFactory;
};

