#pragma once
#include "CObject.h"

class CCollider;
class CGround :
    public CObject
{
private:
    virtual void start() override;
    virtual CObject* CloneObj() override;


    virtual void OnCollisionEnter(CCollider* _pOther) override;
    virtual void OnCollision(CCollider* _pOther) override;
    virtual void OnCollisionExit(CCollider* _pOther) override;

public:
    CGround();
    ~CGround();
};

