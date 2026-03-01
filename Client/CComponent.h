#pragma once

class CObject;

class CComponent
{
protected:
	CObject* m_pOwner;

public:
	virtual void update() {}
	virtual void render(HDC _dc) {}

public:
	CComponent();
	CComponent(CObject* _pOwner);
	virtual ~CComponent() {}
};

