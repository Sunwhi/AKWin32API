#pragma once
#include "CScene.h"
#include "CTileMap.h"

enum class EDIT_TYPE
{
    NONE,
    DRAW,   // Z
    ERASE,  // X
    SOLID,  // C
    SPOID,  // ALT
    END
};
enum class BRUSH_SOURCE
{
    PALLETE,
    TILEMAP,
    END
};

class CUI;
class CTexture;
class CPalleteUI;
class CComponent;
class CTileMap;
class CScene_Tool :
    public CScene
{
private:
    tTile           m_tBrush;           // 찍은 타일을 담고 있을 브러쉬
    BRUSH_SOURCE    m_eBrushSource;

    EDIT_TYPE       m_eEditType;
    TILE_LAYER      m_eCurLayer;

    // UI
    CUI*            m_pUI;
    CPalleteUI*     m_pPallete;
    Vec2            m_vPalleteSize;

    Vec2            m_vToolResolution;  // tool scene만의 backbuffer resolution

    CTexture*       m_pTileset;         // 배치할 원본 타일셋 이미지 텍스처
    Vec2            m_vGridCount;       // 원본 !!tileset의!!! 네모 격자 개수
    int             m_iTileSize;        // 타일 하나 가로세로 크기 36x36


    CObject*        m_pTileMapObj;         // 옮길 타일을 배치할 새로운 타일맵, 현재 메뉴바에 타일생성하면 new 할당됨
    CTileMap*       m_pTileMapComp;        // 컴포넌트 캐싱. tilemap 만들어질 때 받아옴. obj와 관계에서 댕글링 포인터 주의!!!!

public:
    virtual void update() override; 
    void update_key();
    void update_pallete();
    void update_tilemap();

    virtual void Enter() override;
    void EnterUISet();

    virtual void Exit()  override;

    virtual void render(HDC _dc) override;
    void render_selected_tile(HDC _dc);
    void render_tilemap_grid(HDC _dc);

public:
    void SetGridIdx(Vec2 _vGrid) { m_vGridCount = _vGrid; }

    void SetTileMapObj(CObject* _pTM) { m_pTileMapObj = _pTM; }
    CObject* GetTileMapObj() { return m_pTileMapObj; }

    // 캐싱 위한 함수(1. 메뉴바에서 Tilemap  생성 / 2. Load할 때)
    void SetTileMapComp(CTileMap* _pComp) { m_pTileMapComp = _pComp; }

    CTexture* GetTileSetTex() { return m_pTileset; }

    Vec2    GetToolResolution() { return m_vToolResolution; }

    void SetBrush(tTile _tTile, BRUSH_SOURCE _eSource)
    {
        m_tBrush = _tTile;
        m_eBrushSource = _eSource;
    }

public:
    void ResizeTileMap(Vec2 _vResize);

public:
    // katanazero 원본 타일셋 리소스 불러오기
    void LoadResTileSet();
    void LoadTex(const wstring& _strKey, wstring& _strRelativePath);

    //void SaveScene(wstring _strRelativePath);     // Scene.h의 savescenedata로 대체
    void SaveFileExOpen();
    
    //void LoadScene(wstring _strRelativePath);
    void LoadFileExOpen();

    void LoadPrefab(wstring _strRelativePath);
    void LoadPrefabExOpen();

public:
    CScene_Tool();
    ~CScene_Tool();
};


