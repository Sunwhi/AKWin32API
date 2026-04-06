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

protected:
    bool            m_bMouseOn;     // UI 위에 마우스가 있는지
    bool            m_bFocused;     // 이 UI에 클릭을 하고 있는 상태이다. Focused

public:
    virtual void update() override;
    virtual void finalupdate() override;
    virtual void render(HDC _dc) override;

    virtual CObject* CloneObj() override;

public:
    void update_child();
    void render_child(HDC _dc);
    void finalupdate_child();

    void MouseOnCheck(); 

public:
    CUI* GetParent() { return m_pParentUI; }
    void SetParentUI(CUI* _pUI) { m_pParentUI = _pUI; }

    Vec2 GetFinalPos() { return m_vFinalPos; }
    void SetFinalPos(Vec2 _vPos) { m_vFinalPos = _vPos; }

    void SetFocusUI(bool _bFocus) { m_bFocused = _bFocus; }
    bool IsFocused() { return m_bFocused; }
    
    const vector<CUI*>& GetChildUI() { return m_vecChildUI; }
    void AddChildUI(CUI* _pUI)
    {
        m_vecChildUI.push_back(_pUI);
        _pUI->SetParentUI(this);
    }

    bool IsMouseOn() { return m_bMouseOn; }

public:
    virtual void MouseOn();
    virtual void MouseLbtnDown();
    virtual void MouseLbtnUp();
    virtual void MouseLbtnClicked();

public:
    CUI(bool _bCamAffected);
    CUI(const CUI& _other);
    virtual ~CUI();

    friend class CUIMgr;
};

