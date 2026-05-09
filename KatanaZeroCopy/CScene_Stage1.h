#pragma once
#include "CScene.h"

class CTileMap;
class CScene_Stage1 :
    public CScene
{
private:
    CTileMap*   m_pTileMap;
    CObject*    m_pPlayer;

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;
    virtual void Enter() override;
    virtual void Exit() override;

public:
    CTileMap* GetTileMap() { return m_pTileMap; }
    void    SetTileMap(CTileMap* _pTileMap) { m_pTileMap = _pTileMap; }

public:
    CScene_Stage1();
    ~CScene_Stage1();
};

