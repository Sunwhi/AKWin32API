#pragma once
#include "CObject.h"

class AI;
class CCollider;
class CMonster :
    public CObject
{
private:
    int     m_iHp = 5;

public:
    virtual void OnCollisionEnter(CCollider* _pOther) override;
    //virtual void OnCollisionExit(CCollider* _pOther) override;

    virtual CObject* CloneObj() override;

public:
    CMonster(Vec2 _vPosition, Vec2 _vScale);
    virtual ~CMonster();
};

