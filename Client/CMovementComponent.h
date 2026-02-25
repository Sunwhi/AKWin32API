#pragma once

class CMonster;

class CMovementComponent
{

public:
	virtual void update(CMonster* _pMon) = 0;

public:
	virtual ~CMovementComponent();
};

