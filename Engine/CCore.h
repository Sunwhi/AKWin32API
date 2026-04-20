#pragma once

// 싱글톤 패턴
// 객체의 생성을 1개로 제한
// 어디든 쉽게 접근 가능

class CTexture;
class CCore
{
	SINGLE(CCore);

	HWND		m_hWnd;					// 메인 윈도우 핸들
	POINT		m_ptWindowSize;			// 메인 윈도우 해상도
	POINT		m_ptRenderResolution;	// 게임이 그려지는 도화지 크기 / 기본 : 540,360
	HDC			m_hDC;					// 메인 윈도우에 Draw할 DC
	HMENU		m_hMenu;

	CTexture*	m_pBackBuffTex; // 백버퍼 텍스처

	// 자주 사용하는 GDI Object
	HBRUSH		m_arrBrush[(UINT)BRUSH_TYPE::END];
	HPEN		m_arrPen[(UINT)PEN_TYPE::END];
	
	ULONG_PTR	m_gdiplusToken; // GDI+ 사용키를 보관할 변수

private:
	void CreateBrushPen();

public:
	HRESULT Init(HWND _hWnd, POINT _ptResolution);
	void progress();

public:
	HWND GetMainHwnd() { return m_hWnd; }
	HDC  GetMainDC() { return m_hDC; }

	POINT GetResolution() { return m_ptRenderResolution; }
	void SetResolution(POINT _ptResolution) { m_ptRenderResolution = _ptResolution; }

	POINT GetWindowSize() { return m_ptWindowSize; }
	void SetWindowSize(POINT _ptResolution) { m_ptWindowSize = _ptResolution; }

	HBRUSH GetBrush(BRUSH_TYPE _eType) { return m_arrBrush[(UINT)_eType]; }
	HPEN GetPen(PEN_TYPE _eType) { return m_arrPen[(UINT)_eType]; }

public:
	void ShrinkWindow();
	void ExpandWindow();
	void ChangeWindowSize(bool _bMenu);
	void ChangeBackBuffSize(Vec2 _vSize);

private:
	void update();
};