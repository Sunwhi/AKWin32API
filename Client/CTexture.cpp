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

// 파일로부터 이미지를 불러와 비트맵에 저장하고 개인 dc를 생성 후 둘을 연결한다.
void CTexture::Load(const wstring& _wstrFilePath)
{
	// 파일로부터 불러온 데이터를 비트맵으로 생성
	m_hBit = (HBITMAP)LoadImage(nullptr, _wstrFilePath.c_str(), IMAGE_BITMAP, 0,0, LR_CREATEDIBSECTION | LR_LOADFROMFILE);
	if (m_hBit == nullptr)
	{
		DWORD dwError = GetLastError();
		// 여기에 중단점(F9)을 걸고 dwError 값을 확인하세요!
	}
	assert(m_hBit);

	// 비트맵과 연결할 DC
	m_dc = CreateCompatibleDC(CCore::GetInstance()->GetMainDC());

	// 비트맵과 DC 연결
	HBITMAP hPrevBitmap = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hPrevBitmap);

	// 비트맵 정보
	GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);

}
