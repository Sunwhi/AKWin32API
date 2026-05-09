#pragma once
#include "CComponent.h"

class CObject;
class CCollider :
    public CComponent
{
private:
    inline static UINT g_iNextID = 0;
    Vec2    m_vOffsetPos;      // 오브젝트로부터 상대적인 위치
    Vec2    m_vFinalPos;       // finalupdate에서 매 프레임 계산하는 collider 최종 위치
    Vec2    m_vScale;          // collider의 크기

    UINT    m_iID;             // collider의 고유 ID값
    int     m_iColCount;       // 충돌 중인 obj 개수

public:
    virtual void finalupdate() override;
    virtual void render(HDC _dc) override;

    virtual void OnSceneEnter() override;

    virtual void SaveComponent(FILE* _pFile) override;
    virtual void LoadComponent(FILE* _pFile) override;

public:
    UINT GetID() const { return m_iID; };
    Vec2 GetFinalPos() const { return m_vFinalPos; };
	Vec2 GetScale() const { return m_vScale; };

    void SetScale(Vec2 _vScale) { m_vScale = _vScale; }
    void SetOffsetPos(Vec2 _vOffset) { m_vOffsetPos = _vOffset; }

public:
    CCollider& operator=(const CCollider& _other) = delete;
    virtual CComponent* Clone() override;

public:
    // 충돌 시점 함수
    void OnCollision(CCollider* _pOther);   // 충돌 중인 경우 호출되는 함수
    void OnCollisionEnter(CCollider* _pOther);  // 막 충돌했을 때 호출하는 함수, 충돌 진입
	void OnCollisionExit(CCollider* _pOther);   // 막 충돌이 끝났을 때 호출하는 함수

public:
    CCollider();
    CCollider(const CCollider& _origin);
    ~CCollider();
};

