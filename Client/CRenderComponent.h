#pragma once

class CMonster;
class CRenderComponent
{

public:
	virtual void render(CMonster* _pMon, HDC _dc) = 0;
public:
	virtual ~CRenderComponent();
};

