#pragma once
#include "CObject.h"

class CTexture;
class CTileMap :
    public CObject
{
    struct tTile
    {
        int     iImgIdx;
        bool    bSolid;
    };

private:
    CTexture*   m_pOriginTex; // 오려갈 원본 타일맵 텍스처

    Vec2        m_vGrid;
    int         m_iTileSize;

    vector<tTile>   m_vecTile;

public:
    virtual void render(HDC _dc);
    virtual CObject* CloneObj();

    void render_grid(HDC _dc);

public:
    CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex);
    ~CTileMap();
};

