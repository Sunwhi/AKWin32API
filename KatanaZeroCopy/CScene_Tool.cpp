#include "pch.h"
#include "CScene_Tool.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CObject.h"
#include "CCollisionMgr.h"
#include "CCore.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CTimeMgr.h"
#include "CUI.h"
#include "CPanelUI.h"
#include "CBtnUI.h"
#include "CUIMgr.h"
#include "CPathMgr.h"
#include "Resource.h"
#include "CSelectGDI.h"
#include "CTileMap.h"

CScene_Tool::CScene_Tool()
	: m_pUI{ nullptr }, m_vGridCount{}, m_pOriginTex{ nullptr }
	, m_pTileMap{ nullptr }, m_iTileSize{ 36 }, m_bIsDragging{ false }
	, m_iSelectedImgIdx{ -1 }
{
}

CScene_Tool::~CScene_Tool()
{
}
void ChangeScene(DWORD_PTR, DWORD_PTR);

void CScene_Tool::Enter()
{
	CCore::GetInstance()->DockMenu();

	EnterUISet();
	LoadStoredObj();

	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vInitLook = vResolution / 2;
	CCamera::GetInstance()->SetLookAt(vInitLook);
	CCamera::GetInstance()->SetCurLookAt(vInitLook);
	//CCamera::GetInstance()->SetPrevLookAt(vInitLook);
}

void CScene_Tool::Exit()
{
	StoreLoadObj();
	DeleteObjSceneChange();
	CCollisionMgr::GetInstance()->Reset();

	CCore::GetInstance()->DivideMenu();
}


void CScene_Tool::update()
{
	CScene::update();

	/*if (KEY_TAP(KEY::LBTN))
	{
		Vec2 vMousePos = MOUSE_POS;
		Vec2 vLookAt = CCamera::GetInstance()->GetRealPos(vMousePos);
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}*/
	if (KEY_HOLD(KEY::A))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x -= 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::W))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y -= 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::D))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x += 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::S))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y += 400.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}

	if (KEY_TAP(KEY::Q))
	{
		CUIMgr::GetInstance()->SetFocusedParent(m_pUI);
	}

	if (KEY_TAP(KEY::CTRL))
	{
		LoadResTileMap();
	}



	// 타일 드래그해서 옮기기
	if (m_pOriginTex != nullptr)
	{
		if (KEY_TAP(KEY::LBTN))
		{
			if (m_pOriginTex == nullptr) return;

			int iWidth = m_pOriginTex->Width();
			int iHeight = m_pOriginTex->Height();


			Vec2 vMousePos = MOUSE_POS;
			vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);

			// 0,0으로 조정된 위치, 계산 편하게 하기 위해
			Vec2 vOrgMousePos = vMousePos + Vec2((float)iWidth, 0.f);

			// 전체 이미지 안쪽 영역을 클릭해야 드래그 시작
			if (vOrgMousePos.x > 0.f && vOrgMousePos.x < iWidth
				&& vOrgMousePos.y > 0.f && vOrgMousePos.y < iHeight)
			{
				m_bIsDragging = true;
			}

			Vec2 vTileCount = m_vGridCount;	// 이미지의 타일 가로세로 총 개수
			int iXIdx = (int)vOrgMousePos.x / m_iTileSize;
			int iYIdx = (int)vOrgMousePos.y / m_iTileSize;

			m_iSelectedImgIdx = iYIdx * (int)vTileCount.x + iXIdx; // 전체 타일 이미지의 몇번째 인덱스를 클릭했는가?
		}
	}

	// 드래그한걸 TileMap에 가져다 붙여놓기
	if (m_pTileMap != nullptr)
	{
		if (KEY_AWAY(KEY::LBTN) && m_bIsDragging)
		{
			m_bIsDragging = false;

			Vec2 vMousePos = MOUSE_POS;
			vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);

			Vec2 vTMGridCount = m_pTileMap->GetGridCount();
			int iXIdx = (int)vMousePos.x / m_iTileSize;
			int iYIdx = (int)vMousePos.y / m_iTileSize;

			int iTMIdx = iYIdx * (int)vTMGridCount.x + iXIdx;	// TileMap의 몇번째 인덱스인지

			int iTMEndIdx = vTMGridCount.x * vTMGridCount.y - 1;	// Tilemap 마지막 인덱스

			// 타일맵 안에서 뗏을 때만 settileinfo
			if (0 <= iTMIdx && iTMIdx <= iTMEndIdx)
			{
				// TileMap의 iTMIdx번째 인덱스에, originTex의 m_iSelectedImgIdx 인덱스 이미지를 넣는다.
				m_pTileMap->SetTileInfo(iTMIdx, m_iSelectedImgIdx, true);
			}
		}
	}
}

