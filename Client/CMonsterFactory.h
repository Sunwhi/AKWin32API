#pragma once

class CMonster;

class CMonsterFactory
{

public:
	static CMonster* CreateMonster(MON_TYPE _eType, Vec2 _vPos, Vec2 _vScale, Vec2 _vCenterPos);

public:
	CMonsterFactory();
	~CMonsterFactory();
};

