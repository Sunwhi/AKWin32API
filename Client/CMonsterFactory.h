#pragma once

enum class MON_TYPE {LR, CIRCLE, WAVE};

class CMonster;

class CMonsterFactory
{

public:
	CMonster* CreateMonster(MON_TYPE _eType, Vec2 _vPos, Vec2 _vScale, float _fSpeed);
public:
	CMonsterFactory();
	~CMonsterFactory();
};