void CScene_Tool::render(HDC _dc)
{
	if (m_pOriginTex != nullptr)
	{
		render_tex(_dc);
	}
	render_selected_tile(_dc);

	CScene::render(_dc);
}

// 원본 텍스쳐맵 관련 그리기
void CScene_Tool::render_tex(HDC _dc)
{
	////////////////
	// Texture 그리기
	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	UINT iHeight = m_pOriginTex->Height();
	UINT iWidth = m_pOriginTex->Width();

	Vec2 vLeftTop = Vec2((float)(-1) * iWidth, 0.f);

	Vec2 vRenderPos = CCamera::GetInstance()->GetRenderPos(vLeftTop);
	TransparentBlt(_dc
		, (int)vRenderPos.x, (int)vRenderPos.y, iWidth, iHeight
		, m_pOriginTex->GetDC()
		, 0, 0, iWidth, iHeight
		, RGB(255, 255, 255));


	/////////////
	// 격자 그리기
	CSelectGDI gdi = CSelectGDI(_dc, PEN_TYPE::SOFTBLUE);
	CSelectGDI gdi2 = CSelectGDI(_dc, BRUSH_TYPE::HOLLOW);

	float fLeft = 0.f;
	float fTop = 0.f;
	float fRight = 0.f;
	float fBottom = 0.f;
	
	// 절두체 최적화
	Vec2 vCurLook = CCamera::GetInstance()->GetCurLookAt();

	float fLeftBound = vCurLook.x - vResolution.x / 2;
	float fTopBound = vCurLook.y - vResolution.y / 2;
	float fRightBound = vCurLook.x + vResolution.x / 2;
	float fBottomBound = vCurLook.y + vResolution.y / 2;

	for (int i = 0; i < m_vGridCount.y; i++)
	{
		for (int j = 0; j < m_vGridCount.x; j++)
		{
			fLeft = (float)j * 36 + vLeftTop.x;
			fTop = (float)i * 36 + vLeftTop.y;
			fRight = (float)(j + 1) * 36 + vLeftTop.x;
			fBottom = (float)(i + 1) * 36 + vLeftTop.y;

			if (!(fRight < fLeftBound || fBottom < fTopBound
				|| fLeft > fRightBound || fTop > fBottomBound))
			{
				Vec2 vLeftTop = CCamera::GetInstance()->GetRenderPos(Vec2(fLeft, fTop));
				Vec2 vRightBottom = CCamera::GetInstance()->GetRenderPos(Vec2(fRight, fBottom));

				Rectangle(_dc, (int)vLeftTop.x, (int)vLeftTop.y, (int)vRightBottom.x, (int)vRightBottom.y);
			}
		}
	}
}

// 선택된 Drag중인 타일이 그려지는 과정
void CScene_Tool::render_selected_tile(HDC _dc)
{
	if (m_bIsDragging)
	{
		if (KEY_HOLD(KEY::LBTN))
		{
			Vec2 vMousePos = MOUSE_POS;
			vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);	// 현재 마우스 위치
			Vec2 vSelectedLT = Vec2(vMousePos.x - m_iTileSize / 2, vMousePos.y - m_iTileSize / 2);	// 현재 선택된 텍스처의 왼쪽 위 pos
			vSelectedLT = CCamera::GetInstance()->GetRenderPos(vSelectedLT);	// renderpos로 변환


			Vec2 vTileCount = m_vGridCount;
			int iYIdx = m_iSelectedImgIdx / (int)m_vGridCount.x;
			int iXIdx = m_iSelectedImgIdx % (int)m_vGridCount.x;

			int iSelectedX = iXIdx * m_iTileSize;
			int iSelectedY = iYIdx * m_iTileSize;

			TransparentBlt(_dc
				, (int)vSelectedLT.x
				, (int)vSelectedLT.y
				, m_iTileSize, m_iTileSize
				, m_pOriginTex->GetDC()
				, iSelectedX
				, iSelectedY
				, m_iTileSize, m_iTileSize
				, RGB(255, 255, 255));
		}
	}

}

// 원본 타일셋 이미지 로드
void CScene_Tool::LoadResTileMap()
{
	wchar_t szName[256] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
	ofn.lpstrFile = szName;
	ofn.nMaxFile = sizeof(szName);
	ofn.lpstrFilter = L"ALL\0*.*\0Tile\0*.tile\0";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;

	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
	strTileFolder += L"texture\\bg_tile";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	// Modal
	if (GetOpenFileName(&ofn))
	{
		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);
		LoadTex(strRelativePath);
	}
}

