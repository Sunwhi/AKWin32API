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
#include "CPalleteUI.h"
#include "CPrefab.h"

CScene_Tool::CScene_Tool()
	: CScene(SCENE_TYPE::TOOL), m_pUI{ nullptr }, m_vGridCount{}, m_pTileset{ nullptr }
	, m_pTileMapObj{ nullptr }, m_pTileMapComp{ nullptr }, m_iTileSize { 36 }, m_vToolResolution{ Vec2(1920.f,1200.f) }
	, m_eCurLayer{ TILE_LAYER::WALL }, m_pPallete{ nullptr }, m_vPalleteSize{ 500.f,500.f }
	, m_eBrushSource{ BRUSH_SOURCE::END }, m_eEditType{ EDIT_TYPE::NONE }
{
}

CScene_Tool::~CScene_Tool()
{
}
void ChangeScene(DWORD_PTR, DWORD_PTR);

void CScene_Tool::Enter()
{
	CCore::GetInstance()->ChangeBackBuffSize(m_vToolResolution);
	CCore::GetInstance()->ShrinkWindow();

	EnterUISet();
	LoadStoredObj();

	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vInitLook = vResolution / 2;
	CCamera::GetInstance()->SetLookAt(vInitLook);
	CCamera::GetInstance()->SetCurLookAt(vInitLook);
}

void CScene_Tool::Exit()
{
	StoreLoadObj();
	DeleteObjSceneChange();
	CCollisionMgr::GetInstance()->Reset();

	CCore::GetInstance()->ExpandWindow();
}


void CScene_Tool::update()
{
	// Tool Scene내 Object들 update  
	CScene::update_objects();

	CScene::update_ui();

	// 카메라 이동, edit type 등등 키 관련 update
	update_key();

	// Palette에서 클릭된 타일이 있는지 검사. 있으면 Brush에 세팅
	if (m_pTileset != nullptr)
	{
		update_pallete();
	}

	if (m_pTileMapObj != nullptr)
	{
		// Tilemap 건드리는 update
		update_tilemap();
	}
	
	if (KEY_TAP(KEY::G))
	{
		ResizeTileMap(Vec2(61, 39));
	}
}

void CScene_Tool::update_key()
{
	// 카메라 이동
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

	// Tileset 로드
	if (KEY_TAP(KEY::CTRL))
	{
		LoadResTileSet();
	}

	// Layer 선택
	if (KEY_TAP(KEY::ONE))
	{
		m_eCurLayer = TILE_LAYER::WALL;
	}
	if (KEY_TAP(KEY::TWO))
	{
		m_eCurLayer = TILE_LAYER::FOREGROUND;
	}

	// Edit Type 설정
	if (KEY_TAP(KEY::Z))
	{
		m_eEditType = EDIT_TYPE::DRAW;
	}
	else if (KEY_TAP(KEY::X))
	{
		m_tBrush = {};
		m_eEditType = EDIT_TYPE::ERASE;
	}
	else if (KEY_TAP(KEY::C))
	{
		m_tBrush = {};
		m_eEditType = EDIT_TYPE::SOLID;
	}
	else if (KEY_TAP(KEY::RBTN))
	{
		m_eEditType = EDIT_TYPE::SPOID;
	}
}

void CScene_Tool::update_pallete()
{
	if (KEY_TAP(KEY::RBTN))
	{
		int iClickedIdx = m_pPallete->GetClickedIdx();
		if (iClickedIdx != -1)
		{
			tTile tTile;
			tTile.iImgIdx = iClickedIdx;
			tTile.bSolid = false;
			SetBrush(tTile, BRUSH_SOURCE::PALLETE);
		}
	}
}

