#pragma once
#include "CComponent.h"

class CObject;
class CMissile;
class CShootComponent
	:public CComponent
{

public:
	virtual void CreateMissile() = 0;

public:
	CShootComponent(CObject* _pOwner);
	virtual ~CShootComponent();
};

