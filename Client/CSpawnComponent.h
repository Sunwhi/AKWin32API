#pragma once
#include "CComponent.h"

class CObject;
class CSpawnComponent :
    public CComponent
{ 
private:
    MON_TYPE m_eMonType;
    float m_fElapsedTime;
    Vec2 m_vCenterPos;

private:
    int m_iCurNum;
    int m_iMaxNum;

public:
    virtual void update() override;
    virtual CComponent* Clone() override;

public:
    CSpawnComponent(CObject* _pOwner, MON_TYPE _eType, Vec2 _vCenterPos, int _iMaxNum);
    ~CSpawnComponent();
};

