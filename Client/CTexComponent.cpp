#include "pch.h"
#include "CTexComponent.h"
#include "CTexture.h"
#include "CMonster.h"
#include "CResMgr.h"
#include "CObject.h"
#include "CCamera.h"

CTexComponent::CTexComponent(CObject* _pOwner, const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB)
	: m_tTransperantRGB{ _tTransparentRGB }, CRenderComponent(_pOwner)
{
	m_pTex = CResMgr::GetInstance()->LoadTexture(_strKey, _strRelativePath);
}

CTexComponent::~CTexComponent()
{
	m_pTex = nullptr;
}

void CTexComponent::render(HDC _dc)
{
	int iHeight = m_pTex->Height();
	int iWidth = m_pTex->Width();

	Vec2 vPos = m_pOwner->GetPos();

	Vec2 vRenderPos = CCamera::GetInstance()->GetRenderPos(vPos);

	TransparentBlt(_dc
		, (int)(vRenderPos.x - (float)iWidth / 2), (int)(vRenderPos.y - (float)iHeight / 2)
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0
		, iWidth, iHeight
		, m_tTransperantRGB);
}

CComponent* CTexComponent::Clone()
{
	return new CTexComponent(*this);
}
