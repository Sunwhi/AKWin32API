#include "pch.h"
#include "CTexture.h"
#include "CCore.h"

CTexture::CTexture()
	: m_dc{ 0 },
	  m_hBit{ 0 },
	  m_bitInfo{}
{
}

CTexture::~CTexture()
{
	DeleteDC(m_dc);
	DeleteObject(m_hBit);
}

void CTexture::Load(const wstring& _wstrFilePath)
{
	// 파일로부터 불러온 데이터를 비트맵으로 생성
	m_hBit = (HBITMAP)LoadImage(nullptr, _wstrFilePath.c_str(), IMAGE_BITMAP, 0,0, LR_CREATEDIBSECTION | LR_LOADFROMFILE);
	assert(m_hBit);

	// 비트맵과 연결할 DC
	m_dc = CreateCompatibleDC(CCore::GetInstance()->GetMainDC());

	// 비트맵과 DC 연결
	HBITMAP hPrevBitmap = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hPrevBitmap);

	// 비트맵 정보
	GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);

}
