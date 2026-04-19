#pragma once
#include "CRes.h"

class CTexture :
    public CRes
{
private:
    HDC         m_dc;
    HBITMAP     m_hBit;
    BITMAP      m_bitInfo;

    HDC         m_dc_Rev;
    HBITMAP     m_hBit_Rev;

public:
    void Load(const wstring& _wstrFilePath, COLORREF _tTransparentRGB);
    void Create(UINT _iWidth, UINT _iHeight);

    UINT GetWidth() { return m_bitInfo.bmWidth; }
    UINT GetHeight() { return m_bitInfo.bmHeight; }

    HDC GetDC() { return m_dc; }
    HDC GetRevDC() { return m_dc_Rev; }

private:
    CTexture();
    ~CTexture();

    friend class CResMgr;
    friend class CScene_Tool; // 1회성 복붙 Tex를 Creat할 것이기 때문에 friend로
    friend class CTileMap;    // 마찬가지
};

