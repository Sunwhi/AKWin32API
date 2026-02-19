#pragma once
#include "CObject.h"

class CTexture;

class CPlayer :
    public CObject
{
private:
    CTexture* m_pTex;

public:
    void CreateMissile();

public:
    virtual void update() override;
    virtual void render(HDC _dc) override;

public:
    CPlayer();
    ~CPlayer();
};

