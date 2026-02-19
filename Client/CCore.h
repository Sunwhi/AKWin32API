#pragma once

// 싱글톤 패턴
// 객체의 생성을 1개로 제한
// 어디든 쉽게 접근 가능


class CCore
{
	SINGLE(CCore);

private:
	HWND	m_hWnd;			// 메인 윈도우 핸들
	POINT	m_ptResolution;	// 메인 윈도우 해상도
	HDC		m_hDC;			// 메인 윈도우에 Draw할 DC

	HBITMAP m_hBit;
	HDC		m_memhDC;

public:
	HRESULT Init(HWND _hWnd, POINT _ptResolution);
	void progress();

public:
	HWND GetMainHwnd() { return m_hWnd; }
	HDC  GetMainDC() { return m_hDC; }
	POINT GetResolution() { return m_ptResolution; }

private:
	void update();
	void render();

};