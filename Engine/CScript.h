#pragma once
#include "pch.h"
#include "CComponent.h"
class CScript :
    public CComponent
{
protected:
    SCRIPT_TYPE m_eScriptType;

public:
    SCRIPT_TYPE GetScriptType() { return m_eScriptType; }

public:
    CScript();
    ~CScript();
};

