#include "pch.h"
#include "CDeleteComp.h"

CDeleteComp::CDeleteComp(CObject* _pOwner, COMP_TYPE _eType)
	: CComponent(_pOwner, _eType)
{
}

CDeleteComp::~CDeleteComp()
{
}
