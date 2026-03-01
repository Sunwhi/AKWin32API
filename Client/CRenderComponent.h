#pragma once
#include "CComponent.h"

class CObject;
class CRenderComponent
	:public CComponent
{

public:
	CRenderComponent(CObject* _pOwner);
	virtual ~CRenderComponent();
};

