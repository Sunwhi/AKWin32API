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
void CTexture::Load(const wstring& _wstrFilePath, COLORREF _tTransparentRGB)
{
	// 1. GDI+를 사용하여 이미지 로드
	Gdiplus::Bitmap* pBitmap = Gdiplus::Bitmap::FromFile(_wstrFilePath.c_str());
	assert(pBitmap);

	UINT width = pBitmap->GetWidth();
	UINT height = pBitmap->GetHeight();

	// 2. 엔진 규격에 맞는 32비트 명세서 작성
	BITMAPINFO tInfo = {};
	tInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	tInfo.bmiHeader.biWidth = width;
	tInfo.bmiHeader.biHeight = -((int)height);
	tInfo.bmiHeader.biPlanes = 1;
	tInfo.bmiHeader.biBitCount = 32;
	tInfo.bmiHeader.biCompression = BI_RGB;

	HDC hMainDC = CCore::GetInstance()->GetMainDC();
	void* pPixels = nullptr; // 목적지(DIB)의 픽셀 시작 주소

	// 3. 우리의 목적지, 32비트 DIB 도화지 생성
	m_hBit = CreateDIBSection(hMainDC, &tInfo, DIB_RGB_COLORS, &pPixels, nullptr, 0);
	assert(m_hBit);

	// 4. GDI+의 강력한 기능: 미리 곱해진 알파(Pre-multiplied Alpha) 추출
	// AlphaBlend 함수는 RGB 값에 Alpha가 미리 곱해져 있는 포맷(PARGB)을 요구합니다.
	// LockBits를 쓸 때 포맷을 PARGB로 지정하면 GDI+가 알아서 계산까지 다 해줍니다!
	Gdiplus::Rect rect(0, 0, width, height);
	Gdiplus::BitmapData bmpData;
	pBitmap->LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmpData);

	// 5. 메모리 고속 복사
	BYTE* pDest = (BYTE*)pPixels;
	BYTE* pSrc = (BYTE*)bmpData.Scan0;
	int destStride = width * 4;

	for (UINT y = 0; y < height; y++)
	{
		// 한 줄(Row)씩 고속 복사
		memcpy(pDest + (y * destStride), pSrc + (y * bmpData.Stride), destStride);
	}

	// 6. GDI+ 객체 청소
	pBitmap->UnlockBits(&bmpData);
	delete pBitmap;

	// 7.  엔진 멤버 DC와 연결
	m_dc = CreateCompatibleDC(hMainDC);
	HBITMAP hPrevBitmap = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hPrevBitmap);

	GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);
}

void CTexture::Create(UINT _iWidth, UINT _iHeight)
{
	HDC hMainDC = CCore::GetInstance()->GetMainDC();

	m_hBit = CreateCompatibleBitmap(hMainDC, _iWidth, _iHeight);
	m_dc = CreateCompatibleDC(hMainDC);

	HBITMAP hOldBit = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hOldBit);

	GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);
}
//RGB(144, 176, 216)