void CScene_Tool::LoadTex(wstring& _strRelativePath)
{
	m_pOriginTex = CResMgr::GetInstance()->LoadTexture(L"bg_haunted", _strRelativePath, RGB(0, 0, 0));

	float fGridX = (float)m_pOriginTex->Width() / m_iTileSize;
	float fGridY = (float)m_pOriginTex->Height() / m_iTileSize;
	SetGridIdx(Vec2(fGridX, fGridY));

	// 만약 새 TileMap 생성을 이미지 로드보다 먼저 했다면 TileMap의 OriginTex가 nullptr이므로 새롭게 할당시켜줌.
	//if (m_pTileMap->GetOriginTex() == nullptr)
	//{
	//	m_pTileMap->SetOriginTex(m_pOriginTex);
	//}
}


void CScene_Tool::EnterUISet()
{
	Vec2 vResolution = CCore::GetInstance()->GetResolution();

	// 부모 패널
	CUI* pPanelUI = new CPanelUI(false);
	pPanelUI->SetPos(Vec2(vResolution.x - 200.f, 0.f));
	pPanelUI->SetScale(Vec2(200.f, 50.f));
	pPanelUI->SetName(L"Panel");
	EvCreateObject(pPanelUI, GROUP_TYPE::UI);

	// 버튼 1 (Save)
	CBtnUI* pBtnUI = new CBtnUI(false);
	pBtnUI->SetPos(Vec2(20.f, 12.5f));
	pBtnUI->SetScale(Vec2(70.f, 25.f));
	pBtnUI->SetClickedCallBack(static_cast<SCENE_MEMFUNC>(&CScene_Tool::SaveTileMap), static_cast<CScene*>(this));

	// 버튼 2 (Load)
	CBtnUI* pBtnUI2 = new CBtnUI(false);
	pBtnUI2->SetPos(Vec2(110.f, 12.5f));
	pBtnUI2->SetScale(Vec2(70.f, 25.f));
	pBtnUI2->SetClickedCallBack(static_cast<SCENE_MEMFUNC>(&CScene_Tool::LoadTileMap), static_cast<CScene*>(this));


	pPanelUI->AddChildUI(pBtnUI);
	pPanelUI->AddChildUI(pBtnUI2);


	m_pUI = pPanelUI;
}

void CScene_Tool::SaveTileMap()
{
	if (m_pTileMap != nullptr)	
		m_pTileMap->SaveOpen();
}

void CScene_Tool::LoadTileMap()
{
	// 이미 타일맵이 존재하면 삭제시키고 새로운 타일맵 할당
	if (m_pTileMap != nullptr)
	{
		EvDeleteObject(m_pTileMap);
	}

	m_pTileMap = new CTileMap();
	m_pTileMap->LoadOpen();

	AddObject(m_pTileMap, GROUP_TYPE::TILEMAP);
}

void ChangeScene(DWORD_PTR, DWORD_PTR)
{
	EvChangeScene(SCENE_TYPE::START);
}

// =======================
// Title Count Window Proc
// =======================

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK TileCountProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	switch (message)
	{
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;

	case WM_COMMAND:
		if (LOWORD(wParam) == IDOK)
		{
			UINT iXCount = GetDlgItemInt(hDlg, IDC_EDIT1, nullptr, false);
			UINT iYCount = GetDlgItemInt(hDlg, IDC_EDIT2, nullptr, false);

			CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();

			CScene_Tool* pToolScene = dynamic_cast<CScene_Tool*>(pCurScene);
			assert(pToolScene);

			// Tilemap 생성
			CTileMap* pNewTM = new CTileMap(Vec2((float)iXCount, (float)iYCount), 36, pToolScene->GetOriginTex());
			CTileMap* pCurTM = pToolScene->GetTileMap();

			// 타일맵이 없는 경우에만 새로 addobject
			if (pCurTM == nullptr)
			{
				pToolScene->AddObject(pNewTM, GROUP_TYPE::TILEMAP);
			}
			else
			{
				EvDeleteObject(pCurTM);
				pToolScene->AddObject(pNewTM, GROUP_TYPE::TILEMAP);
			}
			// 이미 TileMap이 존재한다면 새로 대체하여 setting한다
			pToolScene->SetTileMap(pNewTM);

			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}
		else if (LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}
		break;
	}
	return (INT_PTR)FALSE;
}