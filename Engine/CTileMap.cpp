#include "pch.h"
#include "CTileMap.h"
#include "CSelectGDI.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CCore.h"
#include "CPathMgr.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CScene.h"

CTileMap::CTileMap()
	: m_pOriginTex{}, m_vGridCount{}, m_iTileSize{}, m_vecTile{}
{
	m_eCompType = COMP_TYPE::TILEMAP;
}

CTileMap::CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex)
	: m_pOriginTex{ _pTex }, m_vGridCount{ _vGrid }, m_iTileSize{ _iPixelSize }, m_vecTile{}
{
	m_eCompType = COMP_TYPE::TILEMAP;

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

					// 0번째 이미지가 체크무늬라 그거 기본으로 안 깔리게 origintex의 0번째 이미지를 -1로
					if (iOriginX == 0 && iOriginY == 0)
					{
						iOriginX = -1;
						iOriginY = -1;
					}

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

//////////////////////////////////////////////////////
// Save, Load Data
//////////////////////////////////////////////////////

/*void CTileMap::SaveTMData(const wstring& _strRelativePath)
{
	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	strPath += _strRelativePath;
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, strPath.c_str(), L"wb");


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
	fwrite(m_vecTile[0].data(), sizeof(tTile), m_vecTile[0].size(), pFile);
	fwrite(m_vecTile[1].data(), sizeof(tTile), m_vecTile[1].size(), pFile);

	fclose(pFile);
}

void CTileMap::LoadTMData(const wstring& _strRelativePath)
{
	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	strPath += _strRelativePath;
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, strPath.c_str(), L"rb");

	// m_pOriginTex
	size_t iKeyLen = 0;
	size_t iPathLen = 0;

	// Key 불러오기
	fread(&iKeyLen, sizeof(size_t), 1, pFile);
	wstring strKey;
	strKey.resize(iKeyLen);
	fread(&strKey[0], sizeof(wchar_t), iKeyLen, pFile);

	// RelativePath 불러오기
	fread(&iPathLen, sizeof(size_t), 1, pFile);
	wstring strRelativePath;
	strRelativePath.resize(iPathLen);
	fread(&strRelativePath[0], sizeof(wchar_t), iPathLen, pFile);


	// m_pOriginTex
	CTexture* pTMOriginTex = CResMgr::GetInstance()->LoadTexture(strKey, strRelativePath, RGB(255, 255, 255));
	SetOriginTex(pTMOriginTex);

	// m_vGridCount
	Vec2 vGridCount;
	fread(&vGridCount, sizeof(float), 2, pFile);
	SetGridCount(vGridCount);

	// m_iTileSize
	int iTileSize;
	fread(&iTileSize, sizeof(int), 1, pFile);
	SetTileSize(iTileSize);

	// m_vecTile
	vector<tTile>* pVecTile = GetTMVecTile();
	size_t iVecSize = (size_t)vGridCount.x * (size_t)vGridCount.y;
	pVecTile[0].clear();
	pVecTile[1].clear();
	pVecTile[0].resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.
	pVecTile[1].resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.

	fread(pVecTile[0].data(), sizeof(tTile), iVecSize, pFile);
	fread(pVecTile[1].data(), sizeof(tTile), iVecSize, pFile);

	fclose(pFile);
}*/

void CTileMap::SaveComponent(FILE* _pFile)
{	
	// m_pOriginTex
	wstring strOrgKey = m_pOriginTex->GetKey();
	wstring strOrgRelativePath = m_pOriginTex->GetRelativePath();
	size_t iKeyLen = strOrgKey.length();
	size_t iPathLen = strOrgRelativePath.length();

	const wchar_t* szBuffer = strOrgKey.c_str();
	fwrite(&iKeyLen, sizeof(size_t), 1, _pFile);
	fwrite(szBuffer, sizeof(wchar_t), iKeyLen, _pFile);

	szBuffer = strOrgRelativePath.c_str();
	fwrite(&iPathLen, sizeof(size_t), 1, _pFile);
	fwrite(szBuffer, sizeof(wchar_t), iPathLen, _pFile);

	// m_vGridCount
	fwrite(&m_vGridCount, sizeof(float), 2, _pFile);

	// m_iTileSize
	fwrite(&m_iTileSize, sizeof(int), 1, _pFile);

	// m_vecTile
	fwrite(m_vecTile[0].data(), sizeof(tTile), m_vecTile[0].size(), _pFile);
	fwrite(m_vecTile[1].data(), sizeof(tTile), m_vecTile[1].size(), _pFile);
}

void CTileMap::LoadComponent(FILE* _pFile)
{
	// m_pOriginTex
	size_t iKeyLen = 0;
	size_t iPathLen = 0;

	// Key 불러오기
	fread(&iKeyLen, sizeof(size_t), 1, _pFile);
	wstring strKey;
	strKey.resize(iKeyLen);
	fread(&strKey[0], sizeof(wchar_t), iKeyLen, _pFile);

	// RelativePath 불러오기
	fread(&iPathLen, sizeof(size_t), 1, _pFile);
	wstring strRelativePath;
	strRelativePath.resize(iPathLen);
	fread(&strRelativePath[0], sizeof(wchar_t), iPathLen, _pFile);


	// m_pOriginTex
	CTexture* pTMOriginTex = CResMgr::GetInstance()->LoadTexture(strKey, strRelativePath, RGB(255, 255, 255));
	SetOriginTex(pTMOriginTex);

	// m_vGridCount
	Vec2 vGridCount;
	fread(&vGridCount, sizeof(float), 2, _pFile);
	SetGridCount(vGridCount);

	// m_iTileSize
	int iTileSize;
	fread(&iTileSize, sizeof(int), 1, _pFile);
	SetTileSize(iTileSize);

	// m_vecTile
	vector<tTile>* pVecTile = GetTMVecTile();
	size_t iVecSize = (size_t)vGridCount.x * (size_t)vGridCount.y;
	pVecTile[0].clear();
	pVecTile[1].clear();
	pVecTile[0].resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.
	pVecTile[1].resize(iVecSize);	// 사이즈만큼 메모리 공간을 잡아야함.

	fread(pVecTile[0].data(), sizeof(tTile), iVecSize, _pFile);
	fread(pVecTile[1].data(), sizeof(tTile), iVecSize, _pFile);
}

CComponent* CTileMap::Clone()
{
	return new CTileMap(m_vGridCount, m_iTileSize, m_pOriginTex);
}