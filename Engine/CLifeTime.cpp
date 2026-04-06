#include "pch.h"
#include "CLifeTime.h"
#include "CTimeMgr.h"
#include "CObject.h"

void CLifeTime::update()
{
	m_fElapsedTime += fDT;
	if (m_fElapsedTime > m_fLifeTime)
	{
		EvDeleteObject(m_pOwner);
		m_fElapsedTime = 0;
	}
}

CLifeTime::CLifeTime(CObject* _pOwner, float _fLifeTime)
	: CDeleteComp(_pOwner, COMP_TYPE::DELETE_TYPE), m_fLifeTime{ _fLifeTime }, m_fElapsedTime{ 0 }
{
}

CLifeTime::~CLifeTime()
{
}
