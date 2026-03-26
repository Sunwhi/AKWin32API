#include "pch.h"
#include "CGround.h"
#include "CCollider.h"
#include "CRenderComponent.h"
#include "CGravity.h"

CGround::CGround()
{
	AddComponent(new CRenderComponent(this));
	AddComponent(new CCollider(this, Vec2(0.f, 0.f), Vec2(0.f, 0.f)));
}

CGround::~CGround()
{
}

void CGround::start()
{
	CCollider* pColl = (CCollider*)GetComponent(COMP_TYPE::COLLIDER);
	pColl->SetScale(GetScale());
}

CObject* CGround::CloneObj()
{
	return new CGround(*this);
}

void CGround::OnCollisionEnter(CCollider* _pOther)
{
	if (_pOther->GetOwner()->GetGroup() == GROUP_TYPE::PLAYER)
	{
		CObject* pOtherObj = _pOther->GetOwner();

		CGravity* pGravity = (CGravity*)pOtherObj->GetComponent(COMP_TYPE::GRAVITY);
		pGravity->SetGround(true);

		Vec2 vColPos = _pOther->GetFinalPos();//_pOther->GetOwner()->GetPos();
		Vec2 vColScale = _pOther->GetScale();//_pOther->GetOwner()->GetScale();

		CCollider* pColl = (CCollider*)GetComponent(COMP_TYPE::COLLIDER);
		Vec2 vGroundPos = pColl->GetFinalPos();
		Vec2 vGroundScale = pColl->GetScale();

		float fDist = abs(vGroundPos.y - vColPos.y);
		float fScaleSum = vColScale.y / 2.f + vGroundScale.y / 2.f;
		float fDiff = 0.f;

		if (fDist < fScaleSum)
		{
			fDiff = fScaleSum - fDist;
		}

		Vec2 vObjPos = _pOther->GetOwner()->GetPos();

		pOtherObj->SetPos(Vec2(vObjPos.x, vObjPos.y - fDiff));
	}
}

void CGround::OnCollision(CCollider* _pOther)
{
	if (_pOther->GetOwner()->GetGroup() == GROUP_TYPE::PLAYER)
	{
		CObject* pOtherObj = _pOther->GetOwner();

		CGravity* pGravity = (CGravity*)pOtherObj->GetComponent(COMP_TYPE::GRAVITY);
		//pGravity->SetGround(true);

		Vec2 vObjPos = _pOther->GetFinalPos();//_pOther->GetOwner()->GetPos();
		Vec2 vObjScale = _pOther->GetScale();//_pOther->GetOwner()->GetScale();

		CCollider* pColl = (CCollider*)GetComponent(COMP_TYPE::COLLIDER);
		Vec2 vGroundPos = pColl->GetFinalPos();
		Vec2 vGroundScale = pColl->GetScale();

		float fDist = abs(vGroundPos.y - vObjPos.y);
		float fScaleSum = vObjScale.y / 2.f + vGroundScale.y / 2.f;
		float fDiff = 0.f;

		if (fDist < fScaleSum)
		{
			fDiff = fScaleSum - fDist;
		}

		vObjPos = _pOther->GetOwner()->GetPos();
		// 위에 주석처리하면 일어나는 일
		/*
		collider위치에서 collider 겹친만큼 올린 좌표를 obj위치로 set함
		-> 다음 frame의 collider 계산 때 obj의 위치 + offset이므로 offset만큼 collider가 다시 내려감
		-> 그러므로 기존 Obj를 겹친만큼 올려줘야함.
		*/

		// 충돌을 바닥과 접한 상태로 유지하기 위해 일부러 1픽샐 덜 올림.
		pOtherObj->SetPos(Vec2(vObjPos.x, vObjPos.y - fDiff));
	}
}

void CGround::OnCollisionExit(CCollider* _pOther)
{
	CObject* pObj = _pOther->GetOwner();
	CGravity* pGravity = (CGravity*)pObj->GetComponent(COMP_TYPE::GRAVITY);
	if (pObj->GetGroup() == GROUP_TYPE::PLAYER)
	{
		pGravity->SetGround(false);
	}
}
