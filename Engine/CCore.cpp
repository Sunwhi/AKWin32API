#include "pch.h"
#include "CCore.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CPathMgr.h"
#include "CMissileMgr.h"
#include "CCollisionMgr.h"
#include "CEventMgr.h"
#include "CCamera.h"
#include "CUIMgr.h"
#include "CTexture.h"3
#include "CResMgr.h"
#include "CSelectGDI.h"
#include "CSoundMgr.h"
#include "CScene_Tool.h"

CCore::CCore()
	: m_hWnd{ nullptr }, m_ptResolution({}), m_hDC{ nullptr },
	  m_pBackBuffTex{ nullptr },
	m_arrBrush{}, m_arrPen{}, m_hMenu{ nullptr }, m_gdiplusToken{}
{
}

CCore::~CCore()
{
	ReleaseDC(m_hWnd, m_hDC);

	for (size_t i = 0; i < (UINT)PEN_TYPE::END; i++)
	{
		DeleteObject(m_arrPen[i]);
	}

	Gdiplus::GdiplusShutdown(m_gdiplusToken);
}


HRESULT CCore::Init(HWND _hWnd, POINT _ptResolution)
{
	m_hWnd = _hWnd;
	m_ptResolution = _ptResolution;
	
	
	// 운영체제에게 현재 모니터의 실제 화면 크기를 물어본다.
	int iScreenWidth = GetSystemMetrics(SM_CXSCREEN);
	int iScreenHeight = GetSystemMetrics(SM_CYSCREEN);
	RECT rt = { 0, 0, iScreenWidth,iScreenHeight };
	// 타이틀 바 없애기
	//SetWindowLong(m_hWnd, GWL_STYLE, WS_POPUP);

	// 모니터 크기에 맞게 윈도우 크기설정
	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, true);
	SetWindowPos(m_hWnd, nullptr, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top, 0);

	// 해상도에 맞게 윈도우 크기 조정
	//RECT rt = { 0, 0, m_ptResolution.x, m_ptResolution.y };
	//AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, true);
	//SetWindowPos(m_hWnd, nullptr, 300, 300, rt.right - rt.left, rt.bottom - rt.top, 0);

	m_hDC = GetDC(m_hWnd);

	m_hMenu = GetMenu(m_hWnd);

	// 이중 버퍼링 용도의 텍스처를 만든다.
	m_pBackBuffTex = CResMgr::GetInstance()->CreateTexture(L"BackBuffer", (UINT)m_ptResolution.x / 2, (UINT)m_ptResolution.y / 2);

	// 자주 사용하는 브러쉬,펜 생성
	CreateBrushPen();

	// Manager 초기화
	CPathMgr::GetInstance()->init();
	CTimeMgr::GetInstance()->Init();
	CKeyMgr::GetInstance()->Init();
	CCamera::GetInstance()->init();
	CSoundMgr::GetInstance()->init();
	// Scene에서 필요한 것들 위에서 init해야함.
	CMissileMgr::GetInstance()->init();


	Gdiplus::GdiplusStartupInput gdiplusStartInput;
	Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartInput, NULL);

	return S_OK;
}

