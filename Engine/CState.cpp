#include "pch.h"
#include "CState.h"

CState::CState(const wstring& _strState)
	: m_strStateName{ _strState }, m_pFSM{ nullptr }
{
}

CState::~CState()
{
}
