#pragma once
#include "CObject.h"

class CMovementComponent;
class CRenderComponent;
class CMissileComponent;
class CMonster :
    public CObject
{
private:
    Vec2        m_vCenterPos;
    float       m_fSpeed;

private:
    CRenderComponent*        m_pRenderComponent;
    CMovementComponent*      m_pMoveComponent;
    CMissileComponent*       m_pMissileComponent;

public:
    float GetSpeed() { return m_fSpeed; }
    Vec2  GetCenterPos() { return m_vCenterPos; }

    void SetSpeed(float _speed) { m_fSpeed = _speed; }
    void SetCenterPos(Vec2 _vCenterPos) { m_vCenterPos = _vCenterPos; };

    void SetRenderComponent(CRenderComponent* _pRenderComp) { m_pRenderComponent = _pRenderComp; };
    void SetMoveComponent(CMovementComponent* _pMoveComp) { m_pMoveComponent = _pMoveComp; };
    void SetMissileComponent(CMissileComponent* _pMissileComp) { m_pMissileComponent = _pMissileComp; };

public:
    virtual void CreateMissile();

public:
    virtual void update();
    virtual void render(HDC _dc);

public:
    CMonster(Vec2 _vPosition, Vec2 _vScale, Vec2 _vCenterPos, float _fSpeed);
    virtual ~CMonster();
};

