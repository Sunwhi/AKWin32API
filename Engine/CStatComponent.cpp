#include "pch.h"
#include "CStatComponent.h"


CStatComponent::CStatComponent(CObject* _pOwner)
	: CComponent(_pOwner, COMP_TYPE::STAT), m_tStat{}
{
}

CStatComponent::~CStatComponent()
{
}

CComponent* CStatComponent::Clone()
{
	return new CStatComponent(m_pOwner);
}

void CStatComponent::TakeDamage(float _fDamage)
{
    m_tStat.fCurHP -= _fDamage;

    if (m_tStat.fCurHP <= 0.f)
    {
        m_tStat.fCurHP = 0.f;
        EvDeleteObject(m_pOwner);
    }
}
