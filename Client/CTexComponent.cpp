#include "pch.h"
#include "CTexComponent.h"
#include "CTexture.h"
#include "CMonster.h"
#include "CResMgr.h"

CTexComponent::CTexComponent(const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB)
	: m_tTransperantRGB{ _tTransparentRGB }
{
	m_pTex = CResMgr::GetInstance()->LoadTexture(_strKey, _strRelativePath);
}

CTexComponent::~CTexComponent()
{
	m_pTex = nullptr;
}

void CTexComponent::render(CMonster* _pMon, HDC _dc)
{
	int iHeight = m_pTex->Height();
	int iWidth = m_pTex->Width();

	Vec2 vPos = _pMon->GetPos();

	TransparentBlt(_dc
		, (int)(vPos.x - (float)iWidth / 2), (int)(vPos.y - (float)iHeight / 2)
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0
		, iWidth, iHeight
		, m_tTransperantRGB);
}
