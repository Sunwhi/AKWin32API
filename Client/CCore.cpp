#include "pch.h"
#include "CCore.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CPathMgr.h"
#include "CMissileMgr.h"
//CCore* CCore::g_pInst = nullptr;

CCore::CCore()
	: m_hWnd{ nullptr }, m_ptResolution({}), m_hDC{ nullptr },
	  m_hBit{ nullptr }, m_memhDC{ nullptr }
{
}

CCore::~CCore()
{
	ReleaseDC(m_hWnd, m_hDC);

	DeleteDC(m_memhDC);
	DeleteObject(m_hBit);
}


HRESULT CCore::Init(HWND _hWnd, POINT _ptResolution)
{
	m_hWnd = _hWnd;
	m_ptResolution = _ptResolution;

	// 해상도에 맞게 윈도우 크기 조정
	RECT rt = { 0, 0, m_ptResolution.x, m_ptResolution.y };
	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, true);
	SetWindowPos(m_hWnd, nullptr, 300, 300, rt.right - rt.left, rt.bottom - rt.top, 0);

	// Manager 초기화
	CPathMgr::GetInstance()->init();
	CTimeMgr::GetInstance()->Init();
	CKeyMgr::GetInstance()->Init();
	CSceneMgr::GetInstance()->Init();
	CMissileMgr::GetInstance()->init();

	m_hDC = GetDC(m_hWnd);	// 윈도우의 비트맵을 hDC에 지정

	// 이중 버퍼링 용도의 비트맵과 DC를 만든다.
	m_hBit = CreateCompatibleBitmap(m_hDC, m_ptResolution.x, m_ptResolution.y);
	m_memhDC = CreateCompatibleDC(m_hDC);

	HBITMAP hOldBit = (HBITMAP)SelectObject(m_memhDC, m_hBit);
	DeleteObject(hOldBit);

	return S_OK;
}

void CCore::progress()
{
	// Manager update
	CTimeMgr::GetInstance()->update();	// delta time 계산
	CKeyMgr::GetInstance()->update();	// 키 입력 확인
	CSceneMgr::GetInstance()->update();	// 씬 업데이트

	// ==========
	// Rendering
	// ==========
	// 화면 clear
	Rectangle(m_memhDC, -1, -1, m_ptResolution.x + 1, m_ptResolution.y + 1);

	CSceneMgr::GetInstance()->render(m_memhDC);
	CTimeMgr::GetInstance()->render(m_memhDC);

	BitBlt(m_hDC, 0, 0, m_ptResolution.x, m_ptResolution.y,
		m_memhDC, 0, 0, SRCCOPY);
}




