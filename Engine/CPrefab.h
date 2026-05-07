#pragma once
#include "pch.h"
#include "CRes.h"

class CObject;
class CPrefab :
    public CRes
{
private:
    CObject*    m_pOriginObj;

public:
    void Save(wstring _strPath);
    void Load(wstring _strPath);

public:
    CPrefab();
    ~CPrefab();
};

