#include "pch.h"
#include "CTileMap.h"
#include "CSelectGDI.h"
#include "CTexture.h"
#include "CResMgr.h"

CTileMap::CTileMap(Vec2 _vGrid, int _iPixelSize, CTexture* _pTex)
	: m_pOriginTex{ _pTex }, m_vGrid{ _vGrid }, m_iTileSize{ _iPixelSize }, m_vecTile{}
{
}

CTileMap::~CTileMap()
{
}

void CTileMap::render(HDC _dc)
{
	render_grid(_dc);
}

void CTileMap::render_grid(HDC _dc)
{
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
			fLeft = (float)j * m_iTileSize;
			fTop = (float)i * m_iTileSize;
			fRight = (float)(j + 1) * m_iTileSize;
			fBottom = (float)(i + 1) * m_iTileSize;
			Vec2 vLeftTop = CCamera::GetInstance()->GetRenderPos(Vec2(fLeft, fTop));
			Vec2 vRightBottom = CCamera::GetInstance()->GetRenderPos(Vec2(fRight, fBottom));

			Rectangle(_dc, (int)vLeftTop.x, (int)vLeftTop.y, (int)vRightBottom.x, (int)vRightBottom.y);
		}
	}
}

CObject* CTileMap::CloneObj()
{
	return new CTileMap(m_vGrid, m_iTileSize, m_pOriginTex);
}