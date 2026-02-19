#pragma once
#include "CMissile.h"
class CMonMissile :
    public CMissile
{
public:
    virtual void render(HDC _dc) override;
};

