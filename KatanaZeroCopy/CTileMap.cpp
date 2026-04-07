#include "pch.h"
#include "CTileMap.h"
#include "CSelectGDI.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CCore.h"
#include "CPathMgr.h"


CTileMap::CTileMap()
	:	m_pOriginTex{}, m_vGridCount{}, m_iTileSize{}, m_vecTile{}
{
}

CTileMap::CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex)
	: m_pOriginTex{ _pTex }, m_vGridCount{ _vGrid }, m_iTileSize{ _iPixelSize }, m_vecTile{}
{
	m_vecTile.resize((UINT)m_vGridCount.x * m_vGridCount.y);	// 필요한 tile index만큼 미리 할당
}

CTileMap::~CTileMap()
{
}

void CTileMap::render(HDC _dc)
{
	render_grid(_dc);
	if(m_pOriginTex != nullptr)	render_tile(_dc);
}

void CTileMap::render_grid(HDC _dc)
{
	CSelectGDI gdi = CSelectGDI(_dc, PEN_TYPE::RED);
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

			if (!(iDestRight < fLeftBound || iDestBottom < fTopBound
				|| iDestLeft > fRightBound || iDestTop > fBottomBound))
			{
				Vec2 vDestLT = Vec2((float)iDestLeft, (float)iDestTop);
				vDestLT = CCamera::GetInstance()->GetRenderPos(vDestLT);

				// TM의 몇 번째 index
				int iTMIdx = i * m_vGridCount.x + j;

				tTile curTile = m_vecTile[iTMIdx];

				// Origin Texture에서 몇번째 XY 위치에 있는지 역계산
				int iOriginGridCountX = (int)m_pOriginTex->Width() / m_iTileSize;
				int iOriginGridCountY = (int)m_pOriginTex->Height() / m_iTileSize;
				int iOriginY = curTile.iImgIdx / iOriginGridCountX;
				int iOriginX = curTile.iImgIdx % iOriginGridCountX;

				// 0번째 이미지가 체크무늬라 그거 기본으로 안 깔리게 -1로 기본화
				if (iOriginX == 0) iOriginX = -1;
				if (iOriginY == 0) iOriginY = -1;


				TransparentBlt(_dc
					, vDestLT.x, vDestLT.y
					, m_iTileSize, m_iTileSize
					, m_pOriginTex->GetDC()
					, iOriginX * m_iTileSize, iOriginY * m_iTileSize
					, m_iTileSize, m_iTileSize
					, RGB(255, 255, 255));
			}
		}
	}
}






void CTileMap::SaveTileMap(const wstring& _strRelativePath, DWORD_PTR)
{
	wstring strFilePath = CPathMgr::GetInstance()->GetContentPath();
	strFilePath += _strRelativePath;

	FILE* pFile = nullptr;

	_wfopen_s(&pFile, strFilePath.c_str(), L"wb");
	assert(pFile);

	// m_pOriginTex
	wstring strOrgKey = m_pOriginTex->GetKey();
	wstring strOrgRelativePath = m_pOriginTex->GetRelativePath();
	size_t iKeyLen = strOrgKey.length();
	size_t iPathLen = strOrgRelativePath.length();

	const wchar_t* szBuffer = strOrgKey.c_str();
	fwrite(&iKeyLen, sizeof(size_t), 1, pFile);
	fwrite(szBuffer, sizeof(wchar_t), strOrgKey.length(), pFile);

	szBuffer = strOrgRelativePath.c_str();
	fwrite(&iPathLen, sizeof(size_t), 1, pFile);
	fwrite(szBuffer, sizeof(wchar_t), strOrgRelativePath.length(), pFile);

	// m_vGridCount
	fwrite(&m_vGridCount, sizeof(float), 2, pFile);

	// m_iTileSize
	fwrite(&m_iTileSize, sizeof(int), 1, pFile);

	// m_vecTile
	for (size_t i = 0; i < m_vecTile.size(); i++)
	{
		tTile curTile = m_vecTile[i];
		int imgIdx = curTile.iImgIdx;
		bool isSolid = curTile.bSolid;

		fwrite(&imgIdx, sizeof(int), 1, pFile);
		fwrite(&isSolid, sizeof(bool), 1, pFile);
	}

	fclose(pFile);
}

void CTileMap::OpenTileMap(const wstring& _strRelativePath, DWORD_PTR)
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
	strTileFolder += L"tilemap";

	ofn.lpstrInitialDir = strTileFolder.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	// Modal
	if (GetOpenFileName(&ofn))
	{
		wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(szName);
		LoadTileMap(strRelativePath);
	}
}

void CTileMap::LoadTileMap(wstring& _strRelativePath)
{
	wstring& strFilePath = _strRelativePath;
	strFilePath += CPathMgr::GetInstance()->GetContentPath();

	FILE* pFile = nullptr;

	_wfopen_s(&pFile, strFilePath.c_str(), L"rb");
	assert(pFile);

	// m_pOriginTex
	wchar_t* szBuffer = {};
	size_t iKeyLen = 0;
	size_t iPathLen = 0;
	fread(&iKeyLen, sizeof(size_t), 1, pFile);
	fread(szBuffer, sizeof(wchar_t), iKeyLen, pFile);
	wstring strKey = szBuffer;

	szBuffer = {};
	fread(&iPathLen, sizeof(size_t), 1, pFile);
	fread(szBuffer, sizeof(wchar_t), iPathLen, pFile);
	wstring strRelativePath = szBuffer;

	m_pOriginTex = CResMgr::GetInstance()->LoadTexture(strKey, strRelativePath, RGB(255, 255, 255));

	// m_vGridCount
	fread(&m_vGridCount, sizeof(float), 2, pFile);

	// m_iTileSize
	fread(&m_iTileSize, sizeof(int), 1, pFile);

	// m_vecTile
	size_t iVecSize = m_vGridCount.x * m_vGridCount.y;
	for (size_t i = 0; i < iVecSize; i++)
	{
		tTile newTile = {};
		int iImgIdx = 0;
		bool isSolid = false;
		fread(&iImgIdx, sizeof(int), 1, pFile);
		fread(&isSolid, sizeof(bool), 1, pFile);

		newTile.iImgIdx = iImgIdx;
		newTile.bSolid = isSolid;

		m_vecTile.push_back(newTile);
	}

	fclose(pFile);
}

CObject* CTileMap::CloneObj()
{
	return new CTileMap(m_vGridCount, m_iTileSize, m_pOriginTex);
}