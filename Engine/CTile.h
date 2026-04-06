#pragma once
#include "CObject.h"

class CTexture;
class CTile :
    public CObject
{
private:
    CTexture* m_pTileTex;
    int       m_iTileTexIdx;
    int       m_iTileMaxIdx;

private:
    //virtual void update();
    virtual void render(HDC _dc);
    virtual CObject* CloneObj() override;

public:
    void SetTexture(CTexture* _pTex) { m_pTileTex = _pTex; }
    void SetMaxIdx(int _iMax) { m_iTileMaxIdx = _iMax; }
    void PlusTileIdx() 
    { 
        if (m_iTileTexIdx == m_iTileMaxIdx)
        {
            m_iTileTexIdx = 0;
        }
        else
        {
            m_iTileTexIdx++;
        }
    }
    
public:
    void SaveTile(FILE* _pFile);
    void LoadTile(FILE* _pFile);

public:
    CTile();
    CTile(const CTile& _other);
    ~CTile();
};

