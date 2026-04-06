#pragma once
#include "CScene.h"

class CUI;
class CTexture;
class CScene_Tool :
    public CScene
{
private:
    CUI*        m_pUI;
    Vec2        m_vGrid;
    CTexture*   m_pTex;     // 배치할 전체 이미지 텍스처

public:
    virtual void update() override; 
    virtual void Enter() override;
    virtual void Exit()  override;
    virtual void render(HDC _dc) override;

public:
    void SetGridIdx(Vec2 _vGrid) { m_vGrid = _vGrid; }

    void LoadTileTex();
    void LoadTex(wstring& _strRelativePath);
    //void SetTileIdx();

    //void SaveTileData();
    //void SaveTile(const wstring& _strFilePath);

    //void LoadTileData();

public:
    CScene_Tool();
    ~CScene_Tool();
};


