#pragma once
#include "CComponent.h"
class CDeleteComp :
    public CComponent
{
public:
    CDeleteComp(CObject* _pOwner, COMP_TYPE _eType);
    ~CDeleteComp();
};

