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

CScene_Tool::CScene_Tool()
	: m_pUI{ nullptr }, m_vGrid{}, m_pTex{nullptr}
{
}

CScene_Tool::~CScene_Tool()
{
}
void ChangeScene(DWORD_PTR, DWORD_PTR);

void CScene_Tool::Enter()
{
	CCore::GetInstance()->DockMenu();

	//CreateTile(5, 5, 5);

	/*CUI* pPanelUI = new CPanelUI(false);
	pPanelUI->SetPos(Vec2(960.f, 0.f));
	pPanelUI->SetScale(Vec2(320.f, 300.f));
	pPanelUI->SetName(L"Panel");
	EvCreateObject(pPanelUI, GROUP_TYPE::UI);

	CBtnUI* pBtnUI = new CBtnUI(false);
	pBtnUI->SetPos(Vec2(0.f, 0.f));
	pBtnUI->SetScale(Vec2(100.f, 50.f));
	pBtnUI->SetClickedCallBack(ChangeScene, 0, 0);

	CBtnUI* pBabyBtn = new CBtnUI(false);
	pBabyBtn->SetPos(Vec2(0.f, 0.f));
	pBabyBtn->SetScale(Vec2(50.f, 30.f));
	pBabyBtn->SetClickedCallBack((SCENE_MEMFUNC)&CScene_Tool::SaveTileData, this);

	pPanelUI->AddChildUI(pBtnUI);
	pBtnUI->AddChildUI(pBabyBtn);*/

	/*CUI* pPanelUI2 = (CUI*)pPanelUI->CloneObj();
	pPanelUI2->SetPos(pPanelUI->GetPos() - Vec2(100.f, -50.f));
	EvCreateObject(pPanelUI2, GROUP_TYPE::UI);

	m_pUI = pPanelUI2;*/

	LoadStoredObj();


	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vInitLook = vResolution / 2;
	CCamera::GetInstance()->SetLookAt(vInitLook);
	CCamera::GetInstance()->SetCurLookAt(vInitLook);
	CCamera::GetInstance()->SetPrevLookAt(vInitLook);
}

void CScene_Tool::Exit()
{
	StoreLoadObj();
	DeleteObjSceneChange();
	CCollisionMgr::GetInstance()->Reset();

	CCore::GetInstance()->DivideMenu();
}

void CScene_Tool::render(HDC _dc)
{
	CScene::render(_dc);

	CSelectGDI gdi = CSelectGDI(_dc, PEN_TYPE::RED);
	CSelectGDI gdi2 = CSelectGDI(_dc, BRUSH_TYPE::HOLLOW);


	float fLeft = 0.f;
	float fTop = 0.f;
	float fRight = 0.f;
	float fBottom = 0.f;


	for (int i = 0; i < m_vGrid.y; i++)
	{
		for (int j = 0; j < m_vGrid.x; j++)
		{
			fLeft = (float)j * 32;
			fTop = (float)i * 32;
			fRight = (float)(j + 1) * 32;
			fBottom = (float)(i + 1) * 32;
			Vec2 vLeftTop = CCamera::GetInstance()->GetRenderPos(Vec2(fLeft, fTop));
			Vec2 vRightBottom = CCamera::GetInstance()->GetRenderPos(Vec2(fRight, fBottom));

			Rectangle(_dc, (int)vLeftTop.x, (int)vLeftTop.y, (int)vRightBottom.x, (int)vRightBottom.y);
		}
	}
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
		vLookAt.x -= 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::W))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y -= 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::D))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x += 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::S))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y += 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}

	if (KEY_TAP(KEY::Q))
	{
		CUIMgr::GetInstance()->SetFocusedParent(m_pUI);
	}

	if (KEY_TAP(KEY::CTRL))
	{
		LoadTileTex();
	}
}

void CScene_Tool::LoadTileTex()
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

}

