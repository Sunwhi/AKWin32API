#pragma once

class CMonster;
class CMissileComponent
{

public:
	virtual void update(CMonster* _pMon) = 0;
	virtual void render(HDC _dc, CMonster* _pMon) = 0;
public:
	virtual ~CMissileComponent();
};

