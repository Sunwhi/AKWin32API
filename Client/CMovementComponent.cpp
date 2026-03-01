#include "pch.h"
#include "CMovementComponent.h"
#include "CObject.h"

CMovementComponent::CMovementComponent(CObject* _pOwner, float _fSpeed, float _fDir)
	: CComponent(_pOwner), m_fSpeed{ _fSpeed }, m_fDir{ _fDir }
{
}

CMovementComponent::~CMovementComponent()
{
}

