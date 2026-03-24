#include "pch.h"
#include "CPlayerJumpState.h"


CPlayerJumpState::CPlayerJumpState()
    : CState(L"Jump")
{
}

CPlayerJumpState::~CPlayerJumpState()
{
}

CState* CPlayerJumpState::Clone()
{
    return new CPlayerJumpState;
}
