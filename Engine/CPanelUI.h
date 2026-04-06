#pragma once
#include "CUI.h"
class CPanelUI :
    public CUI
{
private:
    Vec2        m_vDragStart;
    Vec2        m_vMouseOffset;

public:
    virtual void update() override;
    virtual CObject* CloneObj() override;
public:
    virtual void MouseOn() override;
    virtual void MouseLbtnDown() override;
    virtual void MouseLbtnUp() override;
    virtual void MouseLbtnClicked() override;

public:
    CPanelUI(bool _bCamAffected);
    ~CPanelUI();
};

