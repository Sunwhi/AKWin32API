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

    Vec2        m_vGridCount;
    int         m_iTileSize;

    vector<tTile>   m_vecTile;

public:
    virtual void render(HDC _dc);
    virtual CObject* CloneObj();

    void render_grid(HDC _dc);
    void render_tile(HDC _dc);

public:
    CTexture* GetOriginTex() 
    { 
        if(m_pOriginTex != nullptr)
            return m_pOriginTex;
    }
    void SetOriginTex(CTexture* _pTex) { m_pOriginTex = _pTex; }

    Vec2 GetGridCount() { return m_vGridCount; }

    void SetTileInfo(int _iTMIdx, int _iImgIdx, bool _bSolid)
    {
        tTile newtTile;
        newtTile.iImgIdx = _iImgIdx;
        newtTile.bSolid = _bSolid;
        
        m_vecTile[_iTMIdx] = newtTile;
    }

public:
    void SaveTileMap(const wstring& _strRelativePath, DWORD_PTR);
    void OpenTileMap(const wstring& _strRelativePath, DWORD_PTR);
    void LoadTileMap(wstring& _strRelativePath);

public:
    CTileMap();
    CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex);
    ~CTileMap();
};

