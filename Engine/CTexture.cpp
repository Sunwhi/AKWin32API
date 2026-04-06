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
	// 1. 임시로 원본 24비트 이미지 로드
	HBITMAP hOriginBit = (HBITMAP)LoadImage(nullptr, _wstrFilePath.c_str(), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_LOADFROMFILE);
	assert(hOriginBit);

	// 원본 비트맵 정보 추출
	BITMAP bitInfo = {};
	GetObject(hOriginBit, sizeof(BITMAP), &bitInfo);

	// 2. 32비트(알파 포함) 명세서 작성
	BITMAPINFO tInfo = {};
	tInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	tInfo.bmiHeader.biWidth = bitInfo.bmWidth;
	tInfo.bmiHeader.biHeight = -bitInfo.bmHeight; // 핵심: 마이너스를 붙여 상하 반전 방지 (Top-Down DIB)
	tInfo.bmiHeader.biPlanes = 1;
	tInfo.bmiHeader.biBitCount = 32; // 24 -> 32비트
	tInfo.bmiHeader.biCompression = BI_RGB;

	// 3. 선휘님 방식대로 MainDC를 사용하여 32비트 새 비트맵(DIB) 생성
	HDC hMainDC = CCore::GetInstance()->GetMainDC();
	DWORD* pNewBits = nullptr; // 픽셀 조작용 포인터
	m_hBit = CreateDIBSection(hMainDC, &tInfo, DIB_RGB_COLORS, (void**)&pNewBits, nullptr, 0);
	assert(m_hBit);

	// 4. 픽셀 복사를 위한 DC 세팅
	// 원본 24비트를 쥐고 있을 임시 DC
	HDC hOriginDC = CreateCompatibleDC(hMainDC);
	HBITMAP hOldOriginBit = (HBITMAP)SelectObject(hOriginDC, hOriginBit);

	// 우리의 멤버 DC (m_dc) 세팅
	m_dc = CreateCompatibleDC(hMainDC);
	HBITMAP hPrevBitmap = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hPrevBitmap);

	// 5. 픽셀 복사 및 마젠타(핑크) 배경 알파값 0으로 굽기
	COLORREF dwColorKey = _tTransparentRGB;
	int iWidth = bitInfo.bmWidth;
	int iHeight = bitInfo.bmHeight;

	for (int y = 0; y < iHeight; ++y)
	{
		for (int x = 0; x < iWidth; ++x)
		{
			// 원본에서 색상 추출
			COLORREF color = GetPixel(hOriginDC, x, y);
			BYTE r = GetRValue(color);
			BYTE g = GetGValue(color);
			BYTE b = GetBValue(color);

			// 컬러키 검사: 핑크색이면 알파 0(투명), 아니면 255(불투명)
			BYTE a = (color == dwColorKey) ? 0 : 255;

			// 새 메모리에 32비트 ARGB 조립해서 넣기
			pNewBits[y * iWidth + x] = (a << 24) | (r << 16) | (g << 8) | b;
		}
	}

	// 6. 다 쓴 원본(24비트) 메모리 깔끔하게 청소
	SelectObject(hOriginDC, hOldOriginBit);
	DeleteDC(hOriginDC);
	DeleteObject(hOriginBit);

	// 최종 완성된 32비트 비트맵의 정보를 멤버 변수에 저장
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