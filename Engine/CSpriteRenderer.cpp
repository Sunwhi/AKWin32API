#include "pch.h"
#include "CSpriteRenderer.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CObject.h"
#include "CCamera.h"

CSpriteRenderer::CSpriteRenderer()
{
	m_eCompType = COMP_TYPE::SPRITE_RENDERER;
}

CSpriteRenderer::CSpriteRenderer(CSpriteRenderer& _origin)
	: m_pTex{ _origin.m_pTex }
{
	m_eCompType = COMP_TYPE::SPRITE_RENDERER;
}

CSpriteRenderer::~CSpriteRenderer()
{
	m_pTex = nullptr;
}

void CSpriteRenderer::render(HDC _dc)
{
	int iHeight = m_pTex->GetHeight();
	int iWidth = m_pTex->GetWidth();

	Vec2 vPos = m_pOwner->GetPos();

	Vec2 vRenderPos = CCamera::GetInstance()->GetRenderPos(vPos);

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

CComponent* CSpriteRenderer::Clone()
{
	return new CSpriteRenderer(*this);
}

void CSpriteRenderer::SaveComponent(FILE* _pFile)
{
	bool bHasTex = (m_pTex != nullptr);
	fwrite(&bHasTex, sizeof(bool), 1, _pFile);

	if (bHasTex)
	{
		wstring& strKey = m_pTex->GetKey();
		size_t iKeyLen = strKey.length();
		fwrite(&iKeyLen, sizeof(size_t), 1, _pFile);
		fwrite(strKey.c_str(), sizeof(wchar_t), iKeyLen, _pFile);

		wstring& strRelativePath = m_pTex->GetRelativePath();
		size_t iPathLen = strRelativePath.length();
		fwrite(&iPathLen, sizeof(size_t), 1, _pFile);
		fwrite(strRelativePath.c_str(), sizeof(wchar_t), iPathLen, _pFile);
	}
}

void CSpriteRenderer::LoadComponent(FILE* _pFile)
{
	bool bHasTex = false;
	fread(&bHasTex, sizeof(bool), 1, _pFile);

	if (bHasTex)
	{
		wchar_t strKeyBuffer[256];
		size_t iKeyLen = 0;
		fread(&iKeyLen, sizeof(size_t), 1, _pFile);
		fread(strKeyBuffer, sizeof(wchar_t), iKeyLen, _pFile);
		strKeyBuffer[iKeyLen] = L'\0';
		wstring strKey = strKeyBuffer;

		wchar_t strPathBuffer[256];
		size_t iPathLen = 0;
		fread(&iPathLen, sizeof(size_t), 1, _pFile);
		fread(strPathBuffer, sizeof(wchar_t), iPathLen, _pFile);
		strPathBuffer[iPathLen] = L'\0';
		wstring strRelativePath = strPathBuffer;

		m_pTex = CResMgr::GetInstance()->LoadTexture(strKey, strRelativePath, RGB(255, 255, 255));
	}
}
