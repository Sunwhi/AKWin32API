#include "pch.h"
#include "CMonsterFactory.h"
#include "CMonster.h"


CMonsterFactory::CMonsterFactory()
{
}

CMonsterFactory::~CMonsterFactory()
{
}

CMonster* CMonsterFactory::CreateMonster(MON_TYPE _eType, Vec2 _vPos, Vec2 _vScale, float _fSpeed)
{
	CMonster* pMon = nullptr;

	switch (_eType)
	{
	case MON_TYPE::LR:
	{ 
		break;
	}
	case MON_TYPE::CIRCLE:
	{
		break;
	}
	case MON_TYPE::WAVE:
	{
		break;
	}
	default:
		break;
	}

	return nullptr;
}
