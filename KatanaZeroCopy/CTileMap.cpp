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
	m_iSelectedTileIdx{ -1 }, m_bIsDragging{ false }
{
}

CTileMap::CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex)
	: m_pOriginTex{ _pTex }, m_vGridCount{ _vGrid }, m_iTileSize{ _iPixelSize }, m_vecTile{}, 
	m_iSelectedTileIdx{ -1 }, m_bIsDragging{ false }
{
	m_vecTile[0].resize((size_t)m_vGridCount.x * (size_t)m_vGridCount.y);	// 필요한 tile index만큼 미리 할당
	m_vecTile[1].resize((size_t)m_vGridCount.x * (size_t)m_vGridCount.y);	
}

CTileMap::~CTileMap()
{
}

void CTileMap::render(HDC _dc)
{
	// 원본 tilemap texture가 있을 때
	if(m_pOriginTex != nullptr)	render_tile(_dc);
	// drag중일 때, 선택된 타일이 있을때(iImgIdx가 0이 아닐때)
	//if (m_pOriginTex != nullptr && m_bIsDragging && m_vecTile[m_iSelectedTileIdx].iImgIdx != 0) render_selected_tile(_dc);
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
			if (m_vecTile[1].empty())
			{
				ePen = PEN_TYPE::SOFTRED;
			}
			else
			{
				ePen = m_vecTile[1][iCurTileIdx].bSolid ? PEN_TYPE::SOFTGREEN : PEN_TYPE::SOFTRED;
			}
			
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


// TileMap의 타일 렌더링
// origin tex에서 i번째 index의 타일을 가져와 tilemap에 붙인다.
void CTileMap::render_tile(HDC _dc)
{
	Vec2 vCurLook = CCamera::GetInstance()->GetCurLookAt();
	Vec2 vResolution = CCore::GetInstance()->GetResolution();

	float fLeftBound = vCurLook.x - vResolution.x / 2;
	float fTopBound = vCurLook.y - vResolution.y / 2;
	float fRightBound = vCurLook.x + vResolution.x / 2;
	float fBottomBound = vCurLook.y + vResolution.y / 2;

	for (int layer = 0; layer < 2; layer++)
	{
		for (int i = 0; i < m_vGridCount.y; i++)
		{
			for (int j = 0; j < m_vGridCount.x; j++)
			{
				// TM에 붙일 위치
				int iDestLeft = j * m_iTileSize;
				int iDestTop = i * m_iTileSize;
				int iDestRight = (j + 1) * m_iTileSize;
				int iDestBottom = (i + 1) * m_iTileSize;

				// 카메라 범위 안에서만 render / 최적화	
				if (!(iDestRight < fLeftBound || iDestBottom < fTopBound
					|| iDestLeft > fRightBound || iDestTop > fBottomBound))
				{
					Vec2 vDestLT = Vec2((float)iDestLeft, (float)iDestTop);
					vDestLT = CCamera::GetInstance()->GetRenderPos(vDestLT);

					// TM의 몇 번째 index
					int iTMIdx = i * (int)m_vGridCount.x + j;

					tTile curTile = m_vecTile[layer][iTMIdx];

					// Origin Texture에서 몇번째 XY 위치에 있는지 역계산
					int iOriginGridCountX = (int)m_pOriginTex->GetWidth() / m_iTileSize;
					int iOriginGridCountY = (int)m_pOriginTex->GetHeight() / m_iTileSize;
					int iOriginY = curTile.iImgIdx / iOriginGridCountX;
					int iOriginX = curTile.iImgIdx % iOriginGridCountX;

					// 0번째 이미지가 체크무늬라 그거 기본으로 안 깔리게 -1로 기본화
					if (iOriginX == 0) iOriginX = -1;
					if (iOriginY == 0) iOriginY = -1;

					static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

					AlphaBlend(_dc
						, (int)vDestLT.x, (int)vDestLT.y
						, m_iTileSize, m_iTileSize
						, m_pOriginTex->GetDC()
						, iOriginX * m_iTileSize, iOriginY * m_iTileSize
						, m_iTileSize, m_iTileSize
						, bf);
				}
			}
		}
	}
}

// 드래그하는 타일을 마우스 따라서 렌더링
/*void CTileMap::render_selected_tile(HDC _dc)
{
	Vec2 vMousePos = MOUSE_POS;
	vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos);

	int iSelectedTileYIdx = m_iSelectedTileIdx / (int)m_vGridCount.x;
	int iSelectedTileXIdx = m_iSelectedTileIdx % (int)m_vGridCount.x;

	// 원본 tileset 추적
	//tTile tSelectedTile = m_vecTile[m_iSelectedTileIdx];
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

}*/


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
	fwrite(&m_vecTile, sizeof(tTile), m_vecTile[0].size() + m_vecTile[1].size(), pFile);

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
	m_vecTile[0].clear();
	m_vecTile[1].clear();
	m_vecTile[0].resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.
	m_vecTile[1].resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.

	fread(&m_vecTile, sizeof(tTile), iVecSize * 2, pFile);

	fclose(pFile);
}

CObject* CTileMap::CloneObj()
{
	return new CTileMap(m_vGridCount, m_iTileSize, m_pOriginTex);
}