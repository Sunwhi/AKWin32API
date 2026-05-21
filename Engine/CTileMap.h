#pragma once
#include "CObject.h"

enum class TILE_LAYER
{
    WALL,
    FOREGROUND,
    END
};

class CTexture;
class CTileMap :
    public CComponent
{

private:
    CTexture*   m_pOriginTex; // 오려갈 원본 타일맵 텍스처

    Vec2        m_vGridCount;
    int         m_iTileSize; 

    vector<tTile>   m_vecTile[(UINT)TILE_LAYER::END];

public:
    vector<tTile>*  GetTMVecTile() { return m_vecTile; }

public:
    virtual void render(HDC _dc);
    void render_tile(HDC _dc);

public:
    CTexture* GetOriginTex() 
    { 
        if (m_pOriginTex == nullptr)
            return nullptr;
        return m_pOriginTex;
    }
    void SetOriginTex(CTexture* _pTex) { m_pOriginTex = _pTex; }

    Vec2 GetGridCount() { return m_vGridCount; }
    void SetGridCount(Vec2 _vGC) { m_vGridCount = _vGC; }

    void SetTileInfo(TILE_LAYER _eLayer, int _iTMIdx, int _iImgIdx, bool _bSolid)
    {
        tTile newtTile;
        newtTile.iImgIdx = _iImgIdx;
        newtTile.bSolid = _bSolid;
        
        m_vecTile[(UINT)_eLayer][_iTMIdx] = newtTile;
    }
    tTile GetTileInfo(TILE_LAYER _eLayer, int _iTMIdx) { return m_vecTile[(UINT)_eLayer][_iTMIdx]; }

    void SetTileSolid(TILE_LAYER _eLayer, int _iTMIdx, bool _bTF) { m_vecTile[(UINT)_eLayer][_iTMIdx].bSolid = _bTF; }

    bool CheckTileSolid(int _iTMIdx) 
    {
        // tilemap 벗어나면 무조건 false로 반환
        if (_iTMIdx < 0 || _iTMIdx >= m_vGridCount.x * m_vGridCount.y) return false;

        if (m_vecTile[1][_iTMIdx].bSolid) return true;
        else return false;
    }

    int GetTileSize() { return m_iTileSize; }
    void SetTileSize(int _iTs) { m_iTileSize = _iTs; }

public:
    // Tilemap Object 시절 save load / *지금 안씀*
    //virtual void SaveTMData(const wstring& _strRelativePath);
    //virtual void LoadTMData(const wstring& _strRelativePath);

    // Component로 저장
    virtual void SaveComponent(FILE* _pFile) override;
    virtual void LoadComponent(FILE* _pFile) override;

    virtual CComponent* Clone() override;
public:
    CTileMap();
    CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex);
    ~CTileMap();
};

