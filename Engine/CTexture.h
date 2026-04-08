#pragma once
#include "CRes.h"

class CTexture :
    public CRes
{
private:
    HDC         m_dc;
    HBITMAP     m_hBit;
    BITMAP      m_bitInfo;

public:
    void Load(const wstring& _wstrFilePath, COLORREF _tTransparentRGB);
    void Create(UINT _iWidth, UINT _iHeight);

    UINT Width() { return m_bitInfo.bmWidth; }
    UINT Height() { return m_bitInfo.bmHeight; }

    HDC GetDC() { return m_dc; }

private:
    CTexture();
    ~CTexture();

    friend class CResMgr;
    friend class CScene_Tool; // 1회성 복붙 Tex를 Creat할 것이기 때문에 friend로
    friend class CTileMap;    // 마찬가지
};

