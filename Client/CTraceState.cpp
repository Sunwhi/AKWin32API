#include "pch.h"
#include "CTraceState.h"

CTraceState::CTraceState()
	: CState(MON_STATE::TRACE)
{
}

CTraceState::~CTraceState()
{
}

void CTraceState::update()
{
	// 타게팅 된 Player를 쫓아간다.
}

void CTraceState::Enter()
{
}

void CTraceState::Exit()
{
}

CState* CTraceState::Clone()
{
	return new CTraceState();
}


