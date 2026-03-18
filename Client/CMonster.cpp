#include "pch.h"
#include "CMonster.h"
#include "CTimeMgr.h"
#include "CMissile.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CMonMissile.h"
#include "CMovementComponent.h"
#include "CRenderComponent.h"
#include "CShootComponent.h"
#include "CCollider.h"
#include "CObject.h"
#include "CComponent.h"

CMonster::CMonster(Vec2 _vPos, Vec2 _vScale)
	: CObject(_vPos,_vScale)
{
}

//CMonster::CMonster(const CMonster& _other)
//	: CObject(_other)
//{
//}

CMonster::~CMonster()
{
}

void CMonster::OnCollisionEnter(CCollider* _pOther)
{
	if (_pOther->GetOwner()->GetGroup() == GROUP_TYPE::P_MISSILE)
	{
		//CComponent* pCollider = GetComponent<CCollider>();
		//((CCollider*)(pCollider))->MinusColCount();

		m_iHp--;
		if (m_iHp == 0) 
		{
			EvDeleteObject(this);
		}
		EvReturnMissile((CMissile*)_pOther->GetOwner());
	}
}

CObject* CMonster::CloneObj()
{
	return new CMonster(*this);
}

