#pragma once
#include "pch.h"
#include "CRenderComponent.h"
#include "CResMgr.h"

class CTexture;
class CMonster;
class CObject;
class CSpriteRenderer: public CRenderComponent
{
private:
	CTexture*		m_pTex;

public:
	virtual void render(HDC _dc) override;
	virtual CComponent* Clone() override;
	
	virtual void SaveComponent(FILE* _pFile) override;
	virtual void LoadComponent(FILE* _pFile) override;

public:
	void SetTexture(const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB)
	{
		m_pTex = CResMgr::GetInstance()->LoadTexture(_strKey, _strRelativePath, _tTransparentRGB);
	}

public:
	CSpriteRenderer();
	CSpriteRenderer(CSpriteRenderer& _origin);
	~CSpriteRenderer();
};

