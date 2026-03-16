#pragma once
#include "CUI.h"
class CBtnUI :
    public CUI
{
public:
    virtual CObject* CloneObj() override;

public:
    virtual void MouseOn() override;
    virtual void MouseLbtnDown() override;
    virtual void MouseLbtnUp() override;
    virtual void MouseLbtnClicked() override;

public:
    CBtnUI(bool _bCamAffected);
    ~CBtnUI();
};

