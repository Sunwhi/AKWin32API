#include "pch.h"
#include "CTexComponent.h"
#include "CTexture.h"
#include "CMonster.h"
#include "CResMgr.h"
#include "CObject.h"
#include "CCamera.h"

CTexComponent::CTexComponent(CObject* _pOwner, const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB)
	: CRenderComponent(_pOwner, COMP_TYPE::RENDER), m_tTransperantRGB{ _tTransparentRGB }
{
	m_pTex = CResMgr::GetInstance()->LoadTexture(_strKey, _strRelativePath, _tTransparentRGB);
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

	/*TransparentBlt(_dc
		, (int)(vRenderPos.x - (float)iWidth / 2), (int)(vRenderPos.y - (float)iHeight / 2)
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0
		, iWidth, iHeight
		, m_tTransperantRGB);*/

	BLENDFUNCTION bf = {};

	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.AlphaFormat = AC_SRC_ALPHA;
	bf.SourceConstantAlpha = 255;
	if (m_pOwner->GetName() == L"Player")
	{
		bf.SourceConstantAlpha = 127;
	}

	AlphaBlend(_dc
		, (int)(vRenderPos.x - iWidth / 2.f)
		, (int)(vRenderPos.y - iHeight / 2.f)
		, iWidth
		, iHeight
		, m_pTex->GetDC()
		, 0, 0, iWidth, iHeight
		, bf);
}

CComponent* CTexComponent::Clone()
{
	return new CTexComponent(*this);
}