void CScene_Tool::update_tilemap()
{
	// 마우스 현재 위치
	Vec2 vMousePos = MOUSE_POS;
	vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);

	Vec2 vTMGridCount = m_pTileMapComp->GetGridCount();
	int iTileSize = m_pTileMapComp->GetTileSize();

	// UI Palette랑 마우스가 겹치지 않을때.
	if(!m_pPallete->IsMouseOn())
	{
		// 타일 맵 안에 마우스가 있을 때에만 상호작용
		if (vMousePos.x > m_pTileMapObj->GetPos().x &&
			vMousePos.y > m_pTileMapObj->GetPos().y &&
			vMousePos.x < m_pTileMapObj->GetPos().x + m_iTileSize * vTMGridCount.x &&
			vMousePos.y < m_pTileMapObj->GetPos().y + m_iTileSize * vTMGridCount.y)
		{
			int iXGridIdx = (int)vMousePos.x / iTileSize;
			int iYGridIdx = (int)vMousePos.y / iTileSize;

			// 타일맵 내 선택 타일 인덱스
			int iTMIdx = iYGridIdx * (int)vTMGridCount.x + iXGridIdx;

			if (KEY_HOLD(KEY::LBTN))
			{
				// spoid 상태에서 좌클릭으로 바로 그릴 수 있게
				if (m_eEditType == EDIT_TYPE::DRAW || m_eEditType == EDIT_TYPE::SPOID)
				{
					m_pTileMapComp->SetTileInfo(m_eCurLayer, iTMIdx, m_tBrush.iImgIdx, m_tBrush.bSolid);
				}
				else if (m_eEditType == EDIT_TYPE::ERASE)
				{
					m_pTileMapComp->SetTileInfo(m_eCurLayer, iTMIdx, -1, false);
				}
				else if (m_eEditType == EDIT_TYPE::SOLID)
				{
					tTile tile = m_pTileMapComp->GetTileInfo(m_eCurLayer, iTMIdx);
					m_pTileMapComp->SetTileSolid(m_eCurLayer, iTMIdx, true);
				}
			}
			else if (KEY_TAP(KEY::RBTN))
			{
				tTile tile = {};
				tile = m_pTileMapComp->GetTileInfo(m_eCurLayer, iTMIdx);
				m_tBrush = tile;
				SetBrush(tile, BRUSH_SOURCE::TILEMAP);
			}
		}
	}
}


void CScene_Tool::render(HDC _dc)
{
	//CScene::render(_dc); ui하고 object하고 나눠서 render해야함. grid 겹침 문제때문에
	CScene::render_objects(_dc);

	// tilemap의 격자는 tool scene에서 그린다. -> 다른 씬에서는 안 그려지게
	// 타일위에 그려지기 위해 TileMap의 render 아래에서 실행.
	if (m_pTileMapObj != nullptr)
	{
		render_tilemap_grid(_dc);
	}

	CScene::render_ui(_dc);

	render_selected_tile(_dc);
}

