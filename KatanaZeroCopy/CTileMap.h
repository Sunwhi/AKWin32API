#pragma once
#include "CObject.h"

class CTileMap :
    public CObject
{
    struct tTile
    {
        int     iImgIdx;
        bool    bSolid;
    };
};

