#include "pch.h"
#include "CTileMap.h"
#include "CSelectGDI.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CCore.h"
#include "CPathMgr.h"
#include "CKeyMgr.h"

CTileMap::CTileMap()
	: m_pOriginTex{}, m_vGridCount{}, m_iTileSize{}, m_vecTile{}, 
	m_iSelectedTileIdx{ -1 }, m_bIsDragging{ false }, m_eEditType{ EDIT_TYPE::NONE }
{
}

CTileMap::CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex)
	: m_pOriginTex{ _pTex }, m_vGridCount{ _vGrid }, m_iTileSize{ _iPixelSize }, m_vecTile{}, 
	m_iSelectedTileIdx{ -1 }, m_bIsDragging{ false }, m_eEditType{ EDIT_TYPE::NONE }
{
	m_vecTile.resize((size_t)m_vGridCount.x * (size_t)m_vGridCount.y);	// 필요한 tile index만큼 미리 할당
}

CTileMap::~CTileMap()
{
}



//void CTileMap::update()
//{
//	if (KEY_HOLD(KEY::Z))
//	{
//		m_eEditType = EDIT_TYPE::SWAP;
//	}
//	else if (KEY_HOLD(KEY::X))
//	{
//		m_eEditType = EDIT_TYPE::ERASE;
//	}
//	else if (KEY_HOLD(KEY::C))
//	{
//		m_eEditType = EDIT_TYPE::COPY;
//	}
//	else if (KEY_HOLD(KEY::V))
//	{
//		m_eEditType = EDIT_TYPE::SOLID;
//	}
//	else
//	{
//		m_eEditType = EDIT_TYPE::NONE;
//	}
//
//	// 마우스 현재 위치
//	Vec2 vMousePos = MOUSE_POS;
//	vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);
//
//	// 타일맵 밖에서는 마우스와의 어떤 상호작용도 x
//	if (vMousePos.x < GetPos().x || vMousePos.y < GetPos().y ||
//		vMousePos.x > GetPos().x + m_iTileSize * m_vGridCount.x || vMousePos.y > GetPos().y + m_iTileSize * m_vGridCount.y)
//	{
//		return;
//	}
//
//	// 타일맵 클릭 -> 좌표 구해서 몇번째 idx인지 확인 -> 타일 잘라서 이동 -> 붙여넣는 곳에 타일 정보 입력
//	// Tilemap 내에 타일 드래그 이동 구현
//	if (KEY_TAP(KEY::LBTN))
//	{
//		// CTileMap의 시작위치. LeftTop
//		Vec2 vStartPos = GetPos();
//
//		// 마우스의 x,y 격자 인덱스
//		int iXGridIdx = (int)vMousePos.x / m_iTileSize;
//		int iYGridIdx = (int)vMousePos.y / m_iTileSize;
//
//		// 선택한 타일의 인덱스 계산
//		m_iSelectedTileIdx = iYGridIdx * (int)m_vGridCount.x + iXGridIdx;
//
//	}
//
//	if (KEY_HOLD(KEY::LBTN))
//	{
//		int iTileIdxEnd = (int)m_vGridCount.x * (int)m_vGridCount.y;
//		// 만약 선택된 타일 idx가 grid안이고 LBTN을 hold 중이라면 drag!!!!!
//		if(0 <= m_iSelectedTileIdx && m_iSelectedTileIdx < iTileIdxEnd)
//			m_bIsDragging = true;
//	}
//
//	if (KEY_AWAY(KEY::LBTN))
//	{
//		if (m_iSelectedTileIdx < 0) return;
//
//
//		int iXGridIdx = (int)vMousePos.x / m_iTileSize;
//		int iYGridIdx = (int)vMousePos.y / m_iTileSize;
//		int iCurTileIdx = iYGridIdx * (int)m_vGridCount.x + iXGridIdx;
//
//		int iTileIdxEnd = (int)m_vGridCount.x * (int)m_vGridCount.y;
//
//		// tilemap 안에서 왼쪽 클릭을 떼면 
//		if(0 <= iCurTileIdx && iCurTileIdx < iTileIdxEnd)
//		{
//			tTile dragTile = m_vecTile[m_iSelectedTileIdx];	// 처음 누른 타일. 드래그하는 타일
//			tTile curTile = m_vecTile[iCurTileIdx];			// 누른 상태로 마우스 커서가 올라가 있는 타일
//			tTile nullTile = {};							// erase 전용
//
//			switch (m_eEditType)
//			{
//				// 타일을 서로 바꾼다
//				case EDIT_TYPE::SWAP:
//				{
//					tTile temp = dragTile;
//
//					m_vecTile[m_iSelectedTileIdx] = curTile;
//					m_vecTile[iCurTileIdx] = temp;
//				}
//				break;	
//
//				// 타일을 지운다
//				case EDIT_TYPE::ERASE:
//				{
//					m_vecTile[m_iSelectedTileIdx] = nullTile;
//				}
//				break;
//
//				// 타일을 복사한다.
//				case EDIT_TYPE::COPY:
//				{
//					m_vecTile[iCurTileIdx] = dragTile;
//				}
//				break;
//
//				// tile을 solid상태로 만든다.
//				case EDIT_TYPE::SOLID:
//				{
//					dragTile.bSolid = true;
//					m_vecTile[m_iSelectedTileIdx] = dragTile;
//				}
//				break;
//			}
//
//		}
//
//		m_iSelectedTileIdx = -1;
//		m_bIsDragging = false;
//	}
//}




