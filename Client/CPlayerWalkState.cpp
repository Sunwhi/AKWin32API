#include "pch.h"
#include "CPlayerWalkState.h"

CPlayerWalkState::CPlayerWalkState()
	: CState(L"Walk")
{
}

CPlayerWalkState::~CPlayerWalkState()
{
}

CState* CPlayerWalkState::Clone()
{
	return new CPlayerWalkState();
}