// Tilemap의 grid 그리기
void CScene_Tool::render_tilemap_grid(HDC _dc)
{
	CSelectGDI gdi2 = CSelectGDI(_dc, BRUSH_TYPE::HOLLOW);

	float fLeft = 0.f;
	float fTop = 0.f;
	float fRight = 0.f;
	float fBottom = 0.f;

	Vec2 vCurLook = CCamera::GetInstance()->GetCurLookAt();
	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	float fLeftBound = vCurLook.x - vResolution.x / 2;
	float fTopBound = vCurLook.y - vResolution.y / 2;
	float fRightBound = vCurLook.x + vResolution.x / 2;
	float fBottomBound = vCurLook.y + vResolution.y / 2;

	int iXGridCount = (int)m_pTileMapComp->GetGridCount().x;
	int iYGridCount = (int)m_pTileMapComp->GetGridCount().y;

	vector<tTile>* vecTile = m_pTileMapComp->GetTMVecTile();
	for (int i = 0; i < iYGridCount; i++)
	{
		for (int j = 0; j < iXGridCount; j++)
		{
			int iCurTileIdx = i * (int)iXGridCount + j;

			PEN_TYPE ePen;
			if (vecTile[1].empty())
			{
				ePen = PEN_TYPE::SOFTRED;
			}
			else
			{
				// 현재 GRID의 타일이 solid하다면 초록색 격자로 렌더링
				ePen = vecTile[1][iCurTileIdx].bSolid ? PEN_TYPE::SOFTGREEN : PEN_TYPE::SOFTRED;
			}

			CSelectGDI gdi = CSelectGDI(_dc, ePen);


			// Rectangle 그리기 
			fLeft = (float)j * m_iTileSize;
			fTop = (float)i * m_iTileSize;
			fRight = (float)(j + 1) * m_iTileSize;
			fBottom = (float)(i + 1) * m_iTileSize;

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

// 붓에 선택된 타일이 그려지는 과정
void CScene_Tool::render_selected_tile(HDC _dc)
{
	if (m_tBrush.iImgIdx != -1)
	{
		Vec2 vMousePos = MOUSE_POS;

		if (m_eBrushSource == BRUSH_SOURCE::PALLETE)
		{
			int iTileSize = m_pPallete->GetTileSize();
			int iXGridCount = m_pTileset->GetWidth() / iTileSize;
			int iYGridCount = m_pTileset->GetHeight() / iTileSize;

			int iClickedIdx = m_tBrush.iImgIdx;

			int iXClickedIdx = iClickedIdx % iXGridCount;
			int iYClickedIdx = iClickedIdx / iXGridCount;

			Vec2 vSelectedLT = Vec2((float)iXClickedIdx * iTileSize, (float)iYClickedIdx * iTileSize);

			static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

			AlphaBlend(_dc
				, (int)vMousePos.x - iTileSize / 2
				, (int)vMousePos.y - iTileSize / 2
				, iTileSize, iTileSize
				, m_pTileset->GetDC()
				, (int)vSelectedLT.x
				, (int)vSelectedLT.y
				, iTileSize, iTileSize
				, bf);
		}
		else if (m_eBrushSource == BRUSH_SOURCE::TILEMAP)
		{
			int iTileSize = m_pTileMapComp->GetTileSize();
			int iXGridCount = m_pTileset->GetWidth() / iTileSize;
			int iYGridCount = m_pTileset->GetHeight() / iTileSize;

			int iClickedIdx = m_tBrush.iImgIdx;

			int iXClickedIdx = iClickedIdx % iXGridCount;
			int iYClickedIdx = iClickedIdx / iXGridCount;

			Vec2 vSelectedLT = Vec2((float)iXClickedIdx * iTileSize, (float)iYClickedIdx * iTileSize);

			static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

			AlphaBlend(_dc
				, (int)vMousePos.x - iTileSize / 2
				, (int)vMousePos.y - iTileSize / 2
				, iTileSize, iTileSize
				, m_pTileset->GetDC()
				, (int)vSelectedLT.x
				, (int)vSelectedLT.y
				, iTileSize, iTileSize
				, bf);
		}
	}
}



// 원본 타일셋 이미지 로드
void CScene_Tool::LoadResTileSet()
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
	wstring strMiddlePath = L"texture\\bg_tile";
	strTileFolder += strMiddlePath;

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	// Modal
	if (GetOpenFileName(&ofn))
	{
		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);

		// 경로에서 tile texture마다 다른 key name 뽑아내기
		wstring& str = strRelativePath;
		int size = (int)strMiddlePath.size();
		int startIdx = size + 1; // \\ 포함

		wstring strKeyName; 
		while (str[startIdx] != L'.')
		{
			strKeyName.push_back(str[startIdx]);
			startIdx++;
		}

		LoadTex(strKeyName, strRelativePath);
	}
}

void CScene_Tool::LoadTex(const wstring& _strKey, wstring& _strRelativePath)
{
	// Tileset에 할당
	m_pTileset = CResMgr::GetInstance()->LoadTexture(_strKey, _strRelativePath, RGB(255, 255, 255));
	// Pallete에 할당
	m_pPallete->SetTexture(m_pTileset);

	float fGridX = (float)m_pTileset->GetWidth() / m_iTileSize;
	float fGridY = (float)m_pTileset->GetHeight() / m_iTileSize;
	SetGridIdx(Vec2(fGridX, fGridY));


	// 만약 새 TileMap 생성을 이미지 로드보다 먼저 했다면 TileMap의 OriginTex가 nullptr이므로 새롭게 할당시켜줌.
	if (m_pTileMapObj != nullptr && m_pTileMapComp->GetOriginTex() == nullptr)
	{
		m_pTileMapComp->SetOriginTex(m_pTileset);
	}
}



void CScene_Tool::EnterUISet()
{
	Vec2 vResolution = CCore::GetInstance()->GetResolution();

	// 부모 패널
	CUI* pPanelUI = new CPanelUI(false);
	pPanelUI->SetPos(Vec2(vResolution.x - 200.f, 0.f));
	pPanelUI->SetScale(Vec2(200.f, 50.f));
	EvCreateUI(pPanelUI);

	// 버튼 1 (Save)
	CBtnUI* pBtnUI = new CBtnUI(false);
	pBtnUI->SetPos(Vec2(20.f, 12.5f));
	pBtnUI->SetScale(Vec2(70.f, 25.f));
	pBtnUI->SetClickedCallBack(static_cast<SCENE_MEMFUNC>(&CScene_Tool::SaveFileExOpen), static_cast<CScene*>(this));

	// 버튼 2 (Load)
	CBtnUI* pBtnUI2 = new CBtnUI(false);
	pBtnUI2->SetPos(Vec2(110.f, 12.5f));
	pBtnUI2->SetScale(Vec2(70.f, 25.f));
	pBtnUI2->SetClickedCallBack(static_cast<SCENE_MEMFUNC>(&CScene_Tool::LoadFileExOpen), static_cast<CScene*>(this));


	pPanelUI->AddChildUI(pBtnUI);
	pPanelUI->AddChildUI(pBtnUI2);


	CPalleteUI* pPallete = new CPalleteUI(false);
	pPallete->SetPos(Vec2(0.f, vResolution.y - m_vPalleteSize.y));
	pPallete->SetScale(m_vPalleteSize);

	EvCreateUI(pPallete);

	m_pUI = pPanelUI;
	m_pPallete = pPallete;
}



//////////////////////////////////////////////////////////
// SAVE & LOAD Scene
//////////////////////////////////////////////////////////

// 파일탐색기 오픈
void CScene_Tool::SaveFileExOpen()
{
	wchar_t szName[256] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
	ofn.lpstrFile = szName;
	ofn.nMaxFile = 256;//sizeof(szName);
	ofn.lpstrFilter = L"All Files\0*.*\0Scene Files\0*.scene\0\0";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;

	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
	strTileFolder += L"scene";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_OVERWRITEPROMPT;


	// Modal
	if (GetSaveFileName(&ofn))
	{
		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);

		SaveSceneData(strRelativePath);
	}
}

