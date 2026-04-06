#pragma once
#include "CMissile.h"
class CPlayerMissile :
    public CMissile
{
    virtual void render(HDC _dc) override;
};

