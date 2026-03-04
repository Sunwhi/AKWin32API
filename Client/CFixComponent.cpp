#include "pch.h"
#include "CFixComponent.h"
#include "CMovementComponent.h"

CFixComponent::CFixComponent(CObject* _pOwner, float _fSpeed, float _fDir)
	: CMovementComponent(_pOwner, _fSpeed, _fDir)
{
}

CFixComponent::~CFixComponent()
{
}

void CFixComponent::update()
{

}
