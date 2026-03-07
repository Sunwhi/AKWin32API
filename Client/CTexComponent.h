#pragma once
#include "CRenderComponent.h"

class CTexture;
class CMonster;
class CObject;
class CTexComponent: public CRenderComponent
{
private:
	CTexture*		m_pTex;
	COLORREF		m_tTransperantRGB;

public:
	virtual void render(HDC _dc) override;
	virtual CComponent* Clone() override;

public:
	CTexComponent(CObject* _pOwner, const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB);
	~CTexComponent();
};

