#include "pch.h"
#include "CComponent.h"

CComponent::CComponent(CObject* _pOwner, COMP_TYPE _eType)
	: m_pOwner{ _pOwner }, m_eCompType{ _eType }
{
}
