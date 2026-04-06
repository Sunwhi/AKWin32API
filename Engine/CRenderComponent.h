#pragma once
#include "CComponent.h"

class CObject;
class CRenderComponent
	:public CComponent
{
public:
	virtual void render(HDC _dc) override;
	virtual CComponent* Clone() override;

public:
	CRenderComponent(CObject* _pOwner);
	virtual ~CRenderComponent();
};

