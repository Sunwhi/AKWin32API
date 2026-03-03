#include "pch.h"
#include "CLifeTime.h"
#include "CTimeMgr.h"
#include "CObject.h"

void CLifeTime::update()
{
	m_fElapsedTime += fDT;
	if (m_fElapsedTime > m_fLifeTime)
	{
		m_pOwner->SetDead();
		m_fElapsedTime = 0;
	}
}

CLifeTime::CLifeTime(CObject* _pOwner, float _fLifeTime)
	: CComponent(_pOwner), m_fLifeTime{ _fLifeTime }, m_fElapsedTime{ 0 }
{
}

CLifeTime::~CLifeTime()
{
}
