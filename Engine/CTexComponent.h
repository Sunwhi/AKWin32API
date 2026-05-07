#pragma once
#include "CRenderComponent.h"

class CTexture;
class CMonster;
class CObject;
class CTexComponent: public CRenderComponent
{
private:
	CTexture*		m_pTex;

public:
	virtual void render(HDC _dc) override;
	virtual CComponent* Clone() override;
	
	virtual void SaveComponent(FILE* _pFile);
	virtual void LoadComponent(FILE* _pFile);

public:
	CTexComponent(CObject* _pOwner, const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB);
	~CTexComponent();
};

