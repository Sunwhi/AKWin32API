#pragma once
#include "CObject.h"

enum class EDIT_TYPE
{
    NONE,
    SWAP,   // Z
    ERASE,  // X
    COPY,   // C
    SOLID,  // V
};

enum class RENDER_TYPE
{
    NORMAL,
    ALPHA,
};

class CTexture;
class CTileMap :
    public CObject
{
public:
    struct tTile
    {
        int          iImgIdx;
        bool         bSolid;
        RENDER_TYPE  eRenderType;
    };

private:
    CTexture*   m_pOriginTex; // 오려갈 원본 타일맵 텍스처

    Vec2        m_vGridCount;
    int         m_iTileSize;

    vector<tTile>   m_vecTile;

    EDIT_TYPE   m_eEditType;
    int         m_iSelectedTileIdx;
    bool        m_bIsDragging;

public:
    vector<tTile>&  GetTMVecTile() { return m_vecTile; }

    EDIT_TYPE       GetTMEditType() { return m_eEditType; }

    void            SetTMEditType(EDIT_TYPE _eEditType) { m_eEditType = _eEditType; }

    int             GetTMSelectedIdx() { return m_iSelectedTileIdx; }
    void            SetTMSelectedIdx(int _iSelectedIdx) { m_iSelectedTileIdx = _iSelectedIdx; }

    bool            GetTMIsDragging() { return m_bIsDragging; }
    void            SetTMIsDragging(bool _bDragging) { m_bIsDragging = _bDragging; }

public:
    //virtual void update();
    virtual void render(HDC _dc);
    virtual CObject* CloneObj();

    void render_grid(HDC _dc);
    void render_tile(HDC _dc);
    void render_selected_tile(HDC _dc);

public:
    CTexture* GetOriginTex() 
    { 
        if (m_pOriginTex == nullptr)
            return nullptr;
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

    bool CheckTileSolid(int _iTMIdx) 
    {
        // tilemap 벗어나면 무조건 false로 반환
        if (_iTMIdx < 0 || _iTMIdx >= m_vGridCount.x * m_vGridCount.y) return false;

        if (m_vecTile[_iTMIdx].bSolid) return true;
        else return false;
    }

    int GetTileSize() { return m_iTileSize; }
public:
    void SaveOpen();
    void SaveTileMap(const wstring& _strPath);
    void LoadOpen();
    void LoadTileMap(const wstring& _strePath);

public:
    CTileMap();
    CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex);
    ~CTileMap();
};

