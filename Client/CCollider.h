#pragma once
#include "CComponent.h"

class CObject;
class CCollider :
    public CComponent
{
private:
    static UINT g_iNextID;
    Vec2    m_vOffsetPos;      // 오브젝트로부터 상대적인 위치
    Vec2    m_vFinalPos;       // finalupdate에서 매 프레임 계산하는 collider 최종 위치
    Vec2    m_vScale;          // collider의 크기

    UINT    m_iID;             // collider의 고유 ID값
public:
    virtual void finalupdate() override;
    virtual void render(HDC _dc) override;

public:
    CCollider(CObject* _pOwner, Vec2 _vOffsetPos, Vec2 _vScale);
    ~CCollider();
};

