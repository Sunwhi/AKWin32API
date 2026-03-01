#pragma once
#include "CComponent.h"

class CMissile;
class CShootComponent
	:public CComponent
{

public:
	virtual void CreateMissile() = 0;

public:
	virtual ~CShootComponent();
};

