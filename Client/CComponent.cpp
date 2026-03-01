#include "pch.h"
#include "CComponent.h"

CComponent::CComponent()
	: m_pOwner{ nullptr }
{
}

CComponent::CComponent(CObject* _pOwner)
	: m_pOwner{ _pOwner }
{
}
