#pragma once
#include "CUI.h"
#include "CObject.h"
#include "CScene.h"

typedef void(*BTN_FUNC) (DWORD_PTR, DWORD_PTR);
typedef void(CScene::* SCENE_MEMFUNC) ();
typedef void(CObject::* OBJ_FUNC) ();

class CBtnUI :
    public CUI
{
public:
    BTN_FUNC        m_pFunc;
    DWORD_PTR       m_param1;
    DWORD_PTR       m_param2;

    SCENE_MEMFUNC   m_pSceneFunc;
    CScene*         m_pSceneInst;

public:
    virtual CObject* CloneObj() override;

public:
    virtual void MouseOn() override;
    virtual void MouseLbtnDown() override;
    virtual void MouseLbtnUp() override;
    virtual void MouseLbtnClicked() override;

    void SetClickedCallBack(BTN_FUNC _pFunc, DWORD_PTR _param1, DWORD_PTR _param2)
    {
        m_pFunc = _pFunc;
        m_param1 = _param1;
        m_param2 = _param2;
    }

    void SetClickedCallBack(SCENE_MEMFUNC _pFunc, CScene* _pInst)
    {
        m_pSceneFunc = _pFunc;
        m_pSceneInst = _pInst;
    }

public:
    CBtnUI(bool _bCamAffected);
    ~CBtnUI();
};

