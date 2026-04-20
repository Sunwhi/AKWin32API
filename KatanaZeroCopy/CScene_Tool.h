#pragma once
#include "CScene.h"

class CUI;
class CTexture;
class CTileMap;
class CScene_Tool :
    public CScene
{
private:
    CUI*        m_pUI;

    Vec2        m_vToolResolution;   // tool scene만의 backbuffer resolution

    CTexture*   m_pTileSetTex;      // 배치할 원본 타일셋 이미지 텍스처
    Vec2        m_vGridCount;       // 원본 !!tileset의!!! 네모 격자 개수
    int         m_iTileSize;        // 타일 하나 가로세로 크기 36x36


    CTileMap*   m_pTileMap;         // 옮길 타일을 배치할 새로운 타일맵
                                    // 현재 메뉴바에 타일생성하면 new 할당됨
    
    // Drag 구현
    bool        m_bIsDragging;       // 마우스를 드래그중인가?    
    int         m_iSelectedImgIdx;  // 선택한 타일의 인덱스

public:
    virtual void update() override; 
    void update_tilemap();

    virtual void Enter() override;
    void EnterUISet();

    virtual void Exit()  override;

    virtual void render(HDC _dc) override;
    void render_tex(HDC _dc);
    void render_selected_tile(HDC _dc);

public:
    void SetGridIdx(Vec2 _vGrid) { m_vGridCount = _vGrid; }

    void SetTileMap(CTileMap* _pTM) { m_pTileMap = _pTM; }
    CTileMap* GetTileMap() { return m_pTileMap; }

    // katanazero 원본 타일셋 리소스 불러오기
    void LoadResTileSet();
    void LoadTex(wstring& _strRelativePath);

    void SaveTileMap();
    void LoadTileMap();

    CTileMap* LoadTileMap(const wstring& _strRelativePath);

    CTexture* GetTileSetTex() { return m_pTileSetTex; }

    Vec2    GetToolResolution() { return m_vToolResolution; }

public:
    CScene_Tool();
    ~CScene_Tool();
};


