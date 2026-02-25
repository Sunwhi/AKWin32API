#pragma once
#include "CRenderComponent.h"

class CTexture;
class CMonster;

class CTexComponent: public CRenderComponent
{
private:
	CTexture*		m_pTex;
	COLORREF		m_tTransperantRGB;

public:
	virtual void render(CMonster* _pMon, HDC _dc) override;

public:
	CTexComponent(const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB);
	~CTexComponent();
};

