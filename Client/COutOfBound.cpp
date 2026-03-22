#include "pch.h"
#include "COutOfBound.h"
#include "CObject.h"

void COutOfBound::update()
{
	if (m_pOwner->GetPos().x < 0 || m_pOwner->GetPos().x > m_pResolution.x 
		|| m_pOwner->GetPos().y < 0 || m_pOwner->GetPos().y > m_pResolution.y) 
	{
		EvDeleteObject(m_pOwner);
	}
}

CComponent* COutOfBound::Clone()
{
	return new COutOfBound(*this);
}

COutOfBound::COutOfBound(CObject* _pOwner, POINT _pResolution)
	: CDeleteComp(_pOwner, COMP_TYPE::DELETE_TYPE), m_pResolution{ _pResolution }
{
}

COutOfBound::~COutOfBound()
{
}