void CTileMap::render(HDC _dc)
{
	// 원본 tilemap texture가 있을 때
	if(m_pOriginTex != nullptr)	render_tile(_dc);
	// drag중일 때, 선택된 타일이 있을때(iImgIdx가 0이 아닐때)
	if (m_pOriginTex != nullptr && m_bIsDragging && m_vecTile[m_iSelectedTileIdx].iImgIdx != 0) render_selected_tile(_dc);
}

void CTileMap::render_grid(HDC _dc)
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

	for (int i = 0; i < m_vGridCount.y; i++)
	{
		for (int j = 0; j < m_vGridCount.x; j++)
		{
			// 현재 GRID의 타일이 solid하다면 초록색 격자로 렌더링
			int iCurTileIdx = i * (int)m_vGridCount.x + j;

			PEN_TYPE ePen;
			ePen = m_vecTile[iCurTileIdx].bSolid ? PEN_TYPE::SOFTGREEN : PEN_TYPE::SOFTRED;
			
			CSelectGDI gdi = CSelectGDI(_dc, ePen);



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

// origin tex에서 i번째 index의 타일을 가져와 tilemap에 붙인다.
void CTileMap::render_tile(HDC _dc)
{
	Vec2 vCurLook = CCamera::GetInstance()->GetCurLookAt();
	Vec2 vResolution = CCore::GetInstance()->GetResolution();

	float fLeftBound = vCurLook.x - vResolution.x / 2;
	float fTopBound = vCurLook.y - vResolution.y / 2;
	float fRightBound = vCurLook.x + vResolution.x / 2;
	float fBottomBound = vCurLook.y + vResolution.y / 2;

	for (int i = 0; i < m_vGridCount.y; i++)
	{
		for (int j = 0; j < m_vGridCount.x; j++)
		{
			// TM에 붙일 위치
			int iDestLeft = j * m_iTileSize;
			int iDestTop = i * m_iTileSize;
			int iDestRight = (j + 1) * m_iTileSize;
			int iDestBottom = (i + 1) * m_iTileSize;

			// 카메라 범위 밖이면 렌더링x / 최적화
			if (!(iDestRight < fLeftBound || iDestBottom < fTopBound
				|| iDestLeft > fRightBound || iDestTop > fBottomBound))
			{
				Vec2 vDestLT = Vec2((float)iDestLeft, (float)iDestTop);
				vDestLT = CCamera::GetInstance()->GetRenderPos(vDestLT);

				// TM의 몇 번째 index
				int iTMIdx = i * (int)m_vGridCount.x + j;

				tTile curTile = m_vecTile[iTMIdx];

				// Origin Texture에서 몇번째 XY 위치에 있는지 역계산
				int iOriginGridCountX = (int)m_pOriginTex->GetWidth() / m_iTileSize;
				int iOriginGridCountY = (int)m_pOriginTex->GetHeight() / m_iTileSize;
				int iOriginY = curTile.iImgIdx / iOriginGridCountX;
				int iOriginX = curTile.iImgIdx % iOriginGridCountX;

				// 0번째 이미지가 체크무늬라 그거 기본으로 안 깔리게 -1로 기본화
				if (iOriginX == 0) iOriginX = -1;
				if (iOriginY == 0) iOriginY = -1;

				//static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

				TransparentBlt(_dc
					, (int)vDestLT.x, (int)vDestLT.y
					, m_iTileSize, m_iTileSize
					, m_pOriginTex->GetDC()
					, iOriginX * m_iTileSize, iOriginY * m_iTileSize
					, m_iTileSize, m_iTileSize
					, RGB(255, 255, 255));

				/*if (curTile.eRenderType == RENDER_TYPE::NORMAL)
				{
					TransparentBlt(_dc
						, (int)vDestLT.x, (int)vDestLT.y
						, m_iTileSize, m_iTileSize
						, m_pOriginTex->GetDC()
						, iOriginX * m_iTileSize, iOriginY * m_iTileSize
						, m_iTileSize, m_iTileSize
						, RGB(255, 255, 255));
				}
				else if (curTile.eRenderType == RENDER_TYPE::ALPHA)
				{
					AlphaBlend(_dc
						, (int)vDestLT.x, (int)vDestLT.y
						, m_iTileSize, m_iTileSize
						, m_pOriginTex->GetDC()
						, iOriginX * m_iTileSize, iOriginY * m_iTileSize
						, m_iTileSize, m_iTileSize
						, bf);
				}*/
			}
		}
	}
}

// 드래그하는 타일을 마우스 따라서 렌더링
void CTileMap::render_selected_tile(HDC _dc)
{
	Vec2 vMousePos = MOUSE_POS;
	vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);

	int iSelectedTileYIdx = m_iSelectedTileIdx / (int)m_vGridCount.x;
	int iSelectedTileXIdx = m_iSelectedTileIdx % (int)m_vGridCount.x;

	// 원본 tileset 추적
	tTile tSelectedTile = m_vecTile[m_iSelectedTileIdx];
	int iOrgImgIdx = tSelectedTile.iImgIdx;		// 원본의 선택된 인덱스

	int iOrgGridCountX = m_pOriginTex->GetWidth() / m_iTileSize;
	int iOrgGridCountY = m_pOriginTex->GetHeight() / m_iTileSize;

	int iOrgGridY = iOrgImgIdx / iOrgGridCountX;
	int iOrgGridX = iOrgImgIdx % iOrgGridCountX;

	int iOrgLeft = iOrgGridX * m_iTileSize;
	int iOrgTop = iOrgGridY * m_iTileSize;

	// 현재 마우스로 들고있는 selectedTile
	int	iSTLeft = iSelectedTileXIdx * m_iTileSize;
	int iSTTop = iSelectedTileYIdx * m_iTileSize;

	Vec2 vDragTileLT = Vec2((int)vMousePos.x - m_iTileSize / 2, (int)vMousePos.y - m_iTileSize / 2);
	vDragTileLT = CCamera::GetInstance()->GetRenderPos(vDragTileLT);

	static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

	AlphaBlend(_dc
		, (int)vDragTileLT.x, (int)vDragTileLT.y
		, m_iTileSize, m_iTileSize
		, m_pOriginTex->GetDC()
		, iOrgLeft, iOrgTop
		, m_iTileSize, m_iTileSize
		, bf);

}


//////////


void CTileMap::SaveOpen()
{
	wchar_t szName[256] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
	ofn.lpstrFile = szName;
	ofn.nMaxFile = sizeof(szName);
	ofn.lpstrFilter = L"ALL\0*.*\0Tilemap\0*.tilemap\0";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;

	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
	strTileFolder += L"tilemap";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	// Modal
	if (GetSaveFileName(&ofn))
	{
		SaveTileMap(szName);
	}
}

void CTileMap::SaveTileMap(const wstring& _strPath)
{
	FILE* pFile = nullptr;

	_wfopen_s(&pFile, _strPath.c_str(), L"wb");
	assert(pFile);

	// m_pOriginTex
	wstring strOrgKey = m_pOriginTex->GetKey();
	wstring strOrgRelativePath = m_pOriginTex->GetRelativePath();
	size_t iKeyLen = strOrgKey.length();
	size_t iPathLen = strOrgRelativePath.length();

	const wchar_t* szBuffer = strOrgKey.c_str();
	fwrite(&iKeyLen, sizeof(size_t), 1, pFile);
	fwrite(szBuffer, sizeof(wchar_t), iKeyLen, pFile);

	szBuffer = strOrgRelativePath.c_str();
	fwrite(&iPathLen, sizeof(size_t), 1, pFile);
	fwrite(szBuffer, sizeof(wchar_t), iPathLen, pFile);

	// m_vGridCount
	fwrite(&m_vGridCount, sizeof(float), 2, pFile);

	// m_iTileSize
	fwrite(&m_iTileSize, sizeof(int), 1, pFile);

	// m_vecTile
	fwrite(&m_vecTile[0], sizeof(tTile), m_vecTile.size(), pFile);

	fclose(pFile);
}

void CTileMap::LoadOpen()
{
	wchar_t szName[256] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = CCore::GetInstance()->GetMainHwnd();
	ofn.lpstrFile = szName;
	ofn.nMaxFile = sizeof(szName);
	ofn.lpstrFilter = L"ALL\0*.*\0Tilemap\0*.tilemap\0";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;

	wstring strTileFolder = CPathMgr::GetInstance()->GetContentPath();
	strTileFolder += L"tilemap";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	// Modal
	if (GetOpenFileName(&ofn))
	{
		//wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);
		LoadTileMap(szName);
	}
}

void CTileMap::LoadTileMap(const wstring& _strePath)
{
	FILE* pFile = nullptr;

	_wfopen_s(&pFile, _strePath.c_str(), L"rb");
	assert(pFile);

	// m_pOriginTex
	size_t iKeyLen = 0;
	size_t iPathLen = 0;

	// Key 불러오기
	wchar_t* szBuffer = new wchar_t[256];
	fread(&iKeyLen, sizeof(size_t), 1, pFile);
	szBuffer[iKeyLen] = '\0';

	fread(szBuffer, sizeof(wchar_t), iKeyLen, pFile);
	wstring strKey = szBuffer;


	// RelativePath 불러오기
	szBuffer = new wchar_t[256];
	fread(&iPathLen, sizeof(size_t), 1, pFile);
	szBuffer[iPathLen] = '\0';

	fread(szBuffer, sizeof(wchar_t), iPathLen, pFile);
	wstring strRelativePath = szBuffer;

	m_pOriginTex = CResMgr::GetInstance()->LoadTexture(strKey, strRelativePath, RGB(255, 255, 255));

	// m_vGridCount
	fread(&m_vGridCount, sizeof(float), 2, pFile);

	// m_iTileSize
	fread(&m_iTileSize, sizeof(int), 1, pFile);

	// m_vecTile
	size_t iVecSize = (size_t)m_vGridCount.x * (size_t)m_vGridCount.y;
	m_vecTile.clear();
	m_vecTile.resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.
	fread(&m_vecTile[0], sizeof(tTile), iVecSize, pFile);

	fclose(pFile);
}

CObject* CTileMap::CloneObj()
{
	return new CTileMap(m_vGridCount, m_iTileSize, m_pOriginTex);
}