void CCore::progress()
{

	// ==============
	// Manager update
	// ==============
	CTimeMgr::GetInstance()->update();	// delta time 계산
	CKeyMgr::GetInstance()->update();	// 키 입력 확인
	CCamera::GetInstance()->update();


	// ============
	// Scene Update
	// ============
	CSceneMgr::GetInstance()->update();	// 씬 업데이트


	// 충돌 검사 update
	CCollisionMgr::GetInstance()->update();

	// UI 이벤트 체크
	CUIMgr::GetInstance()->update();

	// ==========
	// Rendering
	// ==========
	// 화면 clear
	{
		// TOOL 씬만 배경 흰색. 나머진 검은색
		CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
		if(dynamic_cast<CScene_Tool*>(pCurScene))//SCENE_TYPE::TOOL)
		{
			CSelectGDI gdi(m_pBackBuffTex->GetDC(), BRUSH_TYPE::WHITE);
			Rectangle(m_pBackBuffTex->GetDC(), -1, -1, m_ptResolution.x + 1, m_ptResolution.y + 1);
		}
		else
		{
			CSelectGDI gdi(m_pBackBuffTex->GetDC(), BRUSH_TYPE::BLACK);
			Rectangle(m_pBackBuffTex->GetDC(), -1, -1, m_ptResolution.x + 1, m_ptResolution.y + 1);
		}

	}
	
	CSceneMgr::GetInstance()->render(m_pBackBuffTex->GetDC());
	CTimeMgr::GetInstance()->render(m_pBackBuffTex->GetDC());
	CCamera::GetInstance()->render(m_pBackBuffTex->GetDC());
	

	RECT rt;
	GetClientRect(m_hWnd, &rt);
	int iWindowWidth = rt.right - rt.left;
	int iWindowHeight = rt.bottom - rt.top;				
	SetStretchBltMode(m_hDC, COLORONCOLOR);
	StretchBlt(m_hDC, 0, 0, iWindowWidth, iWindowHeight,
		m_pBackBuffTex->GetDC(), 0, 0, m_ptResolution.x / 2, m_ptResolution.y / 2, SRCCOPY);

	/*BitBlt(m_hDC, 0, 0, m_ptResolution.x, m_ptResolution.y,
		m_pBackBuffTex->GetDC(), 0, 0, SRCCOPY);*/



	// ============
	// Event Update
	// ============
	CEventMgr::GetInstance()->update();

	// wheel dir 초기화
	CKeyMgr::GetInstance()->ClearKeyState();
}

void CCore::DockMenu()
{
	SetMenu(m_hWnd, m_hMenu);
	ChangeWindowSize(true);
}

void CCore::DivideMenu()
{
	SetMenu(m_hWnd, nullptr);
	ChangeWindowSize(false);
	//DestroyMenu(m_hMenu);
}

void CCore::ChangeWindowSize(bool _bMenu)
{
	if (_bMenu)
	{
		// 해상도에 맞게 윈도우 크기 조정
		RECT rt = { 0, 0, m_ptResolution.x, m_ptResolution.y };
		AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, _bMenu);
		SetWindowPos(m_hWnd, nullptr, 300, 200, rt.right - rt.left, rt.bottom - rt.top, 0);
	}
	else
	{
		// 운영체제에게 현재 모니터의 실제 화면 크기를 물어본다.
		int iScreenWidth = GetSystemMetrics(SM_CXSCREEN);
		int iScreenHeight = GetSystemMetrics(SM_CYSCREEN);
		RECT rt = { 0, 0, iScreenWidth, iScreenHeight };
		//SetWindowLong(m_hWnd, GWL_STYLE, WS_POPUP);
		AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, _bMenu);

		// 모니터 크기에 맞게 윈도우 크기설정
		SetWindowPos(m_hWnd, nullptr, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top, 0);
	}
}

void CCore::CreateBrushPen()
{
	// hollow brush
	m_arrBrush[(UINT)BRUSH_TYPE::HOLLOW] = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
	m_arrBrush[(UINT)BRUSH_TYPE::BLACK] = (HBRUSH)GetStockObject(BLACK_BRUSH);
	m_arrBrush[(UINT)BRUSH_TYPE::RED] = (HBRUSH)CreateSolidBrush(RGB(255, 0, 0));
	m_arrBrush[(UINT)BRUSH_TYPE::WHITE] = (HBRUSH)CreateSolidBrush(RGB(255, 255, 255));

	// red blue green pen
	m_arrPen[(UINT)PEN_TYPE::RED] = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_arrPen[(UINT)PEN_TYPE::GREEN] = CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_arrPen[(UINT)PEN_TYPE::BLUE] = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
	m_arrPen[(UINT)PEN_TYPE::SOFTRED] = CreatePen(PS_SOLID, 1, RGB(255, 125, 125));
	m_arrPen[(UINT)PEN_TYPE::SOFTGREEN] = CreatePen(PS_SOLID, 1, RGB(125, 255, 125));
	m_arrPen[(UINT)PEN_TYPE::SOFTBLUE] = CreatePen(PS_SOLID, 1, RGB(125, 125, 255));

}


