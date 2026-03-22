#include "pch.h"
#include "CFixComponent.h"
#include "CMovementComponent.h"

CFixComponent::CFixComponent(CObject* _pOwner, float _fSpeed, float _fDir)
	: CMovementComponent(_pOwner, COMP_TYPE::MOVEMENT, _fSpeed, _fDir)
{
}

CFixComponent::~CFixComponent()
{
}

void CFixComponent::update()
{

}

CComponent* CFixComponent::Clone()
{
	return new CFixComponent(*this);
}