//void CScene_Tool::SetTileIdx()
//{
//	if (KEY_TAP(KEY::LBTN))
//	{
//		Vec2 vMousePos = MOUSE_POS;
//		vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);
//
//		int iXCol = (int)vMousePos.x / TILE_SIZE;
//		int iYRow = (int)vMousePos.y / TILE_SIZE;
//
//		int iXCount = (int)GetTileCount().x;
//		int iYCount = (int)GetTileCount().y;
//
//		const vector<CObject*>& vecTileObj = GetGroupObject(GROUP_TYPE::TILE);
//		int iTileIdx = iYRow * iXCount + iXCol;
//
//		if (vMousePos.x > iXCount * TILE_SIZE || vMousePos.y > iYCount * TILE_SIZE
//			|| vMousePos.x < 0.f || vMousePos.y < 0.f)
//			return;
//
//		static_cast<CTile*>(vecTileObj[iTileIdx])->PlusTileIdx();
//	}
//}
//
//void CScene_Tool::SaveTileData()
//{
//	wchar_t szName[256] = {};
//
//	OPENFILENAME ofn = {};
//
//	ofn.lStructSize = sizeof(OPENFILENAME);
//	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
//	ofn.lpstrFile = szName;
//	ofn.nMaxFile = sizeof(szName);
//	ofn.lpstrFilter = L"ALL\0*.*\0Tile\0*.tile\0";
//	ofn.nFilterIndex = 0;
//	ofn.lpstrFileTitle = nullptr;
//	ofn.nMaxFileTitle = 0;
//
//	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
//	strTileFolder += L"tile";
//
//	ofn.lpstrInitialDir = strTileFolder.c_str();
//	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
//
//	// Modal
//	if (GetSaveFileName(&ofn))
//	{
//		SaveTile(szName);
//	}
//}
//
//void CScene_Tool::SaveTile(const wstring& _strFilePath)
//{
//	// 커널 오브젝트
//	FILE* pFile = nullptr;
//
//	_wfopen_s(&pFile, _strFilePath.c_str(), L"wb");
//	assert(pFile);
//
//	// 데이터 저장
//	Vec2 vTileCount = GetTileCount();
//	UINT iXCount = (UINT)vTileCount.x;
//	UINT iYCount = (UINT)vTileCount.y;
//	
//	// 타일의 가로 세로 개수 저장
//	fwrite(&iXCount, sizeof(UINT), 1, pFile);
//	fwrite(&iYCount, sizeof(UINT), 1, pFile);
//
//	// 타일들의 데이터를 각자 개별로 저장함
//	const vector<CObject*>& vecTile = GetGroupObject(GROUP_TYPE::TILE);
//	for (size_t i = 0; i < vecTile.size(); i++)
//	{
//		((CTile*)vecTile[i])->SaveTile(pFile);
//	}
//
//	fclose(pFile);
//}
//
//void CScene_Tool::LoadTileData()
//{
//	wchar_t szName[256] = {};
//
//	OPENFILENAME ofn = {};
//
//	ofn.lStructSize = sizeof(OPENFILENAME);
//	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
//	ofn.lpstrFile = szName;
//	ofn.nMaxFile = sizeof(szName);
//	ofn.lpstrFilter = L"ALL\0*.*\0Tile\0*.tile\0";
//	ofn.nFilterIndex = 0;
//	ofn.lpstrFileTitle = nullptr;
//	ofn.nMaxFileTitle = 0;
//
//	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
//	strTileFolder += L"tile";
//
//	ofn.lpstrInitialDir = strTileFolder.c_str();
//	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
//
//	// Modal
//	if (GetOpenFileName(&ofn))
//	{
//		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);
//		//LoadTile(strRelativePath);
//	}
//}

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

			//pToolScene->DeleteGroup(GROUP_TYPE::TILE); -> CreateTile로 옮김.
			pToolScene->SetGridIdx(Vec2((float)iXCount, (float)iYCount)); 
			//pToolScene->CreateTile(iXCount, iYCount, 5);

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