#include "pch.h"
#include "CRenderComponent.h"
#include "CComponent.h"
#include "CObject.h"

void CRenderComponent::render(HDC _dc)
{
	Vec2 vPos = m_pOwner->GetPos();
	Vec2 vScale = m_pOwner->GetScale();

	Rectangle(_dc
		, (int)(vPos.x - vScale.x / 2)
		, (int)(vPos.y - vScale.y / 2)
		, (int)(vPos.x + vScale.x / 2)
		, (int)(vPos.y + vScale.y / 2)
	);
}

CComponent* CRenderComponent::Clone()
{
	return new CRenderComponent(*this);
}

CRenderComponent::CRenderComponent(CObject* _pOwner)
	: CComponent(_pOwner, COMP_TYPE::RENDER)
{
}

CRenderComponent::~CRenderComponent()
{

}