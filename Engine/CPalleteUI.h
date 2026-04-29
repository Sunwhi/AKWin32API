#pragma once
#include "CUI.h"

enum class BACKGROUND_COLOR 
{
    BLACK,
    WHITE,
};
class CTexture;
class CPalleteUI :
    public CUI
{
private:
    CTexture*           m_pTex;
    int                 m_iTileSize;

    Vec2                m_vScroll;  // x,y축으로 이동한 정도

    int                 m_iClickedIdx; // Texture의 선택된 idx

    BACKGROUND_COLOR    m_eBGColor;

public:
    void update() override;
    void update_scroll();
    
    virtual void render(HDC _dc) override;
    virtual CUI* CloneObj() override;

public:
    Vec2 GetRenderPos(Vec2 _vPos)
    {
        return _vPos - m_vScroll;
    }
    Vec2 GetRealPos(Vec2 _vPos)
    {
        return _vPos + m_vScroll;
    }
    void SetTexture(CTexture* _pTex) { m_pTex = _pTex; }

    int GetClickedIdx() { return m_iClickedIdx; }
    void SetClickedIdx(int _iIdx) { m_iClickedIdx = _iIdx; }

    int GetTileSize() { return m_iTileSize; }

public:
    CPalleteUI(bool _bCamAffected);
    ~CPalleteUI();
};

