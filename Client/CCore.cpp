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
#include "CTexture.h"
#include "CResMgr.h"


CCore::CCore()
	: m_hWnd{ nullptr }, m_ptResolution({}), m_hDC{ nullptr },
	  m_pBackBuffTex{ nullptr },
	  m_arrBrush{}, m_arrPen{}
{
}

CCore::~CCore()
{
	ReleaseDC(m_hWnd, m_hDC);

	for (size_t i = 0; i < (UINT)PEN_TYPE::END; i++)
	{
		DeleteObject(m_arrPen[i]);
	}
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
	CCamera::GetInstance()->init();
	CSceneMgr::GetInstance()->Init();
	CMissileMgr::GetInstance()->init();

	m_hDC = GetDC(m_hWnd);

	// 이중 버퍼링 용도의 텍스처를 만든다.
	m_pBackBuffTex = CResMgr::GetInstance()->CreateTexture(L"BackBuffer", (UINT)m_ptResolution.x, (UINT)m_ptResolution.y);

	// 자주 사용하는 브러쉬,펜 생성
	CreateBrushPen();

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
	Rectangle(m_pBackBuffTex->GetDC(), -1, -1, m_ptResolution.x + 1, m_ptResolution.y + 1);

	CCamera::GetInstance()->FadeIn(2.f);

	CSceneMgr::GetInstance()->render(m_pBackBuffTex->GetDC());
	CTimeMgr::GetInstance()->render(m_pBackBuffTex->GetDC());
	CCamera::GetInstance()->render(m_pBackBuffTex->GetDC());

	BitBlt(m_hDC, 0, 0, m_ptResolution.x, m_ptResolution.y,
		m_pBackBuffTex->GetDC(), 0, 0, SRCCOPY);




	// ============
	// Event Update
	// ============
	CEventMgr::GetInstance()->update();

}

void CCore::CreateBrushPen()
{
	// hollow brush
	m_arrBrush[(UINT)BRUSH_TYPE::HOLLOW] = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
	m_arrBrush[(UINT)BRUSH_TYPE::BLACK] = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
	m_arrBrush[(UINT)BRUSH_TYPE::RED] = (HBRUSH)CreateSolidBrush(RGB(255, 0, 0));

	// red blue green pen
	m_arrPen[(UINT)PEN_TYPE::RED] = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_arrPen[(UINT)PEN_TYPE::GREEN] = CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_arrPen[(UINT)PEN_TYPE::BLUE] = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));

}