/*void CScene_Tool::SaveScene(wstring _strRelativePath)
{
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strRelativePath.c_str(), L"wb");

	// Scene내 Object들 돌면서 저장
	vector<CObject*>* arrObj;
	arrObj = GetObjArray();
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vecObj = arrObj[i];
		for (size_t j = 0; j < vecObj.size(); j++)
		{
			vecObj[j]->SaveData(pFile);
		}
	}

	fclose(pFile);
}*/


void CScene_Tool::LoadFileExOpen()
{
	wchar_t szName[256] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
	ofn.lpstrFile = szName;
	ofn.nMaxFile = 256;//sizeof(szName);
	ofn.lpstrFilter = L"All Files\0*.*\0Scene Files\0*.scene\0\0";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;

	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
	strTileFolder += L"scene";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_FILEMUSTEXIST;

	// Modal
	if (GetOpenFileName(&ofn))
	{
		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);
		LoadSceneData(strRelativePath);
	}
}

/*void CScene_Tool::LoadScene(wstring _strRelativePath)
{
	//// 이미 타일맵이 존재하면 삭제시키고 새로운 타일맵 할당
	//if (m_pTileMap != nullptr)
	//{
	//	EvDeleteObject(m_pTileMap);
	//}

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strRelativePath.c_str(), L"rb");

	// Scene내 Object들 돌면서 저장
	vector<CObject*>* arrObj;
	arrObj = GetObjArray();
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vecObj = arrObj[i];
		for (size_t j = 0; j < vecObj.size(); j++)
		{
			vecObj[j]->LoadData(pFile);
		}
	}


	fclose(pFile);
}*/


