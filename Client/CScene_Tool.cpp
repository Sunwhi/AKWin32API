#include "pch.h"
#include "CScene_Tool.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CObject.h"
#include "CCollisionMgr.h"
#include "CTile.h"
#include "CCore.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "resource.h"
#include "CTimeMgr.h"
#include "CUI.h"

CScene_Tool::CScene_Tool()
{
}

CScene_Tool::~CScene_Tool()
{
}

void CScene_Tool::Enter()
{
	CreateTile(5, 5, 5);

	CUI* pParentUI = new CUI(false);
	pParentUI->SetPos(Vec2(960.f, 0.f));
	pParentUI->SetScale(Vec2(320.f, 500.f));
	EvCreateObject(pParentUI, GROUP_TYPE::UI);

	CUI* pChildUI = new CUI(false);
	pChildUI->SetPos(Vec2(0.f, 0.f));
	pChildUI->SetScale(Vec2(100.f, 50.f));

	CUI* pBabyUI = new CUI(false);
	pBabyUI->SetPos(Vec2(0.f, 0.f));
	pBabyUI->SetScale(Vec2(50.f, 30.f));

	pParentUI->AddChildUI(pChildUI);
	pChildUI->AddChildUI(pBabyUI);

	CUI* pChild2UI = new CUI(false);
	pChild2UI->SetPos(Vec2(200.f, 200.f));
	pChild2UI->SetScale(Vec2(100.f, 50.f));

	CUI* pBaby2UI = new CUI(false);
	pBaby2UI->SetPos(Vec2(20.f, 20.f));
	pBaby2UI->SetScale(Vec2(50.f, 30.f));

	pParentUI->AddChildUI(pChild2UI);
	pChild2UI->AddChildUI(pBaby2UI);


	LoadStoredObj();

	// 충돌 지정
	// Player그룹과 Monster그룹 간의 충돌체크
	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MONSTER);
	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::P_MISSILE, GROUP_TYPE::MONSTER);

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
	if (KEY_HOLD(KEY::LEFT))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x -= 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::UP))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y -= 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::RIGHT))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.x += 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}
	if (KEY_HOLD(KEY::DOWN))
	{
		Vec2 vLookAt = CCamera::GetInstance()->GetLookAt();
		vLookAt.y += 300.f * fDT;
		CCamera::GetInstance()->SetLookAt(vLookAt);
	}

	SetTileIdx();
}

void CScene_Tool::SetTileIdx()
{
	if (KEY_TAP(KEY::LBTN))
	{
		Vec2 vMousePos = MOUSE_POS;
		vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);

		int iXCol = (int)vMousePos.x / TILE_SIZE;
		int iYRow = (int)vMousePos.y / TILE_SIZE;

		int iXCount = (int)GetTileCount().x;
		int iYCount = (int)GetTileCount().y;

		const vector<CObject*>& vecTileObj = GetGroupObject(GROUP_TYPE::TILE);
		int iTileIdx = iYRow * iXCount + iXCol;

		if (vMousePos.x > iXCount * TILE_SIZE || vMousePos.y > iYCount * TILE_SIZE
			|| vMousePos.x < 0.f || vMousePos.y < 0.f)
			return;

		static_cast<CTile*>(vecTileObj[iTileIdx])->PlusTileIdx();
	}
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

			pToolScene->DeleteGroup(GROUP_TYPE::TILE);
			pToolScene->CreateTile(iXCount, iYCount, 5);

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