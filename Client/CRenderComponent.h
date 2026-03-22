#pragma once
#include "CComponent.h"

class CObject;
class CRenderComponent
	:public CComponent
{

public:
	CRenderComponent(CObject* _pOwner, COMP_TYPE _eType);
	virtual ~CRenderComponent();
};