void CScene_Tool::LoadPrefabExOpen()
{
	wchar_t szName[256] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
	ofn.lpstrFile = szName;
	ofn.nMaxFile = 256;//sizeof(szName);
	ofn.lpstrFilter = L"All Files\0*.*\0pref Files\0*.pref\0\0";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;

	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
	strTileFolder += L"prefab";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_FILEMUSTEXIST;

	// Modal
	if (GetOpenFileName(&ofn))
	{
		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);
		LoadPrefab(strRelativePath);
	}
}

void CScene_Tool::LoadPrefab(wstring _strRelativePath)
{
	// 저장할 prefabkey를 파일 이름으로 가져온다.
	wstring strPrefabKey = CPathMgr::GetInstance()->GetFileName(_strRelativePath);

	CPrefab* prefab = CResMgr::GetInstance()->LoadPrefab(strPrefabKey);

	if (prefab == nullptr) return;

	prefab->Load(_strRelativePath);

	CObject* pPrefabObj = prefab->Instantiate();
	
	// Object에 Prefab으로부터 만들어진걸 알리는 flag 설정
	pPrefabObj->SetPrefabKey(strPrefabKey);

	AddObject(pPrefabObj, pPrefabObj->GetGroup());
}



// 현재 tilemap의 크기를 늘린다. 지금 X축만 구현되어있음
void CScene_Tool::ResizeTileMap(Vec2 _vResize)
{
	vector<tTile>* vecTM = m_pTileMapComp->GetTMVecTile();

	// 새로 늘린 tilemap을 담을 새로운 tilemap
	vector<tTile>  vecNewTM0;
	vector<tTile>  vecNewTM1;
	vecNewTM0.resize((size_t)_vResize.x * (size_t)_vResize.y);
	vecNewTM1.resize((size_t)_vResize.x * (size_t)_vResize.y);

	// layer 0,1
	for (int layer = 0; layer < 2; layer++)
	{
		// tilemap크기
		// 원본 tilemap을 순회하면서, 각 자리에 맞는 새로운 사이즈 tilemap index들을 새로 계산하고, 각 위치에 tTile을 복사한다.
		// 원본 tilemap크기만큼만 순회하고 복사함.
		for (size_t iOrgIdx = 0; iOrgIdx < vecTM[0].size(); iOrgIdx++)
		{
			int iXDiff = (int)_vResize.x - (int)m_pTileMapComp->GetGridCount().x;
			int iCurRow = (int)iOrgIdx / (int)m_pTileMapComp->GetGridCount().x;	// 0부터 시작
			int iNewIdx = (int)iOrgIdx + (iXDiff * (iCurRow));

			if (layer == 0)
			{
				vecNewTM0[iNewIdx] = vecTM[0][iOrgIdx];
			}
			else // layer == 1
			{
				vecNewTM1[iNewIdx] = vecTM[1][iOrgIdx];
			}
		}
	}

	m_pTileMapComp->SetGridCount(_vResize);
	vecTM[0] = vecNewTM0;
	vecTM[1] = vecNewTM1;
}


void ChangeScene(DWORD_PTR, DWORD_PTR)
{
	EvChangeScene(SCENE_TYPE::START);
}




// =======================
// Title Count Window Proc
// =======================

// nxn 타일 생성!!!!!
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

			// ===================
			// Tilemap 생성
			// ===================
			CObject* pTileMapObj = new CObject();
			// TileSet Texture 없으면?
			CTileMap* pTileMapComp = new CTileMap(Vec2((float)iXCount, (float)iYCount), 36, pToolScene->GetTileSetTex());
			pTileMapObj->AddComponent(pTileMapComp);

			CObject* pCurTM = pToolScene->GetTileMapObj();


			// 타일맵이 없는 경우에만 새로 addobject
			if (pCurTM == nullptr)
			{
				pToolScene->AddObject(pTileMapObj, GROUP_TYPE::TILEMAP);
			}
			else
			{
				EvDeleteObject(pCurTM);
				pToolScene->AddObject(pTileMapObj, GROUP_TYPE::TILEMAP);
			}
			// 이미 TileMap이 존재한다면 새로 대체하여 setting한다
			pToolScene->SetTileMapObj(pTileMapObj);
			pToolScene->SetTileMapComp(pTileMapComp);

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