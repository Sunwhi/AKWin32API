#include "pch.h"
#include "CMovementComponent.h"
#include "CObject.h"

CMovementComponent::CMovementComponent(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed, float _fDir)
	: CComponent(_pOwner, _eType), m_fSpeed{ _fSpeed }, m_fDir{ _fDir }
{
}

CMovementComponent::~CMovementComponent()
{
}

