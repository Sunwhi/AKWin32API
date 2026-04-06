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

    Vec2        m_vGrid;            // 네모 격자 개수
    CTexture*   m_pOriginTex;       // 배치할 원본 타일맵 이미지 텍스처
    CTileMap*   m_pTileMap;         // 타일을 배치할 전체 타일맵
    int         m_iTileSize;        // 타일 하나 가로세로 크기 36x36
    
    // Drag 구현
    bool        m_bIsDraging;       // 마우스를 드래그중인가?
    int         m_iSelectedImgIdx;           // 선택한 타일의 인덱스
    CTexture*   m_pSelectedTex;     // 선택한 타일을 복사해온다.

public:
    virtual void update() override; 

    virtual void Enter() override;
    void EnterUISet();

    virtual void Exit()  override;

    virtual void render(HDC _dc) override;
    void render_tex(HDC _dc);
    void render_selected_tile(HDC _dc);

public:
    void SetGridIdx(Vec2 _vGrid) { m_vGrid = _vGrid; }

    void LoadResTileMap();
    void LoadTex(wstring& _strRelativePath);

    void SaveTileMap();

    CTexture* GetOriginTex() { return m_pOriginTex; }
public:
    CScene_Tool();
    ~CScene_Tool();
};


