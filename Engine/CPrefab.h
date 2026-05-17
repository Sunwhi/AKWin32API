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
    CObject* Instantiate()
    {
        if (m_pOriginObj != nullptr)
        {
            return m_pOriginObj->CloneObj();
        }
    }

public:
    void RegisterOriginObj(CObject* _pObj) { m_pOriginObj = _pObj; }

    void Save(wstring _strRelativePath);
    void Load(wstring _strRelativePath);

    void SetKey(const wstring& _strKey) { CRes::SetKey(_strKey); }
    void SetRelativePath(const wstring& _strPath) { CRes::SetRelativePath(_strPath); }

public:
    CPrefab();
    ~CPrefab();
};

