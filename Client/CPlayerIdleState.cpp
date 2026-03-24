#include "pch.h"
#include "CPlayerIdleState.h"

CPlayerIdleState::CPlayerIdleState()
	: CState(L"Idle")
{
}

CPlayerIdleState::~CPlayerIdleState()
{
}

CState* CPlayerIdleState::Clone()
{
	return new CPlayerIdleState;
}
