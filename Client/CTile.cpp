#include "pch.h"
#include "CTile.h"
#include "CCamera.h"
#include "CCore.h"
#include "CTexture.h"

CTile::CTile()
	: m_pTileTex{}, m_iTileTexIdx{ 2 }, m_iTileMaxIdx{ 0 }
{
	SetScale(Vec2(TILE_SIZE, TILE_SIZE));
}

CTile::~CTile()
{
}

void CTile::render(HDC _dc)
{
	if (m_pTileTex == nullptr || m_iTileTexIdx == -1)
		return;

	int iHeight = m_pTileTex->Height();
	int iWidth = m_pTileTex->Width();

	int iRowSize = iHeight / TILE_SIZE;
	int iColSize = iWidth / TILE_SIZE;

	if (iRowSize * iColSize <= m_iTileTexIdx)
		assert(nullptr);
	
	int iY = m_iTileTexIdx / iColSize;
	int iX = m_iTileTexIdx % iColSize;
	
	Vec2 vRenderPos = CCamera::GetInstance()->GetRenderPos(GetPos());
	Vec2 vScale = GetScale();

	BitBlt(_dc
		, (int)vRenderPos.x
		, (int)vRenderPos.y
		, (int)vScale.x
		, (int)vScale.y
		, m_pTileTex->GetDC()
		, iX * TILE_SIZE
		, iY * TILE_SIZE
		, SRCCOPY);

}
