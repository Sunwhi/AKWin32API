#pragma once
#include "CScene_Tool.h"

class CUI;
class CScene_Tool :
    public CScene
{
private:
    CUI* m_pUI;

public:
    virtual void update() override; 
    virtual void Enter() override;
    virtual void Exit()  override;

public:
    void SetTileIdx();

    void SaveTileData();
    void SaveTile(const wstring& _strFilePath);

    void LoadTileData();

public:
    CScene_Tool();
    ~CScene_Tool();
};


