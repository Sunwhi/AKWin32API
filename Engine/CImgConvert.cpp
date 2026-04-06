#include "pch.h"
#include "CImgConvert.h"
#include "CResMgr.h"
#include "CTexture.h"

CImgConvert::CImgConvert()
{
	m_pTex = CResMgr::GetInstance()->LoadTexture(L"Player", L"texture\\naruto.bmp", RGB(255,255,255));
}
//RGB(144, 176, 216)

CImgConvert::~CImgConvert()
{
}

void CImgConvert::AddAlpha()
{
	BITMAPINFO tInfo = {};
	tInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	tInfo.bmiHeader.biWidth = m_pTex->Width();
	tInfo.bmiHeader.biHeight = m_pTex->Height();
	tInfo.bmiHeader.biPlanes = 1;
	tInfo.bmiHeader.biBitCount = 32;
	tInfo.bmiHeader.biCompression = BI_RGB;

	DWORD* pNewBits = nullptr;
	HDC hDC = GetDC(nullptr);
}
