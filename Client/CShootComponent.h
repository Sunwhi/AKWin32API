#pragma once

class CMissile;
class CShootComponent
{

public:
	virtual void update() = 0;
	virtual void CreateMissile() = 0;

public:
	virtual ~CShootComponent();
};

