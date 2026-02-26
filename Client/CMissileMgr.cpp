#include "pch.h"
#include "CMissileMgr.h"
#include "CMissile.h"

CMissileMgr::CMissileMgr()
	: m_vPool{}
{
}
CMissileMgr::~CMissileMgr()
{
}

void CMissileMgr::init()
{	
	m_vPool.reserve(POOL_SIZE);
	m_vFreeID.reserve(POOL_SIZE);


	int i = 0;
	for (int i =0; i<POOL_SIZE; i++)
	{
		CMissile pMissile;

		pMissile.SetID(i);
		m_vPool.push_back(pMissile);
		m_vFreeID.push_back(i);
	}
}

void CMissileMgr::push_stack(int _idx)
{
	m_vFreeID.push_back(_idx);
}

int CMissileMgr::pop_stack()
{
	int iLast = m_vFreeID.back();
	m_vFreeID.pop_back();

	return iLast;
}

CMissile CMissileMgr::GetMissile()
{
	int ID = pop_stack();
	return m_vPool[ID];
}

void CMissileMgr::ReturnMissile(int _ID)
{
	push_stack(_ID);
}
