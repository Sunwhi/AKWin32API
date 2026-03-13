#pragma once
#include "CObject.h"

class CUI :
    public CObject
{
private:
    vector<CUI*>    m_vecChildUI;
    CUI*            m_pParentUI;
    Vec2            m_vFinalPos;

    bool            m_bCamAffected; // UI가 카메라 영향을 받는지 유무
    bool            m_bMouseOn;     // UI 위에 마우스가 있는지
    bool            m_bLbtnDown;     // 좌클릭이 눌렸다

public:
    virtual void update() override;
    virtual void finalupdate() override;
    virtual void render(HDC _dc) override;

public:
    void update_child();
    void render_child(HDC _dc);
    void finalupdate_child();

    void MouseOnCheck(); 

public:
    CUI* GetParent() { return m_pParentUI; }
    Vec2 GetFinalPos() { return m_vFinalPos; }
    const vector<CUI*>& GetChildUI() { return m_vecChildUI; }
    
    bool IsMouseOn() { return m_bMouseOn; }

    void SetParentUI(CUI* _pUI) { m_pParentUI = _pUI; }

    void AddChildUI(CUI* _pUI)
    {
        m_vecChildUI.push_back(_pUI);
        _pUI->SetParentUI(this);
    }

public:
    virtual void MouseOn();
    virtual void MouseLbtnDown();
    virtual void MouseLbtnUp();
    virtual void MouseLbtnClicked();

public:
    CUI(bool _bCamAffected);
    virtual ~CUI();

    friend class CUIMgr;
